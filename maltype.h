#ifndef MALTYPE_H_
#define MALTYPE_H_

#include "defs.h"

typedef struct MalType MalType;

typedef struct MalFn
{
  MalType *params;
  MalType *body;
  struct Env *env;
} MalFn;

typedef enum
{
  m_nil = 0,
  m_bool,
  m_number,
  m_list,
  m_string,
  m_symbol,
  m_fn
} MalTag;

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
    MalFn fn;
  };
};

MalType *mal_number (double x);
MalType *mal_symbol (const char *s);
MalType *mal_list (void);
MalType *mal_nil (void);
MalType *mal_bool (double);
void mal_list_push (MalType *list, MalType *value);

#endif // MALTYPE_H_
