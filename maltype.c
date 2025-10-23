#include "maltype.h"
#include "mem.h"
#include <string.h>

int
MalType_cmp (MalType *a, MalType *b)
{
  if (!a || !b || a->type != b->type)
    return a - b;
  switch (a->type)
    {
    case m_symbol:
      return strcmp (a->sym, b->sym);
      break;
    default:
      // TODO: all types
      return a - b;
      break;
    }
}

int
djb2 (char *s)
{
  int hash = 5381;
  for (int i = 0; s[i] != '\0'; i++)
    hash = hash * 33 + s[i];

  return hash;
}

int
MalType_hash (MalType *a)
{
  switch (a->type)
    {
    case m_symbol:
      return djb2 (a->sym);
      break;
    default:
      // TODO: all types
      return 0;
      break;
    }
}

void
Map_grow (Map *map)
{
  int old_capacity = map->capacity;
  Entry *old_buf = map->buf;

  map->capacity = old_capacity * 2 + MAP_SIZE_BUMP;
  map->buf = CALLOC (map->capacity, sizeof (*map->buf));
  map->count = 0;
  for (int i = 0; i < old_capacity; i++)
    {
      if (old_buf[i].psl != 0)
        {
          Map_insert (map, old_buf[i].key, old_buf[i].val);
        }
    }
  FREE (old_buf);
};

void
Map_insert (Map *map, MalType *key, MalType *val)
{
  if (map->count >= map->capacity * MAP_LOAD_FACTOR)
    {
      Map_grow (map);
    }

  int idx = MalType_hash (key) % map->capacity;
  Entry entry = { key, val, 0 };
  do
    {
      entry.psl++;
      if (entry.psl > map->buf[idx].psl)
        {
          Entry tmp = map->buf[idx];
          map->buf[idx] = entry;
          entry = tmp;
        }
      idx = (idx + 1) % map->capacity;
    }
  while (entry.psl != 0);
  map->count++;
}

MalType *
Map_get (Map *map, MalType *key)
{
  int idx = MalType_hash (key) % map->capacity;
  int prev_psl = -1;
  while (MalType_cmp (key, map->buf[idx].key) && prev_psl < map->buf[idx].psl)
    {
      prev_psl = map->buf[idx].psl;
      idx = (idx + 1) % map->capacity;
    }

  if (!MalType_cmp (key, map->buf[idx].key))
    {
      return map->buf[idx].val;
    }
  else
    {
      return NULL;
    }
}

void
Map_remove (Map *map, MalType *key)
{
  if (map->count > 0)
    {
      int idx = MalType_hash (key) % map->capacity;
      int prev_psl = -1;
      while (!MalType_cmp (key, map->buf[idx].key)
             && prev_psl < map->buf[idx].psl)
        {
          prev_psl = map->buf[idx].psl;
          idx = (idx + 1) % map->capacity;
        }
      if (MalType_cmp (key, map->buf[idx].key))
        {
          int prev_idx = idx;
          while (map->buf[idx].psl > 1)
            {
              map->buf[prev_idx] = map->buf[idx];
              map->buf[prev_idx].psl--;
              prev_idx = idx;
              idx = (idx + 1) % map->capacity;
            }
          map->buf[prev_idx].psl = 0;
          map->count--;
        }
    }
}

MalType *
add (MalType *args)
{
  MalType *out = NULL;

  // TODO: arg checking/exceptions, lifted?
  out = NEW (MalType);
  out->type = m_number;

  out->num = args->data->num;
  args = args->next;
  LIST_FOR_EACH (args) { out->num += args->data->num; }

  return out;
}

MalType *
sub (MalType *args)
{
  MalType *out = NULL;

  // TODO: arg checking/exceptions, lifted?
  out = NEW (MalType);
  out->type = m_number;

  out->num = args->data->num;
  args = args->next;
  LIST_FOR_EACH (args) { out->num -= args->data->num; }

  return out;
}
