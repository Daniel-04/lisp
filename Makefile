CC := gcc
OUT := main

SRCS := $(wildcard *.c)

INCLUDES :=

CFLAGS_RELEASE := -Wall -Wextra -O2 -DNDEBUG
CFLAGS_SAN := -Wall -Wextra -g -fsanitize=address -fno-omit-frame-pointer
CFLAGS_DEBUG := -Wall -Wextra -g

CFLAGS := $(CFLAGS_RELEASE) $(INCLUDES)

all: $(OUT)

debug: CFLAGS := $(CFLAGS_DEBUG) $(INCLUDES)
debug: OUT := debug
debug: $(OUT)

san: CFLAGS := $(CFLAGS_SAN) $(INCLUDES)
san: OUT := san
san: $(OUT)

$(OUT): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(OUT)

clean:
	rm -f $(OUT)

.PHONY: all clean debug san
