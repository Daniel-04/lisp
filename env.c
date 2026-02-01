#include "env.h"
#include <stdlib.h>

Env *
env_new (Env *outer)
{
  Env *env = NEW (Env);
  env->entries = NULL;
  env->count = 0;
  env->capacity = 0;
  env->outer = outer;
  return env;
}

void
env_init (Env *env)
{
  env_set (env, "+", mal_symbol ("+"));
  env_set (env, "-", mal_symbol ("-"));
  env_set (env, "*", mal_symbol ("*"));
  env_set (env, "/", mal_symbol ("/"));
}

void
env_set (Env *env, const char *name, MalType *value)
{
  for (size_t i = 0; i < env->count; i++)
    {
      if (strcmp (env->entries[i].name, name) == 0)
        {
          env->entries[i].value = value;
          return;
        }
    }

  if (env->count == env->capacity)
    {
      env->capacity = env->capacity ? env->capacity * 2 : 4;
      REALLOC (env->entries, sizeof (EnvEntry) * env->capacity);
    }

  env->entries[env->count].name = strdup (name);
  env->entries[env->count].value = value;
  env->count++;
}

MalType *
env_get (Env *env, const char *name)
{
  for (size_t i = 0; i < env->count; i++)
    {
      if (strcmp (env->entries[i].name, name) == 0)
        {
          return env->entries[i].value;
        }
    }
  if (env->outer)
    return env_get (env->outer, name);

  panic ("symbol not found");
}
