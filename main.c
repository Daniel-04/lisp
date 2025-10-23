#include "maltype.h"
#include "mem.h"
#include "printer.h"
#include "reader.h"
#include <stdio.h>
#include <string.h>

Map repl_env = { NULL, 0, 0 };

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
EVAL (MalType *ast, Map *repl_env)
{
  MalType *eval, *head, *tail;

  switch (ast->type)
    {
    case m_symbol:
      eval = Map_get (repl_env, ast);
      break;

    case m_list: // TODO: except if first elem not func
      tail = ast->next;
      head = NEW0 (MalType);
      eval = head;
      LIST_FOR_EACH (tail)
      {
        eval->type = m_list;
        eval->data = EVAL (tail->data, repl_env);
        if (!LIST_IS_END (tail->next))
          {
            eval->next = NEW (MalType);
            eval = eval->next;
          }
      }
      eval->next = NULL;

      eval = EVAL (ast->data, repl_env)->fun (head);
      break;

    default:
      eval = ast;
      break;
    }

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

  eval = EVAL (read, &repl_env);

  print = PRINT (eval);

  return print;
}

void
register_function (char *symbol, MalType *(*function) (MalType *))
{
  MalType *key = NEW (MalType);
  key->type = m_symbol;
  key->sym = symbol;

  MalType *val = NEW (MalType);
  val->type = m_function;
  val->fun = function;

  Map_insert (&repl_env, key, val);
}

int
main (void)
{
  register_function ("+", add);
  register_function ("-", sub);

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
