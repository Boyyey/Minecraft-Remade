#include "redstone/redstone.h"
#include "blocks/blocks.h"
#include <stdlib.h>
#include <string.h>

static RedstoneSystem rsSystem;

// Direction constants
#define DIR_DOWN 0
#define DIR_UP 1
#define DIR_NORTH 2
#define DIR_SOUTH 3
#define DIR_WEST 4
#define DIR_EAST 5

// Opposite direction
int getOppositeDirection(int dir) {
    switch (dir) {
        case DIR_DOWN: return DIR_UP;
        case DIR_UP: return DIR_DOWN;
        case DIR_NORTH: return DIR_SOUTH;
        case DIR_SOUTH: return DIR_NORTH;
        case DIR_WEST: return DIR_EAST;
        case DIR_EAST: return DIR_WEST;
        default: return dir;
    }
}

// Get position in direction
void getPositionInDirection(int x, int y, int z, int dir, int* nx, int* ny, int* nz) {
    switch (dir) {
        case DIR_DOWN: *nx = x; *ny = y - 1; *nz = z; break;
        case DIR_UP: *nx = x; *ny = y + 1; *nz = z; break;
        case DIR_NORTH: *nx = x; *ny = y; *nz = z - 1; break;
        case DIR_SOUTH: *nx = x; *ny = y; *nz = z + 1; break;
        case DIR_WEST: *nx = x - 1; *ny = y; *nz = z; break;
        case DIR_EAST: *nx = x + 1; *ny = y; *nz = z; break;
    }
}

void initRedstoneSystem(World* world) {
    rsSystem.updateCount = 0;
    rsSystem.accumulator = 0.0f;
}

void scheduleRedstoneUpdate(World* world, int x, int y, int z, int power, float delay) {
    if (rsSystem.updateCount < 10000) {
        rsSystem.updates[rsSystem.updateCount].x = x;
        rsSystem.updates[rsSystem.updateCount].y = y;
        rsSystem.updates[rsSystem.updateCount].z = z;
        rsSystem.updates[rsSystem.updateCount].power = power;
        rsSystem.updates[rsSystem.updateCount].delay = delay;
        rsSystem.updates[rsSystem.updateCount].active = 1;
        rsSystem.updateCount++;
    }
}

void updateRedstone(World* world, float deltaTime) {
    rsSystem.accumulator += deltaTime;
    
    // Process redstone updates every tick (0.05 seconds)
    while (rsSystem.accumulator >= 0.05f && rsSystem.updateCount > 0) {
        rsSystem.accumulator -= 0.05f;
        
        // Process all pending updates
        for (int i = 0; i < rsSystem.updateCount; i++) {
            if (rsSystem.updates[i].active) {
                rsSystem.updates[i].delay -= 0.05f;
                
                if (rsSystem.updates[i].delay <= 0) {
                    int x = rsSystem.updates[i].x;
                    int y = rsSystem.updates[i].y;
                    int z = rsSystem.updates[i].z;
                    int blockID = getBlock(world, x, y, z);
                    
                    // Update based on block type
                    switch (blockID) {
                        case BLOCK_REDSTONE_WIRE:
                            propagateRedstoneWire(world, x, y, z);
                            break;
                        case BLOCK_REDSTONE_TORCH:
                            updateRedstoneTorch(world, x, y, z);
                            break;
                        case BLOCK_LEVER:
                            updateLever(world, x, y, z);
                            break;
                        case BLOCK_REPEATER:
                            updateRepeater(world, x, y, z);
                            break;
                        case BLOCK_COMPARATOR:
                            updateComparator(world, x, y, z);
                            break;
                        case BLOCK_PISTON:
                            updatePiston(world, x, y, z, 0);
                            break;
                        case BLOCK_STICKY_PISTON:
                            updatePiston(world, x, y, z, 1);
                            break;
                        case BLOCK_OBSERVER:
                            updateObserver(world, x, y, z);
                            break;
                        case BLOCK_HOPPER:
                            updateHopper(world, x, y, z);
                            break;
                        case BLOCK_DROPPER:
                            updateDropper(world, x, y, z);
                            break;
                        case BLOCK_DISPENSER:
                            updateDispenser(world, x, y, z);
                            break;
                        case BLOCK_NOTE_BLOCK:
                            updateNoteBlock(world, x, y, z);
                            break;
                    }
                    
                    rsSystem.updates[i].active = 0;
                }
            }
        }
        
        // Remove inactive updates
        int newCount = 0;
        for (int i = 0; i < rsSystem.updateCount; i++) {
            if (rsSystem.updates[i].active) {
                rsSystem.updates[newCount++] = rsSystem.updates[i];
            }
        }
        rsSystem.updateCount = newCount;
    }
}

void updateRedstoneAround(World* world, int x, int y, int z) {
    // Schedule updates for all adjacent blocks
    for (int dir = 0; dir < 6; dir++) {
        int nx, ny, nz;
        getPositionInDirection(x, y, z, dir, &nx, &ny, &nz);
        scheduleRedstoneUpdate(world, nx, ny, nz, 0, 0);
    }
    scheduleRedstoneUpdate(world, x, y, z, 0, 0);
}

int isPowerSource(World* world, int x, int y, int z) {
    int blockID = getBlock(world, x, y, z);
    BlockProperties props = getBlockProperties(blockID);
    return props.redstoneSource;
}

int canConnectRedstone(World* world, int x, int y, int z, int direction) {
    int blockID = getBlock(world, x, y, z);
    
    // Redstone wire can connect to most blocks
    if (blockID == BLOCK_REDSTONE_WIRE) return 1;
    
    // Power sources
    if (isPowerSource(world, x, y, z)) return 1;
    
    // Solid blocks can conduct power vertically
    BlockProperties props = getBlockProperties(blockID);
    if (props.solid && (direction == DIR_UP || direction == DIR_DOWN)) return 1;
    
    // Redstone conductors
    if (props.redstoneConductor) return 1;
    
    return 0;
}

int getStrongRedstonePower(World* world, int x, int y, int z, int direction) {
    int blockID = getBlock(world, x, y, z);
    BlockProperties props = getBlockProperties(blockID);
    
    if (!props.redstoneSource) return 0;
    
    // Redstone block always emits strong power in all directions
    if (blockID == BLOCK_REDSTONE_BLOCK) {
        return props.maxRedstonePower;
    }
    
    // For other components, check if they're powered
    // This is simplified - in real Minecraft, each component has specific behavior
    int power = getRedstonePower(world, x, y, z);
    return power;
}

int getWeakRedstonePower(World* world, int x, int y, int z, int direction) {
    int blockID = getBlock(world, x, y, z);
    
    // Redstone wire emits weak power
    if (blockID == BLOCK_REDSTONE_WIRE) {
        return getRedstonePower(world, x, y, z);
    }
    
    // Power sources emit strong power which is also weak
    return getStrongRedstonePower(world, x, y, z, direction);
}

void propagateRedstoneWire(World* world, int x, int y, int z) {
    int maxPower = 0;
    
    // Check all neighbors for power sources
    for (int dir = 0; dir < 6; dir++) {
        int nx, ny, nz;
        getPositionInDirection(x, y, z, dir, &nx, &ny, &nz);
        
        int strongPower = getStrongRedstonePower(world, nx, ny, nz, getOppositeDirection(dir));
        int weakPower = getWeakRedstonePower(world, nx, ny, nz, getOppositeDirection(dir));
        
        int neighborPower = (strongPower > weakPower) ? strongPower : weakPower;
        if (neighborPower > maxPower) {
            maxPower = neighborPower;
        }
    }
    
    // Redstone wire loses 1 power per block
    if (maxPower > 0) {
        maxPower--;
    }
    
    int currentPower = getRedstonePower(world, x, y, z);
    
    if (currentPower != maxPower) {
        setRedstonePower(world, x, y, z, maxPower);
        
        // Propagate to connected wires
        for (int dir = 0; dir < 6; dir++) {
            int nx, ny, nz;
            getPositionInDirection(x, y, z, dir, &nx, &ny, &nz);
            
            if (getBlock(world, nx, ny, nz) == BLOCK_REDSTONE_WIRE) {
                scheduleRedstoneUpdate(world, nx, ny, nz, 0, 0);
            }
        }
        
        // Update adjacent blocks
        updateRedstoneAround(world, x, y, z);
    }
}

void updateRedstoneTorch(World* world, int x, int y, int z) {
    // Redstone torch is an inverter - it's on unless powered from the block it's attached to
    int powered = 0;
    
    // Check if the block the torch is attached to is powered
    // Simplified: check all neighbors
    for (int dir = 0; dir < 6; dir++) {
        int nx, ny, nz;
        getPositionInDirection(x, y, z, dir, &nx, &ny, &nz);
        
        if (getStrongRedstonePower(world, nx, ny, nz, getOppositeDirection(dir)) > 0) {
            powered = 1;
            break;
        }
    }
    
    int currentPower = getRedstonePower(world, x, y, z);
    int newPower = powered ? 0 : 15;
    
    if (currentPower != newPower) {
        setRedstonePower(world, x, y, z, newPower);
        updateRedstoneAround(world, x, y, z);
    }
}

void updateLever(World* world, int x, int y, int z) {
    // Lever state is stored in redstone power (0 = off, 15 = on)
    // In a real implementation, you'd toggle this on right-click
    // For now, we'll just propagate the current state
    int power = getRedstonePower(world, x, y, z);
    
    if (power > 0) {
        // Powered - emit signal
        for (int dir = 0; dir < 6; dir++) {
            int nx, ny, nz;
            getPositionInDirection(x, y, z, dir, &nx, &ny, &nz);
            
            if (canConnectRedstone(world, nx, ny, nz, getOppositeDirection(dir))) {
                scheduleRedstoneUpdate(world, nx, ny, nz, power, 0);
            }
        }
    }
}

void updateRepeater(World* world, int x, int y, int z) {
    // Repeater amplifies and delays signal
    // Simplified: just amplify signal from input side
    int inputPower = 0;
    
    // Check input side (simplified - all sides for now)
    for (int dir = 0; dir < 6; dir++) {
        int nx, ny, nz;
        getPositionInDirection(x, y, z, dir, &nx, &ny, &nz);
        
        int power = getWeakRedstonePower(world, nx, ny, nz, getOppositeDirection(dir));
        if (power > inputPower) {
            inputPower = power;
        }
    }
    
    int currentPower = getRedstonePower(world, x, y, z);
    int newPower = inputPower > 0 ? 15 : 0;
    
    if (currentPower != newPower) {
        setRedstonePower(world, x, y, z, newPower);
        updateRedstoneAround(world, x, y, z);
    }
}

void updateComparator(World* world, int x, int y, int z) {
    // Comparator compares signal strength from input side
    // Simplified: pass through signal
    int inputPower = 0;
    
    for (int dir = 0; dir < 6; dir++) {
        int nx, ny, nz;
        getPositionInDirection(x, y, z, dir, &nx, &ny, &nz);
        
        int power = getWeakRedstonePower(world, nx, ny, nz, getOppositeDirection(dir));
        if (power > inputPower) {
            inputPower = power;
        }
    }
    
    int currentPower = getRedstonePower(world, x, y, z);
    
    if (currentPower != inputPower) {
        setRedstonePower(world, x, y, z, inputPower);
        updateRedstoneAround(world, x, y, z);
    }
}

void updatePiston(World* world, int x, int y, int z, int sticky) {
    int power = getRedstonePower(world, x, y, z);
    
    if (power > 0) {
        // Extend piston
        // Simplified: push block in front (assuming north direction)
        int nx = x, ny = y, nz = z + 1;
        int blockToPush = getBlock(world, nx, ny, nz);
        
        if (blockToPush != BLOCK_AIR && blockToPush != BLOCK_BEDROCK) {
            int nnx = nx, nny = ny, nnz = nz + 1;
            if (getBlock(world, nnx, nny, nnz) == BLOCK_AIR) {
                setBlock(world, nnx, nny, nnz, blockToPush);
                setBlock(world, nx, ny, nz, BLOCK_AIR);
                updateRedstoneAround(world, nx, ny, nz);
                updateRedstoneAround(world, nnx, nny, nnz);
            }
        }
    } else if (sticky) {
        // Retract sticky piston (pull block back)
        int nx = x, ny = y, nz = z + 1;
        int blockToPull = getBlock(world, nx, ny, nz);
        
        if (blockToPull != BLOCK_AIR) {
            int nnx = x, nny = y, nnz = z - 1;
            if (getBlock(world, nnx, nny, nnz) == BLOCK_AIR) {
                setBlock(world, nnx, nny, nnz, blockToPull);
                setBlock(world, nx, ny, nz, BLOCK_AIR);
                updateRedstoneAround(world, nx, ny, nz);
                updateRedstoneAround(world, nnx, nny, nnz);
            }
        }
    }
}

void updateObserver(World* world, int x, int y, int z) {
    // Observer detects block updates and emits a pulse
    // Simplified: emit pulse when powered
    int power = getRedstonePower(world, x, y, z);
    
    if (power > 0) {
        // Emit pulse in facing direction (simplified: north)
        int nx = x, ny = y, nz = z + 1;
        
        if (getBlock(world, nx, ny, nz) == BLOCK_REDSTONE_WIRE) {
            setRedstonePower(world, nx, ny, nz, 15);
            scheduleRedstoneUpdate(world, nx, ny, nz, 0, 0);
        }
    }
}

void updateHopper(World* world, int x, int y, int z) {
    int power = getRedstonePower(world, x, y, z);
    
    // Hopper is disabled when powered
    if (power == 0) {
        // Move items from above to below (simplified)
        // In a real implementation, you'd have item entities
    }
}

void updateDropper(World* world, int x, int y, int z) {
    int power = getRedstonePower(world, x, y, z);
    
    if (power > 0) {
        // Drop item in facing direction (simplified: down)
        int nx = x, ny = y - 1, nz = z;
        // Would spawn item entity here
    }
}

void updateDispenser(World* world, int x, int y, int z) {
    int power = getRedstonePower(world, x, y, z);
    
    if (power > 0) {
        // Dispense item in facing direction (simplified: north)
        int nx = x, ny = y, nz = z + 1;
        // Would dispense item/projectile here
    }
}

void updateNoteBlock(World* world, int x, int y, int z) {
    int power = getRedstonePower(world, x, y, z);
    
    if (power > 0) {
        // Play note (simplified - would need audio system)
        // Note pitch depends on block below
    }
}
