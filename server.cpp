#include<arpa/inet.h>
#include<sys/socket.h>
#include<unistd.h>
#include<cstdio>
#include<iostream>
#include<string>

using namespace std;

int main(){
    int server=socket(AF_INET,SOCK_STREAM,0);
    if(server<0){
        perror("server");
        return 1;
    }
    int opt=1;
    int sock_opt=setsockopt(server,SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt));
    if(sock_opt<0){
        perror("sock opt");
        return 1;
    }
    sockaddr_in addr{};
    addr.sin_family=AF_INET;
    addr.sin_addr.s_addr=INADDR_ANY;
    addr.sin_port=htons(8080);
    int bind_n=bind(server,(sockaddr*)&addr,sizeof(addr));
    if(bind_n<0){
        perror("bind");
        return 1;
    }
    int listen_n=listen(server,SOMAXCONN);
    if(listen_n<0){
        perror("listen");
        close(server);
       return 1;
    }
    while(true){
        int client=accept(server,nullptr,nullptr);
        if(client<0){
            perror("accept");
            continue;
        }
        char buffer[4096];
        int n=recv(client,buffer,sizeof(buffer),0);
        if(n>0){
            cout<<string(buffer,n);
            string res="HTTP/1.1 200 OK\r\n"
                       "Content-Length:4 \r\n"
                        "Connection: close\r\n"
                       "\r\n"
                       "Hello\n";
            send(client,res.data(),res.size(),0);
        }
        close(client);
    }
}