#include "enemies/enemies.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/time.h>
#include <termios.h>
#include <unistd.h>

#include "common/common.h"
#include "player/player.h"

#define BATTLE_TICK_MS 100
#define ENEMY_HIT_TICKS 25
#define MAX_CODE_LEN 8

// "vremennyi" vvod: chitaem odnu bukvu, no ne zhdem Enter
typedef struct BattleInput {
    int active;
    struct termios old_t;
} BattleInput;

typedef struct BattleView {
    const char *enemy_name;
    const char *weapon_name;
    int enemy_hp;
    int enemy_max_hp;
    int player_hp;
    int player_max_hp;
    int shield;
    int shield_max;
    int dealt;
    int code_len;
    char code[MAX_CODE_LEN];
    int code_pos;
    int ticks_to_hit;
    int flash;
    int last_hit;
    int player_damage;
} BattleView;

static void battle_input_start(BattleInput *in) {
    in->active = 0;

    if (tcgetattr(STDIN_FILENO, &in->old_t) != 0) return;

    struct termios t = in->old_t;
    t.c_lflag &= ~(ICANON | ECHO);
    t.c_cc[VMIN] = 0;
    t.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &t) == 0) {
        in->active = 1;
    }
}

static int battle_input_read(BattleInput *in, char *ch, int timeout_ms) {
    if (!in->active) return 0;

    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);

    struct timeval tv;
    tv.tv_sec = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;

    int ready = select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv);
    if (ready <= 0) return 0;

    ssize_t n = read(STDIN_FILENO, ch, 1);
    return n == 1;
}

static void battle_input_stop(BattleInput *in) {
    if (!in->active) return;

    tcsetattr(STDIN_FILENO, TCSANOW, &in->old_t);
    in->active = 0;
}

// Pod novuyu main: berem gotovyh vragov kapitana i masshtabiruem pod etazh
Enemy generate_random_enemy(int floor) {
    if (floor < 1) floor = 1;
    if (floor > 5) floor = 5;

    int i = rand() % DEFINED_ENEMIES_COUNT;
    Enemy enemy = DEFINED_ENEMIES[i];

    enemy.stats.damage *= floor;
    enemy.stats.hp *= floor;
    enemy.stats.max_hp *= floor;
    enemy.stats.defence *= floor;
    enemy.stats.crit_chance *= floor;

    // chtoby crit ne stal 250% na 5 etazhe
    if (enemy.stats.crit_chance > 1.0f) enemy.stats.crit_chance = 1.0f;

    enemy.position.x = 0;
    enemy.position.y = 0;
    enemy.is_alive = 1;

    return enemy;
}

// Dlina kapchi zavisit TOLKO ot oruzhiya (ne ot proluchki)
static int captcha_len_for(int weapon_damage) {
    if (weapon_damage >= 3) return 5;   // mech / nunchaki
    if (weapon_damage >= 2) return 4;   // kopeyo
    return 3;                           // kulak / palochka
}

static void make_code(char *buf, int len) {
    const char *bukvy = "asdfghjkl";
    int n = (int)strlen(bukvy);

    for (int i = 0; i < len; i++) {
        buf[i] = bukvy[rand() % n];
    }
    buf[len] = '\0';
}

static int roll_chance(float chance) {
    int procent = (int)(chance * 100.0f);
    if (procent <= 0) return 0;
    if (procent >= 100) return 1;
    return (rand() % 100) < procent;
}

static int calc_damage(int base, int defence) {
    int dmg = base - defence;
    if (dmg < 1) dmg = 1;
    return dmg;
}

static void print_bar(const char *label, int cur, int max, int width, const char *color) {
    if (cur < 0) cur = 0;
    if (max < 0) max = 0;

    int filled = (max > 0) ? (cur * width) / max : 0;
    if (filled < 0) filled = 0;
    if (filled > width) filled = width;

    printf("%-7s [", label);
    printf("%s", color);
    for (int i = 0; i < filled; i++) printf("#");
    printf("%s", COLOR_RESET);
    for (int i = filled; i < width; i++) printf(".");
    printf("] %d/%d\n", cur, max);
}

static void draw_battle(const BattleView *v) {
    clear_output();

    if (v->flash > 0) printf("%s", COLOR_RED_BG);
    printf("============================================================\n");
    printf(" BATTLE: %s\n", v->enemy_name);
    printf("============================================================");
    if (v->flash > 0) printf("%s", COLOR_RESET);
    printf("\n\n");

    const char *enemy_color = (v->flash > 0) ? COLOR_RED : COLOR_YELLOW;

    print_bar("ENEMY", v->enemy_hp, v->enemy_max_hp, 24, enemy_color);
    print_bar("DEALT", v->dealt, v->enemy_max_hp, 24, COLOR_GREEN);
    print_bar("YOU", v->player_hp, v->player_max_hp, 24, COLOR_GREEN);
    print_bar("SHIELD", v->shield, v->shield_max, 24, COLOR_BLUE);

    printf("\n WEAPON: %s | uron za polnyi kod: %d | kod: %d bukv\n",
           v->weapon_name, v->player_damage, v->code_len);

    printf("\n CODE  : ");
    for (int i = 0; i < v->code_len; i++) {
        if (i < v->code_pos) {
            printf("%s%c%s", COLOR_GREEN, v->code[i], COLOR_RESET);
        } else {
            printf("%c", v->code[i]);
        }
    }

    printf("\n ENTER : ");
    for (int i = 0; i < v->code_len; i++) {
        if (i < v->code_pos) printf("%c", v->code[i]);
        else printf("_");
    }
    printf("\n\n");

    int timer_filled = ENEMY_HIT_TICKS - v->ticks_to_hit;
    if (timer_filled < 0) timer_filled = 0;
    if (timer_filled > ENEMY_HIT_TICKS) timer_filled = ENEMY_HIT_TICKS;

    printf(" HIT IN: [");
    for (int i = 0; i < timer_filled; i++) printf("#");
    for (int i = timer_filled; i < ENEMY_HIT_TICKS; i++) printf(".");
    printf("] %.1f sec\n", (float)v->ticks_to_hit * BATTLE_TICK_MS / 1000.0f);

    if (v->last_hit > 0) {
        printf("\n%s VASH UDAR! Vrag poluchil %d urona.%s\n",
               COLOR_GREEN, v->last_hit, COLOR_RESET);
    }

    if (v->flash > 0) {
        printf("\n%s POSLEDNIY UDAR! (krasnyi mig)%s\n", COLOR_RED_BG, COLOR_RESET);
    }

    printf("\n Polnyi kod = odin udar. Ne verno = kod nachinaem snova.\n");
    printf(" SHIELD - eto bonus HP ot bronii (uzhe uchten v YOU).\n");
    fflush(stdout);
}

int start_battle(Player *player, Enemy *enemy) {
    BattleInput input;
    BattleView view;

    PlayerStats st = get_real_stats(player);

    int armor_hp = player->current_armor.hp_bonus;
    int hp = st.hp;                 // real HP = baza + bonus broni
    int max_hp = st.max_hp;

    int player_damage = st.damage;  // oruzhie + proluchka
    if (player_damage < 1) player_damage = 1;

    float player_crit = st.crit_chance;
    int player_defence = st.defence;

    // Malenkaya poshchada: goblin s 5 uronom ne dolzhen ubivat s odnogo udara
    int raw_enemy_damage = (enemy->stats.damage + 2) / 3;

    int code_len = captcha_len_for(player->current_weapon.damage);
    char code[MAX_CODE_LEN];
    int code_pos = 0;

    int dealt = 0;
    int ticks_to_hit = ENEMY_HIT_TICKS;
    int flash = 0;
    int last_hit = 0;
    int result = 0;

    make_code(code, code_len);
    battle_input_start(&input);

    while (hp > 0 && enemy->stats.hp > 0) {
        if (flash > 0) flash--;

        view.enemy_name = enemy->name;
        view.weapon_name = player->current_weapon.name;
        view.enemy_hp = enemy->stats.hp;
        view.enemy_max_hp = enemy->stats.max_hp;
        view.player_hp = hp;
        view.player_max_hp = max_hp;
        view.shield = armor_hp;
        view.shield_max = armor_hp;
        view.dealt = dealt;
        view.code_len = code_len;
        view.code_pos = code_pos;
        view.ticks_to_hit = ticks_to_hit;
        view.flash = flash;
        view.last_hit = last_hit;
        view.player_damage = player_damage;
        memcpy(view.code, code, (size_t)code_len + 1);

        draw_battle(&view);
        last_hit = 0;

        char ch = 0;
        if (battle_input_read(&input, &ch, BATTLE_TICK_MS)) {
            if (ch == '\n' || ch == '\r') {
                ch = 0;
            }

            if (ch != 0) {
                if (ch == code[code_pos]) {
                    code_pos++;   // poka tolko podsvetka, urona eshche net

                    if (code_pos >= code_len) {
                        // vot teper odin udar za ves kod
                        int dmg = player_damage;

                        if (roll_chance(player_crit)) {
                            dmg *= 2;
                        }

                        dealt += dmg;
                        enemy->stats.hp -= dmg;
                        if (enemy->stats.hp < 0) enemy->stats.hp = 0;

                        last_hit = dmg;
                        flash = 3;

                        make_code(code, code_len);
                        code_pos = 0;
                    }
                } else {
                    code_pos = 0;   // ne udar, prosto nachinaem kod snova
                    flash = 2;
                }
            }
        }

        ticks_to_hit--;
        if (ticks_to_hit <= 0 && enemy->stats.hp > 0) {
            int dmg = calc_damage(raw_enemy_damage, player_defence);

            if (roll_chance(enemy->stats.crit_chance)) {
                dmg *= 2;
            }

            hp -= dmg;
            if (hp < 0) hp = 0;

            ticks_to_hit = ENEMY_HIT_TICKS;
            flash = 3;
        }
    }

    battle_input_stop(&input);

    // vozvrashchaem bazovoe HP: get_real_stats uzhe dobavlyal bonus broni
    player->stats.hp = hp - armor_hp;
    if (player->stats.hp < 0) player->stats.hp = 0;

    if (hp > 0 && enemy->stats.hp <= 0) {
        enemy->is_alive = 0;
        result = 1;
    } else {
        result = 0;
    }

    view.enemy_name = enemy->name;
    view.weapon_name = player->current_weapon.name;
    view.enemy_hp = enemy->stats.hp;
    view.enemy_max_hp = enemy->stats.max_hp;
    view.player_hp = hp;
    view.player_max_hp = max_hp;
    view.shield = armor_hp;
    view.shield_max = armor_hp;
    view.dealt = dealt;
    view.code_len = code_len;
    view.code_pos = code_pos;
    view.ticks_to_hit = ticks_to_hit;
    view.flash = 0;
    view.last_hit = last_hit;
    view.player_damage = player_damage;
    memcpy(view.code, code, (size_t)code_len + 1);

    draw_battle(&view);

    if (result) {
        printf("\n%s POVEDA! %s povrezden.%s\n", COLOR_YELLOW, enemy->name, COLOR_RESET);
    } else {
        printf("\n%s PORAZHENIE...%s\n", COLOR_RED, COLOR_RESET);
    }

    printf(" Nazhmite lyubuyu klavishu...");
    fflush(stdout);
    get_one_user_char(NULL);

    return result;
}
