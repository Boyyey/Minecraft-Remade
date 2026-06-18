@echo off
echo Compiling Minecraft Remade...

gcc -c src/main.c -o main.o -Wall -Wextra -std=c99 -O2
gcc -c src/render.c -o render.o -Wall -Wextra -std=c99 -O2
gcc -c src/world.c -o world.o -Wall -Wextra -std=c99 -O2
gcc -c src/player.c -o player.o -Wall -Wextra -std=c99 -O2
gcc -c src/redstone.c -o redstone.o -Wall -Wextra -std=c99 -O2
gcc -c src/blocks.c -o blocks.o -Wall -Wextra -std=c99 -O2
gcc -c src/inventory.c -o inventory.o -Wall -Wextra -std=c99 -O2
gcc -c src/math.c -o math.o -Wall -Wextra -std=c99 -O2

gcc main.o render.o world.o player.o redstone.o blocks.o inventory.o math.o -o minecraft.exe -lglfw3 -lopengl32 -lglu32 -lm

if %ERRORLEVEL% EQU 0 (
    echo Compilation successful!
    echo Run minecraft.exe to play
) else (
    echo Compilation failed!
)

pause
