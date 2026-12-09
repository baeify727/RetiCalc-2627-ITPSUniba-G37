#if defined _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    typedef SOCKET socket_t;
    #define wait() Sleep(2000)
#else
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <netdb.h>
    #define closesocket close
    #define INVALID_SOCKET (-1)
    typedef int socket_t;
    #define wait() sleep(2)
#endif

#include <stdio.h>
#include <string.h>
#define MAX_STRING 1024

int main() {

    #if defined _WIN32
        WSADATA wsaData;
        int result = WSAStartup(MAKEWORD(2,2), &wsaData);
        if (result != 0) {
            printf("Errore di inizializzazione della socket.\n");
            return -1;
        }
    #endif

    socket_t client_socket = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (client_socket == INVALID_SOCKET) {
        printf("Creazione della socket fallita.\n");
        #if defined _WIN32
            wait();
            WSACleanup();
        #endif
        return -2;
    }

    char server_ip_name[256];
    int server_port;

    printf("Inserisci il nome dell'indirizzo del server: ");
    scanf("%255s", server_ip_name);
    printf("Inserisci la porta del server: ");
    scanf("%d", &server_port);

    struct hostent *host;
    struct in_addr* addr;
    host = gethostbyname(server_ip_name);
    if (host == NULL) {
        printf("Errore nella risoluzione del nome.\n");
        #if defined _WIN32
            wait();
            WSACleanup();
        #endif
        closesocket(client_socket);
        return -3;
    } else {
        addr = (struct in_addr*) host->h_addr_list[0];
    }

    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons((unsigned short)server_port);
    server_address.sin_addr = *addr;

    char string[MAX_STRING];
    do {
        printf("Inserisci la stringa da inviare al server: ");
        scanf("%1024s", string);
        if (strlen(string) > MAX_STRING) {
            printf("Stringa troppo lunga.\n");
        }
    } while (strlen(string) > MAX_STRING);
    int str_len = strlen(string);
    
    if (sendto(client_socket, string, str_len, 0, (struct sockaddr*) &server_address, sizeof(server_address)) != str_len) {
        printf("Errore nell'invio della stringa.\n");
        #if defined _WIN32
            wait();
            WSACleanup();
        #endif
        closesocket(client_socket);
        return -4;
    }
    
}