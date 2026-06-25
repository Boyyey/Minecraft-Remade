#include "inventory/inventory.h"
#include <string.h>

void initInventory(Inventory* inventory) {
    memset(inventory->slots, 0, sizeof(inventory->slots));
}
