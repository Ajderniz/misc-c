#define _GNU_SOURCE

#include <search.h> /* tsearch, etc */
#include <stdlib.h> /* malloc, free, exit */
#include <string.h> /* memcpy */

#include "../include/bmap.h"

typedef struct bmap_entry {
	void *key;
	void *value;
} bmap_entry;

void entry_destroy(void *v_this);

bmap_entry *entry_init
(void *key, const size_t key_size, const void *value, size_t value_size)
{
	bmap_entry *this = NULL;

	if (NULL == key || key_size <= 0) {
		return NULL;
	}

	this = malloc(sizeof(bmap_entry));
	if (NULL == this) {
		return NULL;
	}
	this->key = NULL;
	this->value = NULL;

	this->key = malloc(key_size);
	if (NULL == this->key) {
		entry_destroy(this);
		return NULL;
	}
	memcpy(this->key, key, key_size);

	if (NULL == value) {
		this->value = NULL;
	} else {
		this->value = malloc(value_size);
		if (NULL == this->value) {
			entry_destroy(this);
			return NULL;
		}
		memcpy(this->value, value, value_size);
	}

	return this;
}

void entry_destroy(void *v_this)
{
	bmap_entry *this = NULL;
	if (NULL == v_this) {
		return;
	}
	this = (bmap_entry*)v_this;
	v_this = NULL;
	if (this->key != NULL) {
		free(this->key);
		this->key = NULL;
	}
	if (this->value != NULL) {
		free(this->value);
	}
	free(this);
}

bmap *BMAP_init(const compare_function compare)
{
	bmap *this = malloc(sizeof(bmap));
	if (NULL == this) {
		return NULL;
	}
	this->root = NULL;
	this->compare = compare;
	return this;
}

void BMAP_destroy(bmap* this)
{
	if (NULL == this) {
		return;
	}
	if (this->root != NULL) {
		tdestroy(this->root, entry_destroy);
		this->root = NULL;
	}
	free(this);
}

void BMAP_clear(bmap* this)
{
	tdestroy(this->root, entry_destroy);
	this->root = NULL;
}

void BMAP_insert
(bmap* this, void *key, size_t key_size, void *value, size_t value_size)
{
	bmap_entry *insert_entry = entry_init(key, key_size, value, value_size);
	if (NULL == insert_entry) {
		exit(1);
	}
	tsearch(insert_entry, &this->root, this->compare);
}

void BMAP_remove(bmap* this, void *key, size_t key_size)
{
	bmap_entry *remove_entry = entry_init(key, key_size, NULL, 0);
	if (NULL == remove_entry) {
		exit(1);
	}
	tdelete(remove_entry, &this->root, this->compare);
	entry_destroy((void*)remove_entry);
}

void BMAP_set
(bmap* this, void *key, size_t key_size, void *value, size_t value_size)
{
	BMAP_remove(this, key, key_size);
	BMAP_insert(this, key, key_size, value, value_size);
}

void * BMAP_search(const bmap* this, void *key, size_t key_size)
{
	void *result_entry = NULL;
	bmap_entry *search_entry = entry_init(key, key_size, NULL, 0);
	if (NULL == search_entry) {
		exit(1);
	}
	result_entry = tfind(search_entry, &this->root, this->compare);
	entry_destroy((void*)search_entry);
	search_entry = NULL;
	if (NULL == result_entry) {
		return NULL;
	}
	return (*(bmap_entry**)result_entry)->value;
}

int BMAP_compare_int(const void *v_entry1, const void *v_entry2)
{
	int key1 = *(int*)((bmap_entry*)v_entry1)->key;
	int key2 = *(int*)((bmap_entry*)v_entry2)->key;
	return (key1 >= key2) ? (key1 > key2) : -1;
}

int BMAP_compare_str(const void *v_entry1, const void *v_entry2)
{
	char *key1 = (char*)((bmap_entry*)v_entry1)->key;
	char *key2 = (char*)((bmap_entry*)v_entry2)->key;
	return strcmp(key1, key2);
}
