#include "core.h"
#include "env.h"
#include "eval.h"
#include "mem.h"
#include "printer.h"
#include "reader.h"
#include <stdio.h>

static MalType *
READ (char *input)
{
  return read_str (input);
}

Env *global_env;

static MalType *
EVAL (MalType *ast)
{
  return eval (ast, global_env);
}

static void
PRINT (MalType *value)
{
  pr_str (value);
}

static void
rep (char *input)
{
  return PRINT (EVAL (READ (input)));
}

static MalType *
fn_eval (size_t argc, MalType **argv)
{
  ASSERT_ARGC (argc, 1);
  return eval (argv[0], global_env);
}

int
main (void)
{
  global_env = env_new (NULL);
  core_env_init (global_env);
  env_set (global_env, "eval", mal_fn_native (fn_eval));

  char *line = NULL;
  size_t cap = 0;

  while (1)
    {
      printf ("> ");
      fflush (stdout);

      ssize_t nread = getline (&line, &cap, stdin);
      if (nread == -1)
        break;

      if (nread > 0 && line[nread - 1] == '\n')
        line[nread - 1] = '\0';

      rep (line);
      putchar ('\n');
    }

  FREE (line);
  return 0;
}
