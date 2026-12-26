#include "common.h"

int main(void) {
    key_t shm_key = ftok(FTOK_PATH, SHM_KEY_ID);
    if (shm_key == -1) {
        die("ftok shm error");
    }

    int shmid = shmget(shm_key, sizeof(SharedState), 0);
    if (shmid == -1) {
        die("shmget kasjer error");
    }

    SharedState *state = (SharedState *)shmat(shmid, NULL, 0);
    if (state == (void *)-1) {
        die("shmat kasjer error");
    }

    printf("[KASJER PID=%d] Uruchomiony. Serwis otwarty=%d, limit minut=%d.\n",
           getpid(), state->service_open, state->remaining_work_minutes);
    sleep(2);

    if (shmdt(state) == -1) {
        perror("shmdt kasjer error");
    }

    printf("[KASJER PID=%d] Koncze prace.\n", getpid());
    return 0;
}