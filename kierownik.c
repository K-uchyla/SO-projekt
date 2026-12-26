#include <sys/wait.h>
#include <string.h>
#include "common.h"

int main(void) {
    printf("[KIEROWNIK PID=%d] Start symulacji serwisu.\n", getpid());

    key_t shm_key = ftok(FTOK_PATH, SHM_KEY_ID);
    if (shm_key == -1) {
        die("ftok shm error");
    }

    int shmid = shmget(shm_key, sizeof(SharedState), IPC_CREAT | IPC_PERMS);
    if (shmid == -1) {
        die("shmget error");
    }

    SharedState *state = (SharedState *)shmat(shmid, NULL, 0);
    if (state == (void *)-1) {
        die("shmat error");
    }

    memset(state, 0, sizeof(SharedState));
    state->service_open = 1;
    state->active_staff = 1;
    state->remaining_work_minutes = 480;

    pid_t pid = fork();
    if (pid == -1) {
        die("fork error");
    }

    if (pid == 0) {
        execl("./kasjer", "kasjer", NULL);
        die("execl error");
    }

    state->cashier_pid = pid;

    int status = 0;
    if (waitpid(pid, &status, 0) == -1) {
        die("waitpid error");
    }

    // sprzatanie pamieci dzielonej po zakonczeniu symulacji
    if (shmdt(state) == -1) {
        perror("shmdt error");
    }
    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl IPC_RMID error");
    }

    printf("[KIEROWNIK PID=%d] Kasjer zakonczyl prace. Zasoby wyczyszczone.\n", getpid());
    return 0;
}