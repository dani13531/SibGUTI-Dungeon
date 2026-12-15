#pragma once

// Чтобы начать новый журнал (инициализация), ЗАПУСКАТЬ ОДИН РАЗ ПРИ СТАРТЕ ИГРЫ
void log_init(void);

// Записать одну строку в журнал игры (log.txt), запускать можно из любого места
void log_message(const char *message);

// Закрыть журнал перед выходом из игры
void log_close(void);