#include <stdio.h>
#include <stdlib.h>

#define MIN_PID 300
#define MAX_PID 5000
#define PID_COUNT (MAX_PID - MIN_PID + 1)
int *pid_map;

int allocate_map(void) {
    pid_map = (int *)malloc(PID_COUNT * sizeof(int));
    if (pid_map == NULL) {
        return -1;
    }

    for (int i = 0; i < PID_COUNT; i++) {
        pid_map[i] = 0;
    }

    return 1;
}
int allocate_pid(void) {
    if (pid_map == NULL) return -1;

    for (int i = 0; i < PID_COUNT; i++) {
        if (pid_map[i] == 0) {
            pid_map[i] = 1;
            return i + MIN_PID;
        }
    }
    return -1;
}

void release_pid(int pid) {
    if (pid_map == NULL || pid < MIN_PID || pid > MAX_PID) {
        return;
    }
    pid_map[pid - MIN_PID] = 0;
}

int main() {
    if (allocate_map() == 1) {
        printf("PID 管理員初始化成功。\n");
    }
    else {
        printf("PID 管理員初始化失敗\n");
        return 0;
    }
    int p1 = allocate_pid();
    int p2 = allocate_pid();
    printf("分配到的 PID: %d, %d\n", p1, p2);

    release_pid(p1);
    printf("已釋放 PID: %d\n", p1);

    int p3 = allocate_pid();
    printf("重新分配得到的 PID: %d\n", p3);
    free(pid_map);
    return 0;

}
