#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>    
#include <unistd.h>   
#include <errno.h>    
#include <string.h>   

#define BUFFER_SIZE 4096 

int main() {
    char src_name[256], dest_name[256];
    char buffer[BUFFER_SIZE];
    int src_fd, dest_fd;
    ssize_t n_read, n_written;

    printf("請輸入來源檔案名稱 (例如 text.txt): ");
    scanf("%255s", src_name);
    printf("請輸入目標檔案名稱: ");
    scanf("%255s", dest_name);

    src_fd = open(src_name, O_RDONLY);
    if (src_fd == -1) {
        fprintf(stderr, "無法開啟來源檔 '%s': %s\n", src_name, strerror(errno));
        exit(EXIT_FAILURE);
    }

    dest_fd = open(dest_name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd == -1) {
        fprintf(stderr, "無法建立目標檔 '%s': %s\n", dest_name, strerror(errno));
        close(src_fd);
        exit(EXIT_FAILURE);
    }

    while ((n_read = read(src_fd, buffer, BUFFER_SIZE)) > 0) {
        n_written = write(dest_fd, buffer, n_read);
        if (n_written != n_read) {
            fprintf(stderr, "寫入過程中發生錯誤！\n");
            close(src_fd);
            close(dest_fd);
            exit(EXIT_FAILURE);
        }
    }

    if (n_read == -1) {
        fprintf(stderr, "讀取過程中發生錯誤: %s\n", strerror(errno));
    } else {
        printf("檔案複製成功！\n");
    }

    close(src_fd);
    close(dest_fd);

    return 0;
}
