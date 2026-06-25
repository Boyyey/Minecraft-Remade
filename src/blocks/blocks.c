#include "blocks/blocks.h"
#include <string.h>

BlockProperties blockProperties[100];

void initBlocks() {
    // Initialize all block properties
    for (int i = 0; i < 100; i++) {
        blockProperties[i].solid = 1;
        blockProperties[i].transparent = 0;
        blockProperties[i].emitLight = 0;
        blockProperties[i].hardness = 1.0f;
        blockProperties[i].redstoneConductor = 0;
        blockProperties[i].redstoneSource = 0;
        blockProperties[i].maxRedstonePower = 0;
    }
    
    // AIR
    blockProperties[BLOCK_AIR].solid = 0;
    blockProperties[BLOCK_AIR].transparent = 1;
    blockProperties[BLOCK_AIR].color = (BlockColor){0.9f, 0.9f, 1.0f};
    
    // STONE
    blockProperties[BLOCK_STONE].color = (BlockColor){0.5f, 0.5f, 0.5f};
    blockProperties[BLOCK_STONE].hardness = 1.5f;
    
    // DIRT
    blockProperties[BLOCK_DIRT].color = (BlockColor){0.6f, 0.4f, 0.2f};
    blockProperties[BLOCK_DIRT].hardness = 0.5f;
    
    // GRASS
    blockProperties[BLOCK_GRASS].color = (BlockColor){0.3f, 0.7f, 0.2f};
    blockProperties[BLOCK_GRASS].hardness = 0.6f;
    
    // COBBLESTONE
    blockProperties[BLOCK_COBBLESTONE].color = (BlockColor){0.45f, 0.45f, 0.45f};
    blockProperties[BLOCK_COBBLESTONE].hardness = 2.0f;
    
    // PLANKS
    blockProperties[BLOCK_PLANKS_OAK].color = (BlockColor){0.7f, 0.5f, 0.3f};
    blockProperties[BLOCK_PLANKS_SPRUCE].color = (BlockColor){0.5f, 0.35f, 0.2f};
    blockProperties[BLOCK_PLANKS_BIRCH].color = (BlockColor){0.8f, 0.75f, 0.6f};
    blockProperties[BLOCK_PLANKS_JUNGLE].color = (BlockColor){0.6f, 0.45f, 0.25f};
    
    // BEDROCK
    blockProperties[BLOCK_BEDROCK].color = (BlockColor){0.2f, 0.2f, 0.2f};
    blockProperties[BLOCK_BEDROCK].hardness = 9999.0f;
    
    // SAND
    blockProperties[BLOCK_SAND].color = (BlockColor){0.9f, 0.85f, 0.6f};
    blockProperties[BLOCK_SAND].hardness = 0.5f;
    
    // GRAVEL
    blockProperties[BLOCK_GRAVEL].color = (BlockColor){0.6f, 0.55f, 0.5f};
    blockProperties[BLOCK_GRAVEL].hardness = 0.6f;
    
    // ORES
    blockProperties[BLOCK_COAL_ORE].color = (BlockColor){0.3f, 0.3f, 0.3f};
    blockProperties[BLOCK_IRON_ORE].color = (BlockColor){0.6f, 0.5f, 0.4f};
    blockProperties[BLOCK_GOLD_ORE].color = (BlockColor){0.7f, 0.65f, 0.3f};
    blockProperties[BLOCK_DIAMOND_ORE].color = (BlockColor){0.4f, 0.7f, 0.8f};
    blockProperties[BLOCK_REDSTONE_ORE].color = (BlockColor){0.5f, 0.2f, 0.2f};
    
    // GLASS
    blockProperties[BLOCK_GLASS].color = (BlockColor){0.8f, 0.9f, 0.95f};
    blockProperties[BLOCK_GLASS].transparent = 1;
    blockProperties[BLOCK_GLASS].hardness = 0.3f;
    
    // BRICK
    blockProperties[BLOCK_BRICK].color = (BlockColor){0.6f, 0.3f, 0.2f};
    blockProperties[BLOCK_BRICK].hardness = 2.0f;
    
    // OBSIDIAN
    blockProperties[BLOCK_OBSIDIAN].color = (BlockColor){0.1f, 0.05f, 0.15f};
    blockProperties[BLOCK_OBSIDIAN].hardness = 50.0f;
    
    // NETHER BLOCKS
    blockProperties[BLOCK_NETHERRACK].color = (BlockColor){0.4f, 0.2f, 0.2f};
    blockProperties[BLOCK_SOUL_SAND].color = (BlockColor){0.5f, 0.4f, 0.3f};
    blockProperties[BLOCK_GLOWSTONE].color = (BlockColor){0.9f, 0.8f, 0.5f};
    blockProperties[BLOCK_GLOWSTONE].emitLight = 15;
    blockProperties[BLOCK_MAGMA_BLOCK].color = (BlockColor){0.3f, 0.1f, 0.1f};
    blockProperties[BLOCK_MAGMA_BLOCK].emitLight = 3;
    blockProperties[BLOCK_NETHER_BRICK].color = (BlockColor){0.3f, 0.15f, 0.15f};
    
    // WOOL
    blockProperties[BLOCK_WOOL_WHITE].color = (BlockColor){1.0f, 1.0f, 1.0f};
    blockProperties[BLOCK_WOOL_BLACK].color = (BlockColor){0.1f, 0.1f, 0.1f};
    blockProperties[BLOCK_WOOL_RED].color = (BlockColor){0.8f, 0.2f, 0.2f};
    blockProperties[BLOCK_WOOL_GREEN].color = (BlockColor){0.2f, 0.7f, 0.2f};
    blockProperties[BLOCK_WOOL_BLUE].color = (BlockColor){0.2f, 0.3f, 0.8f};
    
    // METAL BLOCKS
    blockProperties[BLOCK_GOLD_BLOCK].color = (BlockColor){0.9f, 0.8f, 0.3f};
    blockProperties[BLOCK_IRON_BLOCK].color = (BlockColor){0.8f, 0.8f, 0.85f};
    blockProperties[BLOCK_DIAMOND_BLOCK].color = (BlockColor){0.4f, 0.85f, 0.9f};
    blockProperties[BLOCK_EMERALD_BLOCK].color = (BlockColor){0.2f, 0.8f, 0.3f};
    blockProperties[BLOCK_REDSTONE_BLOCK].color = (BlockColor){0.8f, 0.1f, 0.1f};
    blockProperties[BLOCK_REDSTONE_BLOCK].redstoneSource = 1;
    blockProperties[BLOCK_REDSTONE_BLOCK].maxRedstonePower = 15;
    blockProperties[BLOCK_LAPIS_BLOCK].color = (BlockColor){0.2f, 0.3f, 0.8f};
    blockProperties[BLOCK_QUARTZ_BLOCK].color = (BlockColor){0.95f, 0.95f, 0.9f};
    
    // PURPUR & END
    blockProperties[BLOCK_PURPUR_BLOCK].color = (BlockColor){0.7f, 0.5f, 0.7f};
    blockProperties[BLOCK_PRISMARINE].color = (BlockColor){0.4f, 0.7f, 0.7f};
    blockProperties[BLOCK_SEA_LANTERN].color = (BlockColor){0.6f, 0.8f, 0.9f};
    blockProperties[BLOCK_SEA_LANTERN].emitLight = 15;
    blockProperties[BLOCK_END_STONE].color = (BlockColor){0.8f, 0.85f, 0.6f};
    blockProperties[BLOCK_END_BRICKS].color = (BlockColor){0.6f, 0.65f, 0.5f};
    
    // SANDSTONE
    blockProperties[BLOCK_RED_SANDSTONE].color = (BlockColor){0.8f, 0.4f, 0.3f};
    blockProperties[BLOCK_SANDSTONE].color = (BlockColor){0.85f, 0.8f, 0.6f};
    
    // REDSTONE COMPONENTS
    blockProperties[BLOCK_REDSTONE_WIRE].color = (BlockColor){0.8f, 0.0f, 0.0f};
    blockProperties[BLOCK_REDSTONE_WIRE].solid = 0;
    blockProperties[BLOCK_REDSTONE_WIRE].redstoneConductor = 1;
    
    blockProperties[BLOCK_REDSTONE_TORCH].color = (BlockColor){0.8f, 0.0f, 0.0f};
    blockProperties[BLOCK_REDSTONE_TORCH].solid = 0;
    blockProperties[BLOCK_REDSTONE_TORCH].emitLight = 7;
    blockProperties[BLOCK_REDSTONE_TORCH].redstoneSource = 1;
    blockProperties[BLOCK_REDSTONE_TORCH].maxRedstonePower = 15;
    
    blockProperties[BLOCK_LEVER].color = (BlockColor){0.5f, 0.35f, 0.2f};
    blockProperties[BLOCK_LEVER].solid = 0;
    blockProperties[BLOCK_LEVER].redstoneSource = 1;
    blockProperties[BLOCK_LEVER].maxRedstonePower = 15;
    
    blockProperties[BLOCK_STONE_BUTTON].color = (BlockColor){0.5f, 0.5f, 0.5f};
    blockProperties[BLOCK_STONE_BUTTON].solid = 0;
    blockProperties[BLOCK_STONE_BUTTON].redstoneSource = 1;
    blockProperties[BLOCK_STONE_BUTTON].maxRedstonePower = 15;
    
    blockProperties[BLOCK_REPEATER].color = (BlockColor){0.4f, 0.2f, 0.1f};
    blockProperties[BLOCK_REPEATER].solid = 0;
    blockProperties[BLOCK_REPEATER].redstoneConductor = 1;
    
    blockProperties[BLOCK_COMPARATOR].color = (BlockColor){0.5f, 0.3f, 0.2f};
    blockProperties[BLOCK_COMPARATOR].solid = 0;
    blockProperties[BLOCK_COMPARATOR].redstoneConductor = 1;
    
    blockProperties[BLOCK_PISTON].color = (BlockColor){0.6f, 0.5f, 0.4f};
    blockProperties[BLOCK_PISTON].redstoneConductor = 1;
    
    blockProperties[BLOCK_STICKY_PISTON].color = (BlockColor){0.5f, 0.4f, 0.5f};
    blockProperties[BLOCK_STICKY_PISTON].redstoneConductor = 1;
    
    blockProperties[BLOCK_REDSTONE_LAMP].color = (BlockColor){0.6f, 0.4f, 0.4f};
    blockProperties[BLOCK_REDSTONE_LAMP].redstoneConductor = 1;
    
    blockProperties[BLOCK_OBSERVER].color = (BlockColor){0.4f, 0.3f, 0.2f};
    blockProperties[BLOCK_OBSERVER].redstoneConductor = 1;
    
    blockProperties[BLOCK_HOPPER].color = (BlockColor){0.4f, 0.3f, 0.2f};
    blockProperties[BLOCK_HOPPER].redstoneConductor = 1;
    
    blockProperties[BLOCK_DROPPER].color = (BlockColor){0.5f, 0.4f, 0.3f};
    blockProperties[BLOCK_DROPPER].redstoneConductor = 1;
    
    blockProperties[BLOCK_DISPENSER].color = (BlockColor){0.5f, 0.35f, 0.25f};
    blockProperties[BLOCK_DISPENSER].redstoneConductor = 1;
    
    blockProperties[BLOCK_NOTE_BLOCK].color = (BlockColor){0.7f, 0.5f, 0.3f};
    blockProperties[BLOCK_NOTE_BLOCK].redstoneConductor = 1;
    
    blockProperties[BLOCK_COMMAND_BLOCK].color = (BlockColor){0.3f, 0.3f, 0.3f};
    blockProperties[BLOCK_COMMAND_BLOCK].redstoneConductor = 1;
    
    blockProperties[BLOCK_SNOW_BLOCK].color = (BlockColor){0.95f, 0.95f, 1.0f};
    blockProperties[BLOCK_SNOW_BLOCK].redstoneConductor = 1;
}

BlockProperties getBlockProperties(int blockID) {
    if (blockID >= 0 && blockID < 100) {
        return blockProperties[blockID];
    }
    return blockProperties[BLOCK_AIR];
}

BlockColor getBlockColor(int blockID) {
    return getBlockProperties(blockID).color;
}

const char* getBlockName(int blockID) {
    static const char* names[] = {
        "Air", "Stone", "Dirt", "Grass", "Cobblestone",
        "Oak Planks", "Spruce Planks", "Birch Planks", "Jungle Planks", "Bedrock",
        "Sand", "Gravel", "Coal Ore", "Iron Ore", "Gold Ore",
        "Diamond Ore", "Redstone Ore", "Glass", "Brick", "Obsidian",
        "Netherrack", "Soul Sand", "Glowstone", "White Wool", "Black Wool",
        "Red Wool", "Green Wool", "Blue Wool", "Gold Block", "Iron Block",
        "Diamond Block", "Emerald Block", "Redstone Block", "Lapis Block", "Quartz Block",
        "Purpur Block", "Prismarine", "Sea Lantern", "End Stone", "End Bricks",
        "Magma Block", "Nether Brick", "Red Sandstone", "Sandstone", "Redstone Wire",
        "Redstone Torch", "Lever", "Stone Button", "Repeater", "Comparator",
        "Piston", "Sticky Piston", "Redstone Lamp", "Observer", "Hopper",
        "Dropper", "Dispenser", "Note Block", "Command Block", "Snow Block"
    };
    
    if (blockID >= 0 && blockID < 60) {
        return names[blockID];
    }
    return "Unknown";
}

int isBlockSolid(int blockID) {
    return getBlockProperties(blockID).solid;
}

int isBlockTransparent(int blockID) {
    return getBlockProperties(blockID).transparent;
}
