#include <stdio.h>
#include <string.h>

#define QUANTUM 10

typedef struct {
    char name[10];
    int priority;
    int burst;
} Task;

void copy_tasks(Task dest[], Task src[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

void FCFS(Task tasks[], int n) {
    printf("\n--- FCFS Scheduling ---\n");
    for (int i = 0; i < n; i++) {
        printf("Running Task %s for %d units.\n", tasks[i].name, tasks[i].burst);
    }
}

void Priority(Task tasks[], int n) {
    printf("\n--- Priority Scheduling ---\n");
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (tasks[j].priority < tasks[j+1].priority) {
                Task temp = tasks[j];
                tasks[j] = tasks[j+1];
                tasks[j+1] = temp;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        printf("Running Task %s (Priority: %d) for %d units.\n", tasks[i].name, tasks[i].priority, tasks[i].burst);
    }
}

void RR(Task tasks[], int n) {
    printf("\n--- Round-Robin Scheduling (Quantum = %d) ---\n", QUANTUM);
    int done = 0;
    while (!done) {
        done = 1;
        for (int i = 0; i < n; i++) {
            if (tasks[i].burst > 0) {
                done = 0;
                int run_time = (tasks[i].burst > QUANTUM) ? QUANTUM : tasks[i].burst;
                printf("Running Task %s for %d units.\n", tasks[i].name, run_time);
                tasks[i].burst -= run_time;
            }
        }
    }
}

void Priority_RR(Task tasks[], int n) {
    printf("\n--- Priority with Round-Robin Scheduling ---\n");
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (tasks[j].priority < tasks[j+1].priority) {
                Task temp = tasks[j];
                tasks[j] = tasks[j+1];
                tasks[j+1] = temp;
            }
        }
    }

    int i = 0;
    while (i < n) {
        int j = i;
        while (j + 1 < n && tasks[j].priority == tasks[j+1].priority) {
            j++;
        }

        int done = 0;
        while (!done) {
            done = 1;
            for (int k = i; k <= j; k++) {
                if (tasks[k].burst > 0) {
                    done = 0;
                    int run_time = (tasks[k].burst > QUANTUM) ? QUANTUM : tasks[k].burst;
                    printf("Running Task %s (Priority: %d) for %d units.\n", tasks[k].name, tasks[k].priority, run_time);
                    tasks[k].burst -= run_time;
                }
            }
        }
        i = j + 1;
    }
}

int main() {
    Task original_tasks[] = {
        {"T1", 3, 20}, {"T2", 5, 25}, {"T3", 5, 25}, {"T4", 4, 15}, {"T5", 1, 10}
    };
    int num_tasks = 5;
    Task temp_tasks[5];

    copy_tasks(temp_tasks, original_tasks, num_tasks);
    FCFS(temp_tasks, num_tasks);

    copy_tasks(temp_tasks, original_tasks, num_tasks);
    Priority(temp_tasks, num_tasks);

    copy_tasks(temp_tasks, original_tasks, num_tasks);
    RR(temp_tasks, num_tasks);

    // 最容易漏掉的關鍵重置步驟
    copy_tasks(temp_tasks, original_tasks, num_tasks);
    Priority_RR(temp_tasks, num_tasks);

    return 0;
}