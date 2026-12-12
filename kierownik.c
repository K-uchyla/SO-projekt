#include <sys/wait.h>
#include "common.h"

int main(void) {
    printf("[KIEROWNIK PID=%d] Start symulacji serwisu.\n", getpid());

    pid_t pid = fork();
    if (pid == -1) {
        die("fork error");
    }

    if (pid == 0) {
        execl("./kasjer", "kasjer", NULL);
        die("execl error");
    }

    // czekamy na zakonczenie potomka zeby nie zostawic zombie
    int status = 0;
    if (waitpid(pid, &status, 0) == -1) {
        die("waitpid error");
    }

    printf("[KIEROWNIK PID=%d] Kasjer zakonczyl prace. Koniec symulacji.\n", getpid());
    return 0;
}