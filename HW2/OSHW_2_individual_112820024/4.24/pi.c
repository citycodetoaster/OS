#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THREADS 4

long points_counts[NUM_THREADS] = {1000, 10000, 100000, 1000000};
long circle_points[NUM_THREADS];
typedef struct {
    int id;
    long points_to_gen;
} ThreadParam;

void* count_point(void* arg){
    ThreadParam* p = (ThreadParam*)arg;
    long hits=0;
    unsigned int seed = time(NULL) + p->id;

    for (long i = 0; i< p->points_to_gen; i++){
        double x = (double)rand_r(&seed) / RAND_MAX * 2.0 -1.0;
        double y = (double)rand_r(&seed) / RAND_MAX * 2.0 -1.0;
        if (x*x + y*y <=1){
            hits++;
        }
    }

    circle_points[p->id] = hits;
    pthread_exit(0);
}

int main(){
    pthread_t threads[NUM_THREADS];
    ThreadParam args[NUM_THREADS];

    for(int i = 0; i < NUM_THREADS; i++){
        args[i].id = i;
        args[i].points_to_gen = points_counts[i];
        pthread_create(&threads[i], NULL, count_point, &args[i]);
    }
    
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        
        // 題目要求：由父執行緒進行 Pi 的計算與輸出
        double pi_estimate = 4.0 * (double)circle_points[i] / points_counts[i];
        
        printf("[實驗 %d]\n", i + 1);
        printf("樣本總數: %10ld\n", points_counts[i]);
        printf("圓內點數: %10ld\n", circle_points[i]);
        printf("父程序計算出的 Pi = %f\n", pi_estimate);
        printf("--------------------------\n");
    }

    return 0;
}