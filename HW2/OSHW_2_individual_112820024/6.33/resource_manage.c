#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_RESOURCES 6
#define NUM_THREADS 6

int available_resources = MAX_RESOURCES;
pthread_mutex_t resource_lock;
pthread_cond_t  resource_cond;

int decrease_count(int count, int id) {
    pthread_mutex_lock(&resource_lock);
    printf("[p%d] 請求 %d 個資源 (剩%d)\n", id, count, available_resources);

    while (available_resources < count) {
        printf("  >> p%d: 資源不足，進入 Block 狀態等待...\n", id);
        pthread_cond_wait(&resource_cond, &resource_lock);
        printf("  >> p%d: 被喚醒\n", id);
        printf("[p%d] 請求 %d 個資源 (剩%d)\n", id, count, available_resources);
    }
    available_resources -= count;
    printf("  >> p%d: 成功獲得資源！(剩餘: %d)\n", id, available_resources);
    pthread_mutex_unlock(&resource_lock);
    return 0;
}

int increase_count(int count, int id) {
    pthread_mutex_lock(&resource_lock);
    available_resources += count;
    printf("[p%d] 釋放 %d 個資源 (目前總數: %d)\n", id, count, available_resources);
    pthread_cond_broadcast(&resource_cond);
    pthread_mutex_unlock(&resource_lock);
    return 0;
}

void* worker(void* arg) {
    int id = *(int*)arg;
    int request = (rand() % 3) + 1;

    decrease_count(request, id);
    sleep(rand() % 3 + 1);
    increase_count(request, id);

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    srand(time(NULL));
    pthread_mutex_init(&resource_lock, NULL);
    pthread_cond_init(&resource_cond, NULL);

    printf("=== 資源管理員測試啟動 (總資源: %d) ===\n", MAX_RESOURCES);

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1;
        pthread_create(&threads[i], NULL, worker, &thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("=== 測試結束，剩餘資源: %d ===\n", available_resources);

    pthread_mutex_destroy(&resource_lock);
    pthread_cond_destroy(&resource_cond);
    return 0;
}
