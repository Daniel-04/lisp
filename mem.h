#ifndef MEM_H_
#define MEM_H_

#include "defs.h"
#include <stdlib.h>

static inline void *Mem_realloc (void *ptr, size_t nbytes);

#define ALLOC(nbytes) Mem_realloc (NULL, (nbytes))

#define FREE(ptr) ((ptr) = Mem_realloc ((ptr), 0))

#define REALLOC(ptr, nbytes) ((ptr) = Mem_realloc ((ptr), (nbytes)))

#define NEW(type) ((type *)ALLOC (sizeof (type)))

#define INIT(p) ((p) = ALLOC (sizeof (*p)))

static inline void *
Mem_realloc (void *ptr, size_t nbytes)
{
  if (nbytes == 0)
    {
      free (ptr);
      return NULL;
    }

  void *p = realloc (ptr, nbytes);
  if (!p)
    panic ("out of memory");

  return p;
}

#endif // MEM_H_
