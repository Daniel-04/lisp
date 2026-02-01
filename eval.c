#include "eval.h"
#include "env.h"
#include "maltype.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

MalType *
eval (MalType *ast, Env *env)
{
  while (1)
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

              ast = body;
              env = let_env;
              continue;
            }

          if (f->type == m_symbol && strcmp (f->sym, "do") == 0)
            {
              for (size_t i = 1; i + 1 < ast->count; i++)
                eval (ast->items[i], env);

              if (ast->count == 1)
                return mal_nil ();

              ast = ast->items[ast->count - 1];
              continue;
            }

          if (f->type == m_symbol && strcmp (f->sym, "if") == 0)
            {
              if (ast->count < 3 || ast->count > 4)
                panic ("if requires 2 or 3 arguments");

              MalType *cond = eval (ast->items[1], env);

              if (cond->type != m_nil && !(cond->type == m_bool && !cond->num))
                ast = ast->items[2];
              else if (ast->count == 4)
                ast = ast->items[3];
              else
                return mal_nil ();

              continue;
            }

          if (f->type == m_symbol && strcmp (f->sym, "fn*") == 0)
            {
              if (ast->count != 3)
                panic ("fn* requires 2 arguments: params and body");

              MalType *params = ast->items[1];
              MalType *body = ast->items[2];

              MalType *fn = NEW (MalType);
              fn->type = m_fn;
              fn->fn.params = params;
              fn->fn.body = body;
              fn->fn.env = env;
              return fn;
            }

          {
            MalType *fn_val = eval (f, env);

            if (fn_val->type == m_symbol)
              {
                if (ast->count != 3)
                  panic ("arithmetic functions require 2 arguments");

                MalType *a1 = eval (ast->items[1], env);
                MalType *a2 = eval (ast->items[2], env);

                if (a1->type != m_number || a2->type != m_number)
                  panic ("arguments must be numbers");

                if (strcmp (fn_val->sym, "+") == 0)
                  return mal_number (a1->num + a2->num);
                else if (strcmp (fn_val->sym, "-") == 0)
                  return mal_number (a1->num - a2->num);
                else if (strcmp (fn_val->sym, "*") == 0)
                  return mal_number (a1->num * a2->num);
                else if (strcmp (fn_val->sym, "/") == 0)
                  return mal_number (a1->num / a2->num);

                panic ("unknown function symbol");
              }
            else if (fn_val->type == m_fn)
              {
                MalType *args = mal_list ();
                for (size_t i = 1; i < ast->count; i++)
                  mal_list_push (args, eval (ast->items[i], env));

                env = env_new_bindings (fn_val->fn.env, fn_val->fn.params,
                                        args);
                ast = fn_val->fn.body;
                continue;
              }
            else
              {
                panic ("attempt to call non-function");
              }
          }

        default:
          return ast;
        }
    }
}
