#include "eval.h"
#include "env.h"
#include "maltype.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

MalType *
eval (MalType *ast, Env *env)
{
  switch (ast->type)
    {
    case m_number:
      return ast;

    case m_symbol:
      return env_get (env, ast->sym);

    case m_list:
      if (ast->count == 0)
        return ast;

      MalType *f = ast->items[0];

      if (f->type == m_symbol && strcmp (f->sym, "def!") == 0)
        {
          if (ast->count != 3)
            panic ("def! requires 2 arguments");

          MalType *key = ast->items[1];
          MalType *val = eval (ast->items[2], env);

          if (key->type != m_symbol)
            panic ("def! first argument must be a symbol");

          env_set (env, key->sym, val);
          return val;
        }

      if (f->type == m_symbol && strcmp (f->sym, "let*") == 0)
        {
          if (ast->count != 3)
            panic ("let* requires 2 arguments");

          MalType *bindings = ast->items[1];
          MalType *body = ast->items[2];

          if (bindings->type != m_list)
            panic ("let* bindings must be a list");

          Env *let_env = env_new (env);

          for (size_t i = 0; i < bindings->count; i += 2)
            {
              MalType *sym = bindings->items[i];
              MalType *val_expr = bindings->items[i + 1];

              if (sym->type != m_symbol)
                panic ("let* binding must be a symbol");

              MalType *val = eval (val_expr, let_env);
              env_set (let_env, sym->sym, val);
            }

          return eval (body, let_env);
        }

      MalType *fn = eval (f, env);
      if (fn->type != m_symbol)
        panic ("attempt to call non-symbol function");

      if (ast->count != 3)
        panic ("only two-argument functions supported");

      MalType *a1 = eval (ast->items[1], env);
      MalType *a2 = eval (ast->items[2], env);

      if (a1->type != m_number || a2->type != m_number)
        panic ("arguments must be numbers");

      if (strcmp (fn->sym, "+") == 0)
        return mal_number (a1->num + a2->num);
      if (strcmp (fn->sym, "-") == 0)
        return mal_number (a1->num - a2->num);
      if (strcmp (fn->sym, "*") == 0)
        return mal_number (a1->num * a2->num);
      if (strcmp (fn->sym, "/") == 0)
        return mal_number (a1->num / a2->num);

      panic ("unknown function");
    default:
      return ast;
    }
}
