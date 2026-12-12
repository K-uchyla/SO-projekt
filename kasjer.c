#include "common.h"

int main(void) {
    printf("[KASJER PID=%d] Uruchomiony.\n", getpid());
    sleep(2);
    printf("[KASJER PID=%d] Koncze prace.\n", getpid());
    return 0;
}