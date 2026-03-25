#ifndef BBMAP_H
#define BBMAP_H

typedef unsigned long size_t;

typedef int(*compare_function)(const void *v_entry1, const void *v_entry2);

typedef struct bmap {
	compare_function compare;
	void *root;
} bmap;

bmap * BMAP_init(const compare_function);
void BMAP_clear(bmap*);
void BMAP_destroy(bmap*);

void BMAP_insert
(bmap*, void *key, size_t key_size, void *value, size_t value_size);
void BMAP_remove(bmap*, void *key, size_t key_size);
void BMAP_set(bmap*, void *key, size_t key_size, void *value, size_t value_size);
void * BMAP_search(const bmap*, void *key, size_t key_size);

int BMAP_compare_int(const void *v_entry1, const void *v_entry2);
int BMAP_compare_str(const void *v_entry1, const void *v_entry2);

#endif
