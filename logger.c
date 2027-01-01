#include "common.h"
#include "logger.h"
#include <time.h>

void log_event(int semid, const char *role, const char *msg) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char time_buf[16];
    strftime(time_buf, sizeof(time_buf), "%H:%M:%S", t);

    // semafor gwarantuje ze wpisy roznych procesow nie wymieszaja sie w pliku
    sem_lock(semid, SEM_LOG);

    printf("[%s] [%s PID=%d] %s\n", time_buf, role, getpid(), msg);
    fflush(stdout);

    FILE *fp = fopen(LOG_FILE, "a");
    if (fp != NULL) {
        fprintf(fp, "[%s] [%s PID=%d] %s\n", time_buf, role, getpid(), msg);
        fclose(fp);
    } else {
        perror("fopen log error");
    }

    sem_unlock(semid, SEM_LOG);
}