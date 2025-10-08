#ifndef MEM_H_
#define MEM_H_

#include <stdlib.h>

void *Mem_alloc (long nbytes);
void *Mem_calloc (long count, long nbytes);
void Mem_free (void **ptr);
void *Mem_resize (void *ptr, long nbytes);

#define ALLOC(nbytes) Mem_alloc ((nbytes))

#define CALLOC(count, nbytes) Mem_calloc ((count), (nbytes))

#define FREE(ptr) Mem_free ((void **)&(ptr))

#define RESIZE(ptr, nbytes) ((ptr) = Mem_resize ((ptr), (nbytes)));

#define NEW(type) ((type *)ALLOC (sizeof (type)))

#define NEW0(type) ((type *)CALLOC (1, sizeof (type)))

#define INIT(p) ((p) = ALLOC (sizeof (*p)))

#define INIT0(p) ((p) = CALLOC (1, sizeof (*p)))

#endif // MEM_H_
