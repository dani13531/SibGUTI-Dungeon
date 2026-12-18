#include "items/items.h"
#include <string.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>


InventoryItem get_random_item(void) {
    int i = rand() % DEFINED_ITEMS_COUNT;
    return DEFINED_ITEMS[i];
}


void get_item_info(const InventoryItem *item, char *text_buff, size_t buff_size) {
    switch (item->type) {
        case ITEM_WEAPON:
            snprintf(text_buff, buff_size, "%s (оружие)\n - 🗡️ (урон) - %d\n - ✨ (крит. шанс) - %d%%", item->name, item->damage, (int)(item->crit_chance * 100));
            break;
        case ITEM_ARMOR:
            snprintf(text_buff, buff_size, "%s (броня)\n - 🛡️ (защита) - %d\n - ❤️ (бонус к хп) - %d", item->name, item->defence, item->hp_bonus);
            break;
        case ITEM_HEAL_POTION:
            snprintf(text_buff, buff_size, "%s (восстанавливает %d ❤️)", item->name, item->hp_heal);
            break;
        case ITEM_NONETYPE:
        default:
            snprintf(text_buff, buff_size, "%s", item->name);
    }
    
}