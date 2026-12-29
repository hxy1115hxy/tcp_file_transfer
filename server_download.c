#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8888
#define BUF_SIZE 1024

int main()
{
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUF_SIZE] = {0};

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
    {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("bind fail");
        exit(EXIT_FAILURE);
    }
    if (listen(server_fd, 3) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    printf("服务端等待客户端连接，端口：%d\n",PORT);

    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen))<0)
    {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    printf("客户端已连接\n");

    // =========此处已经修改为打开15M测试文件bigtest.bin=========
    FILE *fp = fopen("bigtest.bin","rb");
    if(fp == NULL){
        perror("open file");
        close(new_socket);
        close(server_fd);
        return -1;
    }
    fseek(fp,0,SEEK_END);
    long file_size = ftell(fp);
    fseek(fp,0,SEEK_SET);

    send(new_socket,&file_size,sizeof(long),0);
    printf("待发送文件大小：%ld 字节\n",file_size);

    size_t read_cnt;
    while( (read_cnt = fread(buffer,1,BUF_SIZE,fp)) > 0 )
    {
        send(new_socket,buffer,read_cnt,0);
    }
    printf("文件发送完成\n");

    fclose(fp);
    close(new_socket);
    close(server_fd);
    return 0;
}