#ifndef INVENTORY_H
#define INVENTORY_H

#include "types/types.h"

typedef struct {
    int blockID;
    int count;
} ItemStack;

typedef struct {
    ItemStack slots[50];
} Inventory;

void initInventory(Inventory* inventory);

#endif
