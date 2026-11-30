CC      ?= cc
CFLAGS  ?= -std=c11 -Wall -Wextra -g
CPPFLAGS += -MMD -MP $(shell pkg-config --cflags raylib)
LDLIBS  += $(shell pkg-config --libs raylib)

SRC := $(wildcard src/*.c)
OBJ := $(SRC:src/%.c=obj/%.o)
BIN := bin/snake

all: $(BIN)

$(BIN): $(OBJ) | bin
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

obj/%.o: src/%.c | obj
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

bin obj:
	mkdir -p $@

run: $(BIN)
	./$(BIN)

clean:
	rm -rf obj/* bin/*

-include $(OBJ:.o=.d)

.PHONY: all run clean
