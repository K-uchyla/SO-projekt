#include "common.h"
#include "logger.h"
#include <sys/wait.h>
#include <string.h>
#include <signal.h>

static int g_shmid = -1;
static int g_semid = -1;
static int g_msgid = -1;
static SharedState *g_state = NULL;

static void cleanup_ipc(void) {
    if (g_state != NULL && g_state != (void *)-1) {
        shmdt(g_state);
        g_state = NULL;
    }
    if (g_shmid != -1) {
        shmctl(g_shmid, IPC_RMID, NULL);
        g_shmid = -1;
    }
    if (g_semid != -1) {
        semctl(g_semid, 0, IPC_RMID);
        g_semid = -1;
    }
    if (g_msgid != -1) {
        msgctl(g_msgid, IPC_RMID, NULL);
        g_msgid = -1;
    }
}

static void handle_sigint(int sig) {
    (void)sig;
    cleanup_ipc();
    _exit(EXIT_FAILURE);
}

int main(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handle_sigint;
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        die("sigaction SIGINT error");
    }

    printf("[KIEROWNIK PID=%d] Start symulacji serwisu.\n", getpid());

    key_t shm_key = ftok(FTOK_PATH, SHM_KEY_ID);
    key_t sem_key = ftok(FTOK_PATH, SEM_KEY_ID);
    key_t msg_key = ftok(FTOK_PATH, MSG_KEY_ID);
    if (shm_key == -1 || sem_key == -1 || msg_key == -1) {
        die("ftok error");
    }

    g_shmid = shmget(shm_key, sizeof(SharedState), IPC_CREAT | IPC_PERMS);
    if (g_shmid == -1) {
        die("shmget error");
    }

    g_semid = semget(sem_key, SEM_COUNT, IPC_CREAT | IPC_PERMS);
    if (g_semid == -1) {
        cleanup_ipc();
        die("semget error");
    }

    g_msgid = msgget(msg_key, IPC_CREAT | IPC_PERMS);
    if (g_msgid == -1) {
        cleanup_ipc();
        die("msgget error");
    }

    union semun arg;
    arg.val = 1;
    if (semctl(g_semid, SEM_SHM, SETVAL, arg) == -1) {
        cleanup_ipc();
        die("semctl SETVAL error");
    }

    if (semctl(g_semid, SEM_LOG, SETVAL, arg) == -1) {
        cleanup_ipc();
        die("semctl SEM_LOG error");
    }

    g_state = (SharedState *)shmat(g_shmid, NULL, 0);
    log_event(g_semid, "KIEROWNIK", "Zasoby IPC utworzone, uruchamiam kasjera.");
    if (g_state == (void *)-1) {
        cleanup_ipc();
        die("shmat error");
    }

    sem_lock(g_semid, SEM_SHM);
    memset(g_state, 0, sizeof(SharedState));
    g_state->service_open = 1;
    g_state->active_staff = 1;
    g_state->remaining_work_minutes = 480;
    sem_unlock(g_semid, SEM_SHM);

    pid_t pid = fork();
    if (pid == -1) {
        cleanup_ipc();
        die("fork error");
    }

    if (pid == 0) {
        execl("./kasjer", "kasjer", NULL);
        die("execl error");
    }

    sem_lock(g_semid, SEM_SHM);
    g_state->cashier_pid = pid;
    sem_unlock(g_semid, SEM_SHM);

    ServiceMsg msg;
    memset(&msg, 0, sizeof(msg));
    msg.mtype = MSG_TYPE_CASHIER;
    msg.sender_pid = getpid();
    msg.client_id = 1;
    msg.cost = 150;
    msg.brand = 'A';
    snprintf(msg.info, sizeof(msg.info), "Testowe zlecenie otwarcia kasy");

    if (msgsnd(g_msgid, &msg, sizeof(ServiceMsg) - sizeof(long), 0) == -1) {
        cleanup_ipc();
        die("msgsnd error");
    }

    int status = 0;
    if (waitpid(pid, &status, 0) == -1) {
        cleanup_ipc();
        die("waitpid error");
    }

    cleanup_ipc();
    printf("[KIEROWNIK PID=%d] Kasjer zakonczyl prace. Zasoby IPC wyczyszczone.\n", getpid());
    return 0;
}