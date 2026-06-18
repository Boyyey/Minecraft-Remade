# Minecraft Remade

A Minecraft clone written in C from scratch with OpenGL rendering and a comprehensive redstone system.

## Features

### Core Gameplay
- **50+ Blocks and Items**: Including stone, dirt, grass, ores, planks, wool, metal blocks, and more
- **Voxel-based World**: 64x64x64 procedurally generated terrain with Perlin noise
- **First-Person Controls**: WASD movement, mouse look, space/ctrl for vertical movement
- **Block Interaction**: Left-click to break blocks, right-click to place blocks
- **Inventory System**: 9-slot hotbar with block selection (keys 1-9)

### Redstone System
A complete redstone implementation for building complex circuits:

- **Redstone Wire**: Signal propagation with power decay (15 levels)
- **Redstone Torch**: Inverter logic gate
- **Lever**: Toggleable power source
- **Stone Button**: Momentary power source
- **Repeater**: Signal amplification with delay
- **Comparator**: Signal comparison and measurement
- **Pistons**: Regular and sticky pistons for block pushing
- **Redstone Block**: Always-on power source
- **Observer**: Detects block updates and emits pulses
- **Hopper**: Item transport (disabled when powered)
- **Dropper**: Dispenses items when powered
- **Dispenser**: Dispenses items/projectiles when powered
- **Note Block**: Plays notes when powered

### Rendering
- OpenGL-based 3D rendering
- Face culling for performance
- Wireframe toggle (F key)
- Debug info toggle (H key)

## Building

### Prerequisites
- GCC compiler
- GLFW3 library
- OpenGL
- GLU
- Make (or use build.bat on Windows)

### Compilation

#### Using Make (Linux/Mac/MinGW)
```bash
make all
```

#### Using Batch File (Windows)
```bash
build.bat
```

The executable will be created in the `build/` directory as `minecraft.exe`.

### Running
```bash
make run
# or
./build/minecraft.exe
```

## Controls

- **WASD**: Move
- **Mouse**: Look around
- **Space**: Move up
- **Left Ctrl**: Move down
- **Left Click**: Break block
- **Right Click**: Place block
- **1-9**: Select hotbar slot
- **F**: Toggle wireframe mode
- **H**: Toggle debug info
- **ESC**: Exit

## Project Structure

```
Minecraft-Remade/
├── src/
│   ├── main.c          # Main game loop and input handling
│   ├── main.h          # Core data structures
│   ├── blocks.c/h      # Block definitions and properties
│   ├── world.c/h       # World generation and management
│   ├── player.c/h      # Player initialization
│   ├── render.c/h      # OpenGL rendering
│   ├── redstone.c/h    # Redstone system implementation
│   ├── inventory.c/h   # Inventory management
│   └── math.c          # Vector math functions
├── build/              # Compiled files (generated)
├── Makefile            # Build configuration
├── build.bat           # Windows build script
├── LICENSE             # MIT License
└── README.md           # This file
```

## Technical Details

- **Language**: C (C99 standard)
- **Graphics**: OpenGL with GLFW
- **World Size**: 64x64x64 blocks
- **Redstone Tick Rate**: 20 ticks per second (0.05s per tick)
- **Signal Strength**: 0-15 levels

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Author

AmirHosseinRasti

## Notes

This is a simplified Minecraft clone focused on demonstrating redstone mechanics. The redstone system is fully functional and allows for building complex circuits, logic gates, and automated systems.
