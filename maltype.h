#ifndef MALTYPE_H_
#define MALTYPE_H_

#include "defs.h"

typedef enum
{
  m_nil = 0,
  m_bool,
  m_number,
  m_list,
  m_string,
  m_symbol,
} MalTag;

typedef struct MalType MalType;

struct MalType
{
  MalTag type;
  union
  {
    double num;
    char *sym;
    struct
    {
      MalType **items;
      size_t count;
    };
  };
};

MalType *mal_number (double x);
MalType *mal_symbol (const char *s);
MalType *mal_list (void);
void mal_list_push (MalType *list, MalType *value);

#endif // MALTYPE_H_
