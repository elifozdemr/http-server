#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 8080

int sunucu;
int istemci;
struct sockaddr_in adres;
char istek[4096];

void socketOlustur() {
    sunucu = socket(AF_INET,SOCK_STREAM,0);
    if (sunucu == -1) {
        perror("Socket olusturulamadi\n");
        exit(1);
    }
}
void adresBelirle() {
    adres.sin_family= AF_INET;
    adres.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
    adres.sin_port= htons(PORT);

    if (bind(sunucu,(struct sockaddr *)&adres,
        sizeof(adres))==-1){
        perror("Bind hatasi");
        close(sunucu);
        exit(1);
    }
}
void dinle() {
    if (listen(sunucu,5)==-1) {
        perror("Listen hatasi");
        close(sunucu);
        exit(1);
    }
    printf("Sunucu calisiyor: http://localhost:8080\n");
}

void baglantiKabulEt() {
    if ((istemci = accept(sunucu,NULL,NULL))==-1) {
        perror("Baglanti hatasi");
    }
    printf("Baglanti kabul edildi.\n");
}

void istekOku() {
    memset(istek,0,sizeof(istek));
    recv(istemci,istek,sizeof(istek)-1,0);
    printf("Gelen istek:\n%s\n",istek);
}

void cevapGonder() {
   char cevap[] =
       "HTTP/1.1 200 OK\r\n"
       "Content-Type: text/html\r\n"
       "Connection: close\r\n"
       "\r\n"
       "<h1>Merhaba! Sunucum calisiyor.</h1>";

    send(istemci,cevap,strlen(cevap),0);
}

void sunucuyuCalistir() {
    while (1) {
        baglantiKabulEt();

    if (istemci==-1) {
        continue;
    }
    istekOku();
    cevapGonder();
    close(istemci);
}
}
int main() {
    socketOlustur();
    adresBelirle();
    dinle();
    sunucuyuCalistir();

    return 0;
}