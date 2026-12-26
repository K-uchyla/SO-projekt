#include "common.h"

int main(void) {
    key_t shm_key = ftok(FTOK_PATH, SHM_KEY_ID);
    key_t sem_key = ftok(FTOK_PATH, SEM_KEY_ID);
    if (shm_key == -1 || sem_key == -1) {
        die("ftok kasjer error");
    }

    int shmid = shmget(shm_key, sizeof(SharedState), 0);
    int semid = semget(sem_key, SEM_COUNT, 0);
    if (shmid == -1 || semid == -1) {
        die("ipc get kasjer error");
    }

    SharedState *state = (SharedState *)shmat(shmid, NULL, 0);
    if (state == (void *)-1) {
        die("shmat kasjer error");
    }

    sem_lock(semid, SEM_SHM);
    int is_open = state->service_open;
    int minutes = state->remaining_work_minutes;
    sem_unlock(semid, SEM_SHM);

    printf("[KASJER PID=%d] Uruchomiony. Serwis otwarty=%d, limit minut=%d.\n",
           getpid(), is_open, minutes);
    sleep(2);

    if (shmdt(state) == -1) {
        perror("shmdt kasjer error");
    }

    printf("[KASJER PID=%d] Koncze prace.\n", getpid());
    return 0;
}