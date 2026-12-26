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

static inline void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

#endif