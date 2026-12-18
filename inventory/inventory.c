#include "inventory/inventory.h"

#include <stdio.h>
#include "common/common.h"

Inventory get_empty_inventory(void) {
    Inventory inv = { .normal_items_count = 0 };
    for (int i = 0; i < MAX_INVENTORY_SIZE; i++) {
        inv.items[i] = ITEM_NONE;
    }

    return inv;
}

// Добавление предмета в инвентарь.
// Проверяет, не переполнен ли инвентарь.
// Возвращает 0 при успехе, 1 если места нет.
int add_to_inventory(InventoryItem *item, Inventory *inv) {
    if (inv->normal_items_count >= MAX_INVENTORY_SIZE) {
        return 1;
    }

    for (int i = 0; i < MAX_INVENTORY_SIZE; i++) {
        if (inv->items[i].type == ITEM_NONETYPE) {
            inv->items[i] = *item;
            inv->normal_items_count++;
            break;
        }
    }

    return 0;
}


// Выводит на экран содержимое всего инвентаря
void show_inventory(const Inventory *inv) {
    char inv_header[64];
    snprintf(inv_header, sizeof(inv_header), "--- ИНВЕНТАРЬ (%d/%d) ---\n\n", inv->normal_items_count, MAX_INVENTORY_SIZE);
    print_colored_text(inv_header, COLOR_MAGENTA);
    for (int i = 0; i < MAX_INVENTORY_SIZE; i++) {
        char item_info[256];
        get_item_info(&inv->items[i], item_info, sizeof(item_info));
        printf("%d. %s\n\n", i, item_info);
    }
}
