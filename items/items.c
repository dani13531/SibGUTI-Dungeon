#include <stdio.h>
#include <string.h>
#include "items/items.h"

// Инициализация инвентаря: счётчик предметов = 0
void inventory_init(Inventory *inv) {
    inv->count = 0;
}

// Добавление предмета в инвентарь.
// Проверяет, не переполнен ли инвентарь.
// Возвращает 1 при успехе, 0 если места нет.
int inventory_add(Inventory *inv, Item item) {
    if (inv->count >= MAX_INVENTORY_SIZE) {
        printf("Инвентарь полон!\n");
        return 0;
    }
    inv->items[inv->count] = item;  // копируем структуру в массив
    inv->count++;
    return 1;
}

// Печать информации об одном предмете.
// В зависимости от поля type выводит соответствующие данные из union.
void item_print(const Item *item) {
    printf("%s", item->name);
    switch (item->type) {
        case ITEM_WEAPON:
            printf(" (Оружие, урон: %d)", item->data.weapon.damage);
            break;
        case ITEM_ARMOR:
            printf(" (Броня, защита: %d)", item->data.armor.defense);
            break;
        case ITEM_GOLD:
            printf(" (Золото: %d монет)", item->data.gold_amount);
            break;
        case ITEM_POTION:
            printf(" (Зелье, лечит на: %d)", item->data.potion_heal);
            break;
        default:
            printf(" (Неизвестный предмет)");
            break;
    }
    printf("\n");
}

// Печать всего инвентаря: перебирает все добавленные предметы
void inventory_print(const Inventory *inv) {
    printf("--- ИНВЕНТАРЬ (%d/%d) ---\n", inv->count, MAX_INVENTORY_SIZE);
    for (int i = 0; i < inv->count; i++) {
        printf("%d. ", i + 1);
        item_print(&inv->items[i]);  // передаём адрес предмета
    }
}
