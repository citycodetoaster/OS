#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

/* 定義傳給 Thread 的參數結構 */
typedef struct {
    int start;
    int end;
} parameters;

int list[] = {7, 12, 19, 3, 18, 4, 2, 6, 15, 8};
int result[10];

/* 執行緒 1 和 2 負責的排序邏輯 */
void *sorter(void *params) {
    parameters *p = (parameters *)params;
    int begin = p->start;
    int end = p->end;

    for (int i = begin; i <= end; i++) {
        for (int j = begin; j < end - (i - begin); j++) {
            if (list[j] > list[j+1]) {
                int temp = list[j];
                list[j] = list[j+1];
                list[j+1] = temp;
            }
        }
    }
    pthread_exit(0);
}

/* 新增：執行緒 3 負責的合併邏輯 */
void *merger(void *params) {
    int i = 0; // 指向前半段的起始位置
    int j = 5; // 指向後半段的起始位置
    int k = 0; // 指向 result 陣列的起始位置

    while (i <= 4 && j <= 9) {
        if (list[i] < list[j]) {
            result[k++] = list[i++];
        } else {
            result[k++] = list[j++];
        }
    }

    while (i <= 4) {
        result[k++] = list[i++];
    }

    while (j <= 9) {
        result[k++] = list[j++];
    }

    pthread_exit(0);
}

int main() {
    // 宣告三個執行緒
    pthread_t tid1, tid2, tid3;

    parameters *data1 = malloc(sizeof(parameters));
    data1->start = 0;
    data1->end = 4;

    parameters *data2 = malloc(sizeof(parameters));
    data2->start = 5;
    data2->end = 9;

    // 1. 建立兩個執行緒進行排序
    pthread_create(&tid1, NULL, sorter, data1);
    pthread_create(&tid2, NULL, sorter, data2);

    // 2. 必須先等待排序完成，才能合併
    pthread_join(tid1, NULL);
    pthread_join(tid2, NULL);

    // 3. 建立第三個執行緒進行合併
    pthread_create(&tid3, NULL, merger, NULL);

    // 4. 等待合併完成
    pthread_join(tid3, NULL);

    // 印出最終結果
    printf("Sorted array: ");
    for (int x = 0; x < 10; x++) {
        printf("%d ", result[x]);
    }
    printf("\n");

    free(data1);
    free(data2);

    return 0;
}