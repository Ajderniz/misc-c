#ifndef DARRAY_H
#define DARRAY_H

#include <stddef.h> /* size_t */

typedef struct {
	void **array;
	size_t type_size;
	size_t capacity;
	size_t used;
} darray;

darray * DARRAY_init(size_t type_size);
void DARRAY_destroy(darray*);

void DARRAY_insert(darray*, void *value);
void * DARRAY_get(darray*, unsigned int at);
void DARRAY_clear(darray*);

#endif
