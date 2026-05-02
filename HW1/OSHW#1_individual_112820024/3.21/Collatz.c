#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
int main(int argc, char *argv[]) {

    if (argc != 2) {
        fprintf(stderr, "使用方法: %s <正整數>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);

    if (n <= 0) {
        fprintf(stderr, "請輸入一個大於 0 的正整數。\n");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        fprintf(stderr, "Fork 失敗\n");
        return 1;
    } 
    else if (pid == 0) {
        printf("子進程開始計算數列: ");
        printf("%d", n);
        
        while (n != 1) {
            if (n % 2 == 0) {
                n = n / 2;
            } else {
                n = 3 * n + 1;
            }
            printf(", %d", n);
        }
        printf("\n子進程執行完畢。\n");
    }
    else {
        printf("父進程正在等待子進程...\n");
        wait(NULL); 
        printf("父進程偵測到子進程已結束，程式結束。\n");
    }

    return 0;
}
