#include "maltype.h"
#include "mem.h"
#include <stdlib.h>
#include <string.h>

MalType *
mal_number (double x)
{
  MalType *m = NEW (MalType);
  m->type = m_number;
  m->num = x;
  return m;
}

// copy the string
MalType *
mal_symbol (const char *s)
{
  MalType *m = NEW (MalType);
  m->type = m_symbol;
  size_t len = strlen (s);
  m->sym = ALLOC (len + 1);
  memcpy (m->sym, s, len);
  m->sym[len] = '\0';
  return m;
}

MalType *
mal_string (const char *s)
{
  MalType *m = NEW (MalType);
  m->type = m_string;
  size_t len = strlen (s);
  m->str = ALLOC (len + 1);
  memcpy (m->str, s, len);
  m->str[len] = '\0';
  return m;
}

// empty list
MalType *
mal_list (void)
{
  MalType *m = NEW (MalType);
  m->type = m_list;
  m->items = NULL;
  m->count = 0;
  return m;
}

MalType *
mal_nil (void)
{
  MalType *m = NEW (MalType);
  m->type = m_nil;
  return m;
}

MalType *
mal_bool (double b)
{
  MalType *m = NEW (MalType);
  m->type = m_bool;
  m->boolean = b;
  return m;
}

MalType *
mal_fn_native (NativeFn func)
{
  MalType *m = NEW (MalType);
  m->type = m_native;
  m->native = func;
  m->fn.env = NULL;
  m->fn.is_macro = 0;
  return m;
}

MalType *
mal_atom (MalType *v)
{
  MalType *m = NEW (MalType);
  m->type = m_atom;
  m->atom.value = v;
  return m;
}

void
mal_list_push (MalType *list, MalType *value)
{
  size_t n = list->count;
  REALLOC (list->items, sizeof (MalType *) * (n + 1));
  list->items[n] = value;
  list->count++;
}
