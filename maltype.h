#ifndef MALTYPE_H_
#define MALTYPE_H_

#include "defs.h"

typedef struct MalType MalType;
typedef MalType *(*NativeFn) (size_t argc, MalType **argv);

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
  m_fn,
  m_native
} MalTag;

struct MalType
{
  MalTag type;
  union
  {
    double num;
    double boolean;
    char *sym;
    char *str;
    struct
    {
      MalType **items;
      size_t count;
    };
    MalFn fn;
    NativeFn native;
  };
};

MalType *mal_number (double x);
MalType *mal_symbol (const char *s);
MalType *mal_string (const char *s);
MalType *mal_list (void);
MalType *mal_nil (void);
MalType *mal_bool (double);
MalType *mal_fn_native (NativeFn func);
void mal_list_push (MalType *list, MalType *value);

#endif // MALTYPE_H_
