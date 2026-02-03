#ifndef CORE_H_
#define CORE_H_

#include "env.h"

MalType *fn_add (size_t argc, MalType **argv);
MalType *fn_sub (size_t argc, MalType **argv);
MalType *fn_mul (size_t argc, MalType **argv);
MalType *fn_div (size_t argc, MalType **argv);
MalType *fn_list (size_t argc, MalType **argv);
MalType *fn_is_list (size_t argc, MalType **argv);
MalType *fn_is_empty (size_t argc, MalType **argv);
MalType *fn_count (size_t argc, MalType **argv);
int equal (MalType *a, MalType *b);
MalType *fn_equal (size_t argc, MalType **argv);
MalType *fn_cmp (size_t argc, MalType **argv, int op);
MalType *fn_lt (size_t argc, MalType **argv);
MalType *fn_le (size_t argc, MalType **argv);
MalType *fn_gt (size_t argc, MalType **argv);
MalType *fn_ge (size_t argc, MalType **argv);
MalType *fn_prn (size_t argc, MalType **argv);
MalType *fn_read_string (size_t argc, MalType **argv);
MalType *fn_slurp (size_t argc, MalType **argv);
MalType *fn_atom (size_t argc, MalType **argv);
MalType *fn_is_atom (size_t argc, MalType **argv);
MalType *fn_deref (size_t argc, MalType **argv);
MalType *fn_reset (size_t argc, MalType **argv);
MalType *fn_swap (size_t argc, MalType **argv);
MalType *fn_cons (size_t argc, MalType **argv);
MalType *fn_concat (size_t argc, MalType **argv);

void core_env_init (Env *env);

#define ASSERT_ARGC(count, exact)                                             \
  if (argc != (exact))                                                        \
  panic ("invalid argument count")

#endif // CORE_H_
