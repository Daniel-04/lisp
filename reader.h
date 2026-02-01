#ifndef READER_H_
#define READER_H_

#include "defs.h"
#include "maltype.h"

typedef struct
{
  char **items;
  size_t count;
  size_t pos;
} Reader;

MalType *read_str (const char *input);

#endif // READER_H_
