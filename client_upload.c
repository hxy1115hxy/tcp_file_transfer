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
    int sock;
    struct sockaddr_in serv_addr;
    char buffer[BUF_SIZE]={0};

    sock = socket(AF_INET,SOCK_STREAM,0);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET,"127.0.0.1",&serv_addr.sin_addr);
    connect(sock,(struct sockaddr *)&serv_addr,sizeof(serv_addr));

    //========已修改打开15M待上传文件 big_upload.bin========
    FILE *fp = fopen("big_upload.bin","rb");
    fseek(fp,0,SEEK_END);
    long fsize = ftell(fp);
    fseek(fp,0,SEEK_SET);
    printf("客户端待上传文件大小：%ld\n",fsize);

    send(sock,&fsize,sizeof(long),0);

    size_t rcnt;
    while( (rcnt = fread(buffer,1,BUF_SIZE,fp))>0 )
    {
        send(sock,buffer,rcnt,0);
    }
    printf("客户端上传发送完毕\n");

    fclose(fp);
    close(sock);
    return 0;
}
