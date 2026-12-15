#pragma once  // Защита от повторного включения заголовка

// Перечисление типов оружия (меч, лук, посох)
typedef enum {
    WEAPON_SWORD,
    WEAPON_BOW,
    WEAPON_WAND
} WeaponType;

// Перечисление всех возможных категорий предметов
typedef enum {
    ITEM_WEAPON,   // оружие
    ITEM_ARMOR,    // броня
    ITEM_POTION,   // зелье
    ITEM_GOLD      // золото
} ItemType;

// Структура оружия: хранит тип и характеристики
typedef struct Weapon {
    WeaponType type;   // тип оружия (меч, лук, посох)
    int damage;        // урон
    int range;         // дальность (для лука)
    int mana_bonus;    // бонус к мане (для посоха)
} Weapon;

// Структура брони
typedef struct Armor {
    int defense;       // показатель защиты
    int durability;    // прочность
} Armor;

// Главная структура предмета.
// Содержит общие поля (имя, тип) и union для специфичных данных.
// Union позволяет хранить в одной области памяти только один из вариантов,
// экономя память, так как предмет не может быть одновременно мечом и бронёй.
typedef struct Item {
    char name[32];     // название предмета
    ItemType type;     // категория предмета (определяет, какое поле union активно)

    union {
        Weapon weapon;         // если type == ITEM_WEAPON
        Armor armor;           // если type == ITEM_ARMOR
        int potion_heal;       // если type == ITEM_POTION (сколько восстанавливает здоровья)
        int gold_amount;       // если type == ITEM_GOLD (количество золота)
    } data;  // поле data хранит конкретные характеристики предмета
} Item;

// Максимальный размер инвентаря
#define MAX_INVENTORY_SIZE 20

// Структура инвентаря: массив предметов и их текущее количество
typedef struct Inventory {
    Item items[MAX_INVENTORY_SIZE];  // массив предметов
    int count;                       // сколько предметов сейчас в инвентаре
} Inventory;

// ---- Прототипы функций ----

// Инициализирует инвентарь (обнуляет счётчик)
void inventory_init(Inventory *inv);

// Добавляет предмет в инвентарь.
// Возвращает 1 при успехе, 0 если инвентарь полон.
int inventory_add(Inventory *inv, Item item);

// Выводит на экран информацию об одном предмете
void item_print(const Item *item);

// Выводит на экран содержимое всего инвентаря
void inventory_print(const Inventory *inv);
