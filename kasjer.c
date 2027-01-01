#include "common.h"
#include "logger.h"

int main(void) {
    key_t shm_key = ftok(FTOK_PATH, SHM_KEY_ID);
    key_t sem_key = ftok(FTOK_PATH, SEM_KEY_ID);
    key_t msg_key = ftok(FTOK_PATH, MSG_KEY_ID);
    if (shm_key == -1 || sem_key == -1 || msg_key == -1) {
        die("ftok kasjer error");
    }

    int shmid = shmget(shm_key, sizeof(SharedState), 0);
    int semid = semget(sem_key, SEM_COUNT, 0);
    int msgid = msgget(msg_key, 0);
    if (shmid == -1 || semid == -1 || msgid == -1) {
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

    ServiceMsg msg;
    if (msgrcv(msgid, &msg, sizeof(ServiceMsg) - sizeof(long), MSG_TYPE_CASHIER, 0) == -1) {
        die("msgrcv kasjer error");
    }
    char log_buf[128];
    snprintf(log_buf, sizeof(log_buf), "Odebrano zlecenie: %s (kwota=%d zl)", msg.info, msg.cost);
    log_event(semid, "KASJER", log_buf);

    printf("[KASJER PID=%d] Odebrano komunikat od PID=%d: '%s' (kwota=%d zl)\n",
           getpid(), msg.sender_pid, msg.info, msg.cost);

    if (shmdt(state) == -1) {
        perror("shmdt kasjer error");
    }

    printf("[KASJER PID=%d] Koncze prace.\n", getpid());
    return 0;
}