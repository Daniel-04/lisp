#include "mem.h"
#include "printer.h"
#include "reader.h"
#include <stdio.h>
#include <string.h>

char *
readline (const char *prompt)
{
  if (prompt)
    printf ("%s", prompt);

  int capacity = MINBUF;
  char *in = ALLOC (capacity);
  int c;
  int i = 0;
  while ((c = getchar ()) != '\n')
    {
      if (c == EOF)
        {
          FREE (in);
          return NULL;
        }
      if (i >= capacity)
        RESIZE (in, capacity *= 2);

      in[i++] = c;
    }

  in[i] = '\0';

  return in;
}

MalType *
READ (char *s)
{
  MalType *expr = read_str (s);

  return expr;
}

MalType *
EVAL (MalType *expr)
{
  MalType *eval = expr;

  return eval;
}

char *
PRINT (MalType *expr)
{
  char *print = pr_str (expr);

  return print;
}

char *
rep (char *in)
{
  MalType *read, *eval;
  char *print;

  read = READ (in);

  eval = EVAL (read);

  print = PRINT (eval);

  return print;
}

int
main (void)
{
  char *in;
  while ((in = readline ("user> ")) != NULL)
    {
      char *out = rep (in);
      if (out != NULL)
        printf ("%s\n", out);

      FREE (in);
    }

  return 0;
}
