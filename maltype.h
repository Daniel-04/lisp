#ifndef MALTYPE_H_
#define MALTYPE_H_

typedef struct Map Map;
typedef struct MalType MalType;
typedef struct Entry Entry;

struct Map
{
  struct Entry
  {
    MalType *key;
    MalType *val;
    int psl;
  } *buf;
  int capacity;
  int count;
};

typedef enum
{
  m_nil = 0,
  m_list,
  m_map,
  m_function,
  /* m_true, */
  /* m_false, */
  /* m_string, */
  m_number,
  m_symbol,
} MalTag;

struct MalType
{
  union
  {
    struct
    {
      MalType *next;
      MalType *data;
    };
    Map *map;
    MalType *(*fun) (MalType *);
    char *sym;
    double num;
  };
  MalTag type;
};

int MalType_cmp (MalType *a, MalType *b);
int MalType_hash (MalType *a);
void Map_grow (Map *map);
void Map_insert (Map *map, MalType *key, MalType *val);
MalType *Map_get (Map *map, MalType *key);
void Map_remove (Map *map, MalType *key);

MalType *add (MalType *args);
MalType *sub (MalType *args);

#define MAP_LOAD_FACTOR 0.7
#define MAP_SIZE_BUMP 93

#define LIST_IS_END(curr) ((curr) == NULL)
#define LIST_FOR_EACH(curr) for (; !LIST_IS_END (curr); (curr) = (curr)->next)

#endif // MALTYPE_H_
