#include <stdio.h>
#include <time.h>
#include "../include/logger.h"

void log_action(const char *utilisateur, const char *action) {
    FILE *f = fopen("system.log", "a");
    if (f == NULL) return;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char dateStr[20];
    strftime(dateStr, sizeof(dateStr), "%Y-%m-%d %H:%M:%S", t);

    fprintf(f, "[%s] %s : %s\n", dateStr, utilisateur, action);
    fclose(f);
}