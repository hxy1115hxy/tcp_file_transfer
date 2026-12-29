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
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd,3);
    printf("上传服务端等待客户端上传连接\n");
    new_socket = accept(server_fd,(struct sockaddr*)&address,(socklen_t*)&addrlen);

    long file_size;
    recv(new_socket,&file_size,sizeof(long),0);
    printf("待接收上传文件大小：%ld\n",file_size);

    FILE *fp = fopen("server_recv.txt","wb");
    long total = 0;
    ssize_t rlen;
    while(total < file_size)
    {
        rlen = recv(new_socket,buffer,BUF_SIZE,0);
        if(rlen <= 0) break;
        fwrite(buffer,1,rlen,fp);
        total += rlen;
    }
    printf("服务器收到总字节：%ld\n",total);
    if(total == file_size){
        printf("✅文件上传接收完整\n");
    }else{
        printf("❌上传接收出错\n");
    }

    fclose(fp);
    close(new_socket);
    close(server_fd);
    return 0;
}
