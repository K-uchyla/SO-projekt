#ifndef COMMON_H
#define COMMON_H

#define _XOPEN_SOURCE 700

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/msg.h>

#define FTOK_PATH "."
#define SHM_KEY_ID 'S'
#define SEM_KEY_ID 'E'
#define MSG_KEY_ID 'M'
#define IPC_PERMS 0600 // minimalne uprawnienia tylko dla wlasciciela

#define MAX_TECHS 4
#define MAX_STAFF 2

#define LOG_FILE "serwis.log"

#define SEM_SHM 0
#define SEM_LOG 1
#define SEM_COUNT 2

#define MSG_TYPE_CASHIER 1
#define MSG_TYPE_STAFF 2
#define MSG_TYPE_TECH 3

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

typedef struct {
    int service_open;
    int active_staff;
    int queue_clients;
    int u_in_queue; // potrzebne do blokowania przyjec marki Y gdy w kolejce jest U
    int remaining_work_minutes;
    pid_t tech_pids[MAX_TECHS];
    pid_t staff_pids[MAX_STAFF];
    pid_t cashier_pid;
} SharedState;

typedef struct {
    long mtype;
    pid_t sender_pid;
    int client_id;
    int cost;
    char brand;
    char info[64];
} ServiceMsg;

static inline void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

static inline void sem_lock(int semid, int semnum) {
    struct sembuf op = { (unsigned short)semnum, -1, 0 };
    while (semop(semid, &op, 1) == -1) {
        if (errno == EINTR) {
            continue; // ponawiamy jesli przerwane przez sygnal
        }
        die("semop lock error");
    }
}

static inline void sem_unlock(int semid, int semnum) {
    struct sembuf op = { (unsigned short)semnum, 1, 0 };
    if (semop(semid, &op, 1) == -1) {
        die("semop unlock error");
    }
}

#endif