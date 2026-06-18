CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
LDFLAGS = -lglfw3 -lopengl32 -lglu32 -lm

SRC = src/main.c src/render.c src/world.c src/player.c src/redstone.c src/blocks.c src/inventory.c src/math.c src/collision.c src/chunk.c src/sky.c src/menu.c src/save.c src/command.c src/types.c src/texture.c src/lighting.c src/frustum.c
OBJ = $(addprefix build/,$(notdir $(SRC:.c=.o)))
EXEC = build/minecraft.exe

all: $(EXEC)

$(EXEC): $(OBJ) | build
	$(CC) $(OBJ) -o $(EXEC) $(LDFLAGS)

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

clean:
	rm -rf build

run: $(EXEC)
	.\$(EXEC)

.PHONY: all clean run
