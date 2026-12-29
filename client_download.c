#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888
#define BUF_SIZE 1024

int main()
{
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUF_SIZE]={0};

    if((sock = socket(AF_INET,SOCK_STREAM,0)) < 0)
    {
        perror("socket create");
        exit(EXIT_FAILURE);
    }
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if(inet_pton(AF_INET,"127.0.0.1",&serv_addr.sin_addr) <= 0)
    {
        perror("invalid address");
        exit(EXIT_FAILURE);
    }
    if(connect(sock,(struct sockaddr *)&serv_addr,sizeof(serv_addr)) <0 )
    {
        perror("connect fail");
        exit(EXIT_FAILURE);
    }

    long file_size;
    recv(sock,&file_size,sizeof(long),0);
    printf("预期接收文件大小：%ld 字节\n",file_size);

    FILE *fp = fopen("recv.txt","wb");
    if(fp == NULL){
        perror("create recv file");
        close(sock);
        return -1;
    }

    long total_recv = 0;
    ssize_t recv_len;
    while( total_recv < file_size )
    {
        recv_len = recv(sock,buffer,BUF_SIZE,0);
        if(recv_len <=0 ) break;
        fwrite(buffer,1,recv_len,fp);
        total_recv += recv_len;
    }
    printf("实际接收字节：%ld\n",total_recv);
    if(total_recv == file_size){
        printf("✅文件下载完整！\n");
    }else{
        printf("❌文件传输不完整！\n");
    }

    fclose(fp);
    close(sock);
    return 0;
}
