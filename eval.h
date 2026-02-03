#ifndef EVAL_H_
#define EVAL_H_

#include "env.h"
#include "maltype.h"

MalType *eval (MalType *ast, Env *env);
MalType *quasiquote (MalType *ast);

#endif // EVAL_H_
