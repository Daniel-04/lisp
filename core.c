#include "core.h"
#include "maltype.h"
#include "printer.h"
#include <stdio.h>
#include <string.h>

MalType *
fn_add (size_t argc, MalType **argv)
{
  double sum = 0;
  for (size_t i = 0; i < argc; i++)
    {
      if (argv[i]->type != m_number)
        panic ("+ requires numbers");
      sum += argv[i]->num;
    }
  return mal_number (sum);
}

MalType *
fn_sub (size_t argc, MalType **argv)
{
  ASSERT_ARGC (argc, 2);
  if (argv[0]->type != m_number || argv[1]->type != m_number)
    panic ("- requires numbers");
  return mal_number (argv[0]->num - argv[1]->num);
}

MalType *
fn_mul (size_t argc, MalType **argv)
{
  ASSERT_ARGC (argc, 2);
  if (argv[0]->type != m_number || argv[1]->type != m_number)
    panic ("* requires numbers");
  return mal_number (argv[0]->num * argv[1]->num);
}

MalType *
fn_div (size_t argc, MalType **argv)
{
  ASSERT_ARGC (argc, 2);
  if (argv[0]->type != m_number || argv[1]->type != m_number)
    panic ("/ requires numbers");
  return mal_number (argv[0]->num / argv[1]->num);
}

MalType *
fn_list (size_t argc, MalType **argv)
{
  MalType *list = mal_list ();
  for (size_t i = 0; i < argc; i++)
    mal_list_push (list, argv[i]);
  return list;
}

MalType *
fn_is_list (size_t argc, MalType **argv)
{
  ASSERT_ARGC (argc, 1);
  return argv[0]->type == m_list ? mal_bool (1) : mal_bool (0);
}

MalType *
fn_is_empty (size_t argc, MalType **argv)
{
  ASSERT_ARGC (argc, 1);
  if (argv[0]->type != m_list)
    panic ("empty? requires list");
  return argv[0]->count == 0 ? mal_bool (1) : mal_bool (0);
}

MalType *
fn_count (size_t argc, MalType **argv)
{
  ASSERT_ARGC (argc, 1);
  if (argv[0]->type != m_list)
    return mal_number (0);
  return mal_number ((double)argv[0]->count);
}

int
equal (MalType *a, MalType *b)
{
  if (a->type != b->type)
    return 0;
  switch (a->type)
    {
    case m_nil:
      return 1;
    case m_bool:
      return a->num == b->num;
    case m_number:
      return a->num == b->num;
    case m_string:
    case m_symbol:
      return strcmp (a->sym, b->sym) == 0;
    case m_list:
      if (a->count != b->count)
        return 0;
      for (size_t i = 0; i < a->count; i++)
        if (!equal (a->items[i], b->items[i]))
          return 0;
      return 1;
    default:
      return 0;
    }
}

MalType *
fn_equal (size_t argc, MalType **argv)
{
  ASSERT_ARGC (argc, 2);
  return equal (argv[0], argv[1]) ? mal_bool (1) : mal_bool (0);
}

MalType *
fn_cmp (size_t argc, MalType **argv, int op)
{
  ASSERT_ARGC (argc, 2);
  if (argv[0]->type != m_number || argv[1]->type != m_number)
    panic ("cmp requires numbers");
  double a = argv[0]->num;
  double b = argv[1]->num;
  int res = 0;
  switch (op)
    {
    case 0:
      res = (a < b);
      break;
    case 1:
      res = (a <= b);
      break;
    case 2:
      res = (a > b);
      break;
    case 3:
      res = (a >= b);
      break;
    }
  return res ? mal_bool (1) : mal_bool (0);
}

MalType *
fn_lt (size_t argc, MalType **argv)
{
  return fn_cmp (argc, argv, 0);
}
MalType *
fn_le (size_t argc, MalType **argv)
{
  return fn_cmp (argc, argv, 1);
}
MalType *
fn_gt (size_t argc, MalType **argv)
{
  return fn_cmp (argc, argv, 2);
}
MalType *
fn_ge (size_t argc, MalType **argv)
{
  return fn_cmp (argc, argv, 3);
}

MalType *
fn_prn (size_t argc, MalType **argv)
{
  ASSERT_ARGC (argc, 1);
  pr_str (argv[0]);
  printf ("\n");
  return mal_nil ();
}

void
core_env_init (Env *env)
{
  env_set (env, "+", mal_fn_native (fn_add));
  env_set (env, "-", mal_fn_native (fn_sub));
  env_set (env, "*", mal_fn_native (fn_mul));
  env_set (env, "/", mal_fn_native (fn_div));
  env_set (env, "list", mal_fn_native (fn_list));
  env_set (env, "list?", mal_fn_native (fn_is_list));
  env_set (env, "empty?", mal_fn_native (fn_is_empty));
  env_set (env, "count", mal_fn_native (fn_count));
  env_set (env, "=", mal_fn_native (fn_equal));
  env_set (env, "<", mal_fn_native (fn_lt));
  env_set (env, "<=", mal_fn_native (fn_le));
  env_set (env, ">", mal_fn_native (fn_gt));
  env_set (env, ">=", mal_fn_native (fn_ge));
  env_set (env, "prn", mal_fn_native (fn_prn));
}
