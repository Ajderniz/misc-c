/*
 * Included at header:
 * ===================
 * stddef.h
 */
#include <stdlib.h> /* malloc, realloc, free */
#include <string.h> /* memcpy */

#include "../include/darray.h"

darray * DARRAY_init(size_t type_size)
{
	darray *this = NULL;

	if (0 == type_size) {
		return NULL;
	}

	this = malloc(sizeof(darray));
	if (NULL == this) {
		return NULL;
	}

	this->array = malloc(sizeof(void*));
	if (NULL == this->array) {
		DARRAY_destroy(this);
		return NULL;
	}
	this->array[0] = malloc(sizeof(type_size));
	if (NULL == this->array[0]) {
		DARRAY_destroy(this);
		return NULL;
	}

	this->type_size = type_size;
	this->capacity = 1;
	this->used = 0;

	return this;
}

void DARRAY_destroy(darray *this)
{
	unsigned int i;

	if (NULL == this) {
		return;
	}

	for (i = 0; i < this->used; i++) {
		free(this->array[i]);
		this->array[i] = NULL;
	}
	free(this->array);

	free(this);
}

void DARRAY_insert(darray *this, void *value)
{
	unsigned int i;
	void **temp_array = NULL;

	if (NULL == this) {
		return;
	}

	if (this->used >= this->capacity) {

		this->capacity *= 2;
		temp_array =
			realloc(this->array, this->capacity * sizeof(void*));
		if (NULL == temp_array) {
			DARRAY_destroy(this);
			return;
		}
		this->array = temp_array;
		temp_array = NULL;

		for (i = this->used; i < this->capacity; i++) {
			this->array[i] = malloc(this->type_size);
		}
	}

	memcpy(this->array[this->used], value, this->type_size);
	this->used++;
}

void * DARRAY_get(darray *this, unsigned int at)
{
	if (NULL == this || at >= this->used || NULL == this->array[at]) {
		return NULL;
	}
	return this->array[at];
}

void DARRAY_clear(darray *this)
{
	if (NULL == this) {
		return;
	}
	this->used = 0;
}
