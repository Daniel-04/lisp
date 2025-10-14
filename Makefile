CC := gcc
OUT := main

CUTILS_PATH := external/cutils
SRCS := $(wildcard *.c) $(wildcard $(CUTILS_PATH)/*.c)

INCLUDES := -I$(CUTILS_PATH)

CFLAGS_RELEASE := -Wall -Wextra -O2 -DNDEBUG -fopt-info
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
