# Not Minecraft

A voxel-based sandbox game written in C from scratch with OpenGL rendering, featuring a comprehensive redstone system, chunk-based world generation, and a day/night cycle.

## Features

### Core Gameplay
- **60+ Blocks and Items**: Including stone, dirt, grass, ores, planks, wool, metal blocks, redstone components, and more
- **Chunk-based World**: 64x64x64 procedurally generated terrain with Perlin noise and chunk optimization
- **First-Person Controls**: WASD movement, mouse look, space/ctrl for vertical movement
- **Block Interaction**: Left-click to break blocks, right-click to place blocks
- **Collision Detection**: Full collision system for walking on blocks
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
- **Command Block**: Execute commands when powered

### World Features
- **Chunk System**: 16x16x16 chunks for optimized rendering
- **Frustum Culling**: Only render visible chunks
- **Procedural Terrain**: Perlin noise-based generation with biomes, caves, and trees
- **Day/Night Cycle**: 2-minute day cycle with dynamic lighting
- **Sky Rendering**: Dynamic sky color based on time of day
- **Lighting System**: Ambient and directional lighting that changes with time

### UI/Menu System
- **Main Menu**: Artistic design with gradient backgrounds and grid patterns
- **Settings Menu**: Adjustable FOV, render distance, and VSync
- **World Creation**: Create new worlds with custom names
- **Bitmap Font Rendering**: Custom text rendering without external dependencies
- **Command Bar**: In-game command system

### Rendering
- OpenGL-based 3D rendering with legacy OpenGL
- Face culling for performance
- Wireframe toggle (F key)
- Debug info toggle (H key)

## Building

### Prerequisites
- GCC compiler (MinGW on Windows)
- GLFW3 library
- OpenGL
- GLU
- Make (or use build.bat on Windows)

### Compilation

#### Using Make (Linux/Mac/MinGW)
```bash
make clean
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

### Menu
- **1**: Play Game
- **2**: Settings
- **3**: New World
- **ESC**: Exit
- **Arrow Keys**: Adjust settings
- **V**: Toggle VSync
- **B**: Back
- **ENTER**: Create World

### Gameplay
- **WASD**: Move
- **Mouse**: Look around
- **Space**: Move up
- **Left Ctrl**: Move down
- **Left Click**: Break block
- **Right Click**: Place block
- **1-9**: Select hotbar slot
- **F**: Toggle wireframe mode
- **H**: Toggle debug info
- **ESC**: Return to menu
- **/**: Open command bar

## Project Structure

```
Minecraft-Remade/
├── src/
│   ├── main.c          # Main game loop and input handling
│   ├── main.h          # Core data structures
│   ├── blocks.c/h      # Block definitions and properties
│   ├── world.c/h       # World generation and management
│   ├── chunk.c/h       # Chunk system and mesh generation
│   ├── player.c/h      # Player initialization
│   ├── render.c/h      # OpenGL rendering
│   ├── redstone.c/h    # Redstone system implementation
│   ├── inventory.c/h   # Inventory management
│   ├── collision.c/h   # Collision detection
│   ├── sky.c/h         # Sky rendering and day/night cycle
│   ├── lighting.c/h    # Dynamic lighting system
│   ├── frustum.c/h     # Frustum culling
│   ├── texture.c/h     # Texture loading system
│   ├── menu.c/h        # UI and menu system
│   ├── save.c/h        # World save/load system
│   ├── command.c/h     # Command system
│   ├── math.c/h        # Vector math functions
│   └── types.c/h       # Common type definitions
├── build/              # Compiled files (generated)
├── Makefile            # Build configuration
├── build.bat           # Windows build script
├── LICENSE             # MIT License
└── README.md           # This file
```

## Technical Details

- **Language**: C (C99 standard)
- **Graphics**: OpenGL 1.x (legacy) with GLFW
- **World Size**: 64x64x64 blocks
- **Chunk Size**: 16x16x16 blocks
- **Render Distance**: 4 chunks (configurable)
- **Day Length**: 120 seconds (2 minutes)
- **Redstone Tick Rate**: 20 ticks per second (0.05s per tick)
- **Signal Strength**: 0-15 levels

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Author

AmirHosseinRasti

## Notes

This is a voxel-based sandbox game inspired by Minecraft, featuring a fully functional redstone system, chunk-based world generation, and dynamic lighting. The project demonstrates game development in C with OpenGL, including procedural terrain generation, collision detection, and a complete UI system.
