#ifndef DEFS_H_
#define DEFS_H_

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define panic(s)                                                              \
  do                                                                          \
    {                                                                         \
      fprintf (stderr, "%s:%u: Error: %s\n", __FILE__, (u32)__LINE__, #s);    \
      abort ();                                                               \
    }                                                                         \
  while (0)

#ifndef assert
#define assert(e)                                                             \
  ((void)((e)                                                                 \
          || (fprintf (stderr, "%s:%u: Assertion failed: %s\n", __FILE__,     \
                       (u32)__LINE__, #e),                                    \
              abort (), 0)))
#endif

typedef uint64_t u64;
typedef uint32_t u32;
typedef uint16_t u16;
typedef uint8_t u8;

typedef int64_t i64;
typedef int32_t i32;
typedef int16_t i16;
typedef int8_t i8;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLAMP(x, lo, hi) (MAX ((lo), MIN ((x), (hi))))

#endif // DEFS_H_
