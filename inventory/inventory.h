#pragma once

#include "items/items.h"

// НЕ МЕНЯТЬ!!!
// Для упрощения в многих местах учитывается, что индексы предметов в рюкзаке - ЦИФРЫ (то есть от 0 до 9 вкл.)
#define MAX_INVENTORY_SIZE 10

typedef struct Inventory {
    InventoryItem items[MAX_INVENTORY_SIZE];
    int normal_items_count;
} Inventory;

Inventory get_empty_inventory(void);

// Возвращает 0 при успехе, 1 если инвентарь полон.
int add_to_inventory(InventoryItem *item, Inventory *inv);

// Выводит на экран содержимое всего инвентаря
void show_inventory(const Inventory *inv);
