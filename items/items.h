#pragma once

#include <stddef.h>

#define MAX_SIZEOF_NAME_ITEM 64

typedef enum ItemType {
    ITEM_WEAPON,
    ITEM_ARMOR,
    ITEM_HEAL_POTION,
    ITEM_NONETYPE
} ItemType;

typedef struct InventoryItem {
    char name[MAX_SIZEOF_NAME_ITEM];
    ItemType type;
    int damage;
    float crit_chance;
    int hp_bonus;
    int defence;
    int hp_heal;

} InventoryItem;

// ага. дадада.
#define ITEM_NONE (InventoryItem) { .name = "[Пусто]", .type = ITEM_NONETYPE}

#define ITEM_SWORD (InventoryItem) { .name = "Великий Меч", .type = ITEM_WEAPON, .damage = 3, .crit_chance = 0.2}
#define ITEM_STICK (InventoryItem) { .name = "Мощная Палка", .type = ITEM_WEAPON, .damage = 1, .crit_chance = 0.1}
#define ITEM_NUNCH (InventoryItem) { .name = "Нунчаки", .type = ITEM_WEAPON, .damage = 3, .crit_chance = 0.5}
#define ITEM_SPEAR (InventoryItem) { .name = "Копиё", .type = ITEM_WEAPON, .damage = 2, .crit_chance = 0.3}
#define ITEM_HAMMER (InventoryItem) { .name = "Тяжёлая Кувалда", .type = ITEM_WEAPON, .damage = 5, .crit_chance = 0.05}
#define ITEM_DAGGER (InventoryItem) { .name = "Ржавая Заточка", .type = ITEM_WEAPON, .damage = 1, .crit_chance = 0.75}
#define ITEM_KATANA (InventoryItem) { .name = "Клинок Мастера", .type = ITEM_WEAPON, .damage = 4, .crit_chance = 0.4}
#define ITEM_KEYBOARD (InventoryItem) { .name = "Механическая Клавиатура", .type = ITEM_WEAPON, .damage = 2, .crit_chance = 0.45}


#define ITEM_CLOAK (InventoryItem) { .name = "Плащ Путника", .type = ITEM_ARMOR, .hp_bonus = 3, .defence = 1}
#define ITEM_LATY (InventoryItem) { .name = "Рыцарские Латы", .type = ITEM_ARMOR, .hp_bonus = 4, .defence = 4}
#define ITEM_PAPER (InventoryItem) { .name = "Бумажная накидка", .type = ITEM_ARMOR, .hp_bonus = 1, .defence = 0}
#define ITEM_SUIT (InventoryItem) { .name = "Деловой костюм", .type = ITEM_ARMOR, .hp_bonus = 3, .defence = 2}
#define ITEM_CHAINMAIL (InventoryItem) { .name = "Кольчуга", .type = ITEM_ARMOR, .hp_bonus = 1, .defence = 3}
#define ITEM_DRAGON    (InventoryItem) { .name = "Чешуя Дракона", .type = ITEM_ARMOR, .hp_bonus = 7, .defence = 3}


#define ITEM_SMALL_HEAL_POTION (InventoryItem) { .name = "Малюсенькое зелье здоровья", .type = ITEM_HEAL_POTION, .hp_heal = 1}
#define ITEM_MED_HEAL_POTION   (InventoryItem) { .name = "Среднее зелье здоровья", .type = ITEM_HEAL_POTION, .hp_heal = 3}
#define ITEM_DOSHIRAK          (InventoryItem) { .name = "Заваренный Доширак", .type = ITEM_HEAL_POTION, .hp_heal = 4}
#define ITEM_BIG_HEAL_POTION   (InventoryItem) { .name = "Большое зелье здоровья", .type = ITEM_HEAL_POTION, .hp_heal = 6}
#define ITEM_FULL_HEAL_POTION  (InventoryItem) { .name = "Эликсир жизни", .type = ITEM_HEAL_POTION, .hp_heal = 99}


#define DEFINED_ITEMS_COUNT 20
#define DEFINED_ITEMS (InventoryItem[]) { \
    ITEM_NONE, \
    ITEM_SWORD, \
    ITEM_STICK, \
    ITEM_NUNCH, \
    ITEM_SPEAR, \
    ITEM_HAMMER, \
    ITEM_DAGGER, \
    ITEM_KATANA, \
    ITEM_KEYBOARD, \
    ITEM_CLOAK, \
    ITEM_LATY, \
    ITEM_PAPER, \
    ITEM_SUIT, \
    ITEM_CHAINMAIL, \
    ITEM_DRAGON, \
    ITEM_SMALL_HEAL_POTION, \
    ITEM_MED_HEAL_POTION, \
    ITEM_DOSHIRAK, \
    ITEM_BIG_HEAL_POTION, \
    ITEM_FULL_HEAL_POTION \
}

InventoryItem get_random_item(void);

void get_item_info(const InventoryItem *item, char *text_buff, size_t buff_size);