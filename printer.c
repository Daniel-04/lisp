#include "printer.h"
#include "maltype.h"
#include "mem.h"
#include <stdio.h>
#include <string.h>

char *
pr_str (MalType *a)
{
  if (a == NULL)
    return NULL;

  char *out;
  int len;
  switch (a->type)
    {
    case m_nil:
      out = strdup ("nil");
      break;

    case m_list:
      len = 3; // "()\0"
      MalType *curr = a;
      out = ALLOC (len);
      out[0] = '(';
      out[1] = '\0';
      char *elem, *prefix = "";
      LIST_FOR_EACH (curr)
      {
        elem = pr_str (curr->data);
        len += strlen (elem) + 1;
        RESIZE (out, len);
        // TODO: merge into single own strcat
        strcat (out, prefix);
        strcat (out, elem);
        FREE (elem);

        prefix = " ";
      }
      strcat (out, ")");
      break;

    case m_number:
      len = snprintf (NULL, 0, "%g", a->num) + 1;
      out = ALLOC (len);
      snprintf (out, len, "%g", a->num);
      break;

    case m_symbol:
      len = snprintf (NULL, 0, "%s", a->sym) + 1;
      out = ALLOC (len);
      snprintf (out, len, "%s", a->sym);
      break;
    }

  return out;
}
