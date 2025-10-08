CC := gcc
OUT := main

SRCS := $(shell ls *.c)

CFLAGS_RELEASE := -Wall -Wextra -O2 -DNDEBUG -fopt-info
CFLAGS_SAN := -Wall -Wextra -g -fsanitize=address -fno-omit-frame-pointer
CFLAGS_DEBUG := -Wall -Wextra -g

CFLAGS := $(CFLAGS_RELEASE)

all: $(OUT)

debug: CFLAGS := $(CFLAGS_DEBUG)
debug: OUT := debug
debug: $(OUT)

san: CFLAGS := $(CFLAGS_SAN)
san: OUT := san
san: $(OUT)

$(OUT): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(OUT)

clean:
	rm -f $(OUT)

.PHONY: all clean debug san
