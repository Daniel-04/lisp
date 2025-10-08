#ifndef READER_H_
#define READER_H_

#include "maltype.h"

typedef struct Slice
{
  int start;
  int len;
} Slice;

typedef struct Reader
{
  int idx;
  Slice *slices;
  char *s;
} Reader;

Slice *tokenize (char *s);
MalType *read_atom (Reader *reader);
MalType *read_list (Reader *reader);
MalType *read_form (Reader *reader);
MalType *read_str (char *s);

#define MINBUF 64

#define STEP_READER(reader) ((reader)->idx++)
#define CURR_SLICE(reader) ((reader)->slices[(reader)->idx])
#define CURR_TOKEN(reader) ((reader)->s + CURR_SLICE (reader).start)
#define CURR_TOKEN_LEN(reader) (CURR_SLICE (reader).len)
#define END_OF_READER(reader) (CURR_SLICE (reader).start == -1)

#endif // READER_H_
