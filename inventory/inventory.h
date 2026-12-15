#pragma once

#include "items/items.h"

#define MAX_INVENTORY_SIZE 20

typedef struct Inventory {
    InventoryItem items[MAX_INVENTORY_SIZE];
    int normal_items_count;
} Inventory;

Inventory get_empty_inventory(void);

// Возвращает 0 при успехе, 1 если инвентарь полон.
int inventory_add(Inventory *inv, InventoryItem *item);

// Выводит на экран содержимое всего инвентаря
void show_inventory(const Inventory *inv);
