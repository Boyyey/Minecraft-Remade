#ifndef BLOCKS_H
#define BLOCKS_H

#include "types/types.h"

// Block IDs (50 blocks)
#define BLOCK_AIR 0
#define BLOCK_STONE 1
#define BLOCK_DIRT 2
#define BLOCK_GRASS 3
#define BLOCK_COBBLESTONE 4
#define BLOCK_PLANKS_OAK 5
#define BLOCK_PLANKS_SPRUCE 6
#define BLOCK_PLANKS_BIRCH 7
#define BLOCK_PLANKS_JUNGLE 8
#define BLOCK_BEDROCK 9
#define BLOCK_SAND 10
#define BLOCK_GRAVEL 11
#define BLOCK_COAL_ORE 12
#define BLOCK_IRON_ORE 13
#define BLOCK_GOLD_ORE 14
#define BLOCK_DIAMOND_ORE 15
#define BLOCK_REDSTONE_ORE 16
#define BLOCK_GLASS 17
#define BLOCK_BRICK 18
#define BLOCK_OBSIDIAN 19
#define BLOCK_NETHERRACK 20
#define BLOCK_SOUL_SAND 21
#define BLOCK_GLOWSTONE 22
#define BLOCK_WOOL_WHITE 23
#define BLOCK_WOOL_BLACK 24
#define BLOCK_WOOL_RED 25
#define BLOCK_WOOL_GREEN 26
#define BLOCK_WOOL_BLUE 27
#define BLOCK_GOLD_BLOCK 28
#define BLOCK_IRON_BLOCK 29
#define BLOCK_DIAMOND_BLOCK 30
#define BLOCK_EMERALD_BLOCK 31
#define BLOCK_REDSTONE_BLOCK 32
#define BLOCK_LAPIS_BLOCK 33
#define BLOCK_QUARTZ_BLOCK 34
#define BLOCK_PURPUR_BLOCK 35
#define BLOCK_PRISMARINE 36
#define BLOCK_SEA_LANTERN 37
#define BLOCK_END_STONE 38
#define BLOCK_END_BRICKS 39
#define BLOCK_MAGMA_BLOCK 40
#define BLOCK_NETHER_BRICK 41
#define BLOCK_RED_SANDSTONE 42
#define BLOCK_SANDSTONE 43
#define BLOCK_REDSTONE_WIRE 44
#define BLOCK_REDSTONE_TORCH 45
#define BLOCK_LEVER 46
#define BLOCK_STONE_BUTTON 47
#define BLOCK_REPEATER 48
#define BLOCK_COMPARATOR 49
#define BLOCK_PISTON 50
#define BLOCK_STICKY_PISTON 51
#define BLOCK_REDSTONE_LAMP 52
#define BLOCK_OBSERVER 53
#define BLOCK_HOPPER 54
#define BLOCK_DROPPER 55
#define BLOCK_DISPENSER 56
#define BLOCK_NOTE_BLOCK 57
#define BLOCK_COMMAND_BLOCK 58
#define BLOCK_SNOW_BLOCK 59

// Block properties
typedef struct {
    int solid;
    int transparent;
    int emitLight;
    BlockColor color;
    float hardness;
    int redstoneConductor;
    int redstoneSource;
    int maxRedstonePower;
} BlockProperties;

void initBlocks();
BlockProperties getBlockProperties(int blockID);
BlockColor getBlockColor(int blockID);
const char* getBlockName(int blockID);
int isBlockSolid(int blockID);
int isBlockTransparent(int blockID);

#endif
