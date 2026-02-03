#include "reader.h"
#include "mem.h"
#include <string.h>

static char *reader_peek (Reader *r);
static char *reader_next (Reader *r);
static char **tokenize (const char *input, size_t *out_count);
static MalType *read_atom (Reader *r);
static MalType *read_list (Reader *r);
static MalType *read_form (Reader *r);

static char *
reader_peek (Reader *r)
{
  if (r->pos >= r->count)
    return NULL;
  return r->items[r->pos];
}

static char *
reader_next (Reader *r)
{
  if (r->pos >= r->count)
    return NULL;
  return r->items[r->pos++];
}

static char **
tokenize (const char *input, size_t *out_count)
{
  size_t cap = 16;
  size_t count = 0;
  char **tokens = ALLOC (sizeof (char *) * cap);

  const char *p = input;

  while (*p)
    {
      while (*p && (*p == ' ' || *p == '\n' || *p == '\t'))
        p++;

      if (!*p)
        break;

      if (*p == '(' || *p == ')' || *p == '\'' || *p == '`' || *p == '~'
          || *p == '@')
        {
          if (*p == '~' && *(p + 1) == '@')
            {
              tokens[count++] = strdup ("~@");
              p += 2;
            }
          else
            {
              char buf[2] = { *p, 0 };
              tokens[count++] = strdup (buf);
              p++;
            }
        }
      else
        {
          const char *start = p;
          while (*p && *p != ' ' && *p != '\n' && *p != '\t' && *p != '('
                 && *p != ')' && *p != '\'' && *p != '`' && *p != '~'
                 && *p != '@')
            {
              p++;
            }

          size_t len = p - start;
          char *tok = ALLOC (len + 1);
          memcpy (tok, start, len);
          tok[len] = '\0';
          tokens[count++] = tok;
        }

      if (count >= cap)
        {
          cap *= 2;
          REALLOC (tokens, sizeof (char *) * cap);
        }
    }

  *out_count = count;
  return tokens;
}

static MalType *
read_atom (Reader *r)
{
  char *tok = reader_next (r);

  size_t len = strlen (tok);
  if (len >= 2 && tok[0] == '"' && tok[len - 1] == '"')
    {
      tok[len - 1] = '\0';
      return mal_string (tok + 1);
    }

  char *end;
  double num = strtod (tok, &end);
  if (*end == '\0')
    return mal_number (num);

  return mal_symbol (tok);
}

static MalType *
read_list (Reader *r)
{
  // '('
  reader_next (r);

  MalType *list = mal_list ();

  while (1)
    {
      char *tok = reader_peek (r);
      if (!tok)
        panic ("unexpected EOF while reading list");

      if (strcmp (tok, ")") == 0)
        {
          reader_next (r);
          break;
        }

      mal_list_push (list, read_form (r));
    }

  return list;
}

static MalType *
read_form (Reader *r)
{
  char *tok = reader_peek (r);

  if (!tok)
    panic ("unexpected EOF");

  if (strcmp (tok, "'") == 0)
    {
      reader_next (r);
      MalType *lst = mal_list ();
      mal_list_push (lst, mal_symbol ("quote"));
      mal_list_push (lst, read_form (r));
      return lst;
    }

  if (strcmp (tok, "`") == 0)
    {
      reader_next (r);
      MalType *lst = mal_list ();
      mal_list_push (lst, mal_symbol ("quasiquote"));
      mal_list_push (lst, read_form (r));
      return lst;
    }

  if (strcmp (tok, "~") == 0)
    {
      reader_next (r);
      MalType *lst = mal_list ();
      mal_list_push (lst, mal_symbol ("unquote"));
      mal_list_push (lst, read_form (r));
      return lst;
    }

  if (strcmp (tok, "~@") == 0)
    {
      reader_next (r);
      MalType *lst = mal_list ();
      mal_list_push (lst, mal_symbol ("splice-unquote"));
      mal_list_push (lst, read_form (r));
      return lst;
    }

  if (strcmp (tok, "@") == 0)
    {
      reader_next (r);
      MalType *lst = mal_list ();
      mal_list_push (lst, mal_symbol ("deref"));
      mal_list_push (lst, read_form (r));
      return lst;
    }

  if (strcmp (tok, "(") == 0)
    return read_list (r);

  return read_atom (r);
}

MalType *
read_str (const char *input)
{
  size_t count = 0;
  char **tokens = tokenize (input, &count);

  Reader r = {
    .items = tokens,
    .count = count,
    .pos = 0,
  };

  if (count == 0)
    return NULL;

  return read_form (&r);
}
