#include "printer.h"
#include <stdio.h>

static void pr_list (MalType *v);

static void
pr_list (MalType *v)
{
  printf ("(");
  for (size_t i = 0; i < v->count; i++)
    {
      pr_str (v->items[i]);
      if (i + 1 < v->count)
        printf (" ");
    }
  printf (")");
}

void
pr_str (MalType *v)
{
  switch (v->type)
    {
    case m_nil:
      printf ("nil");
      break;

    case m_bool:
      if (v->boolean)
        printf ("true");
      else
        printf ("false");
      break;

    case m_number:
      printf ("%g", v->num);
      break;

    case m_symbol:
      printf ("%s", v->sym);
      break;

    case m_string:
      printf ("%s", v->str);
      break;

    case m_list:
      pr_list (v);
      break;

    case m_fn:
    case m_native:
      printf ("#<function>");
      break;

    default:
      printf ("nil");
    }
}
