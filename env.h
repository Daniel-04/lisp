#ifndef ENV_H_
#define ENV_H_

#include "maltype.h"
#include "mem.h"
#include <string.h>

typedef struct
{
  char *name;
  MalType *value;
} EnvEntry;

typedef struct Env
{
  EnvEntry *entries;
  size_t count;
  size_t capacity;
  struct Env *outer;
} Env;

Env *env_new (Env *outer);
void env_init (Env *env);
void env_set (Env *env, const char *name, MalType *value);
MalType *env_get (Env *env, const char *name);

#endif // ENV_H_
