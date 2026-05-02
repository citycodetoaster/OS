#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h> // 提供 sleep()
#include <time.h> 

#define MIN_PID 300
#define MAX_PID 5000
#define PID_COUNT (MAX_PID - MIN_PID + 1)
#define NUM_THREADS 100

int *pid_map;
pthread_mutex_t pid_lock;

int allocate_map(void) {
    pid_map = (int *)malloc(PID_COUNT * sizeof(int));
    if (pid_map == NULL) return -1;

    for (int i = 0; i < PID_COUNT; i++) {
        pid_map[i] = 0;
    }
    pthread_mutex_init(&pid_lock, NULL);
    return 1;
}

int allocate_pid(void) {
    pthread_mutex_lock(&pid_lock);
    for (int i = 0; i < PID_COUNT; i++) {
        if (pid_map[i] == 0) {
            pid_map[i] = 1;
            pthread_mutex_unlock(&pid_lock);
            return i + MIN_PID;
        }
    }
    pthread_mutex_unlock(&pid_lock);
    return -1;
}

void release_pid(int pid) {
    if (pid < MIN_PID || pid > MAX_PID) return;

    pthread_mutex_lock(&pid_lock);
    pid_map[pid - MIN_PID] = 0;
    pthread_mutex_unlock(&pid_lock);
}

void* thread_work(void* arg) {
    int thread_id = *(int*)arg;
    int pid = allocate_pid();
    if (pid != -1) {
        printf("[執行緒 %d] 分配到 PID: %d\n", thread_id, pid);

        int sleep_time = rand() % 5 + 1; // 1~5 秒
        sleep(sleep_time);

        release_pid(pid);
        printf("[執行緒 %d] 已釋放 PID: %d (執行完畢)\n", thread_id, pid);
    }
    else {
        printf("[執行緒 %d] 錯誤：無法分配 PID\n", thread_id);
    }

    pthread_exit(0);
}

int main() {
    srand(time(NULL));
    if (allocate_map() != 1) return -1;

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    printf("啟動 %d 個測試執行緒...\n", NUM_THREADS);

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_work, &thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("所有執行緒已結束，清理資源。\n");
    pthread_mutex_destroy(&pid_lock);
    free(pid_map);
    return 0;
}
