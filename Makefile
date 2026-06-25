CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -Isrc
LDFLAGS = -lglfw3 -lopengl32 -lglu32 -lm

SRC = src/core/main.c src/render/render.c src/world/world.c src/player/player.c src/redstone/redstone.c src/blocks/blocks.c src/inventory/inventory.c src/math/math.c src/collision/collision.c src/chunk/chunk.c src/sky/sky.c src/menu/menu.c src/save/save.c src/command/command.c src/types/types.c src/texture/texture.c src/lighting/lighting.c src/frustum/frustum.c
OBJ = $(SRC:.c=.o)
EXEC = build/minecraft.exe

all: $(EXEC)

$(EXEC): $(OBJ) | build
	$(CC) $(OBJ) -o $(EXEC) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

clean:
	rm -rf build src/**/*.o

run: $(EXEC)
	.\$(EXEC)

.PHONY: all clean run
