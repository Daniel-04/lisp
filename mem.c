#include "mem.h"
#include <assert.h>
#include <stdlib.h>

void *
Mem_alloc (long nbytes)
{
  void *ptr;

  assert (nbytes > 0);
  ptr = malloc (nbytes);
  assert (ptr);

  return ptr;
}

void *
Mem_calloc (long count, long nbytes)
{
  void *ptr;

  assert (count > 0);
  assert (nbytes > 0);
  ptr = calloc (count, nbytes);
  assert (ptr);

  return ptr;
}

void
Mem_free (void **ptr)
{
  if (*ptr)
    free (*ptr);
  *ptr = NULL;
}

void *
Mem_resize (void *ptr, long nbytes)
{
  assert (ptr);
  assert (nbytes > 0);
  ptr = realloc (ptr, nbytes);
  assert (ptr);

  return ptr;
}
