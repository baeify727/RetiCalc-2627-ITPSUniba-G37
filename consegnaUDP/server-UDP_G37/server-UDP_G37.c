#if defined _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    typedef SOCKET socket_t;
#else
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <netdb.h>
    #define closesocket close
    #define INVALID_SOCKET (-1)
    typedef int socket_t;
#endif

#include <stdio.h>
#include <string.h>
#define BUFFER_SIZE 1024

int main() {

    #if defined _WIN32
        WSADATA wsaData;
        int result = WSAStartup(MAKEWORD(2,2), &wsaData);
        if (result != 0) {
            printf("Errore di inizializzazione della socket.\n");
            return -1;
        }
    #endif

    socket_t server_socket = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (server_socket == INVALID_SOCKET) {
        printf("Creazione della socket fallita.\n");
        #if defined _WIN32
            WSACleanup();
        #endif
        return -2;
    }

    int server_port = -1;
    int ch;

    do{
        printf("Inserisci un numero di porta per il server (1024 - 65535): ");
        if (scanf("%d", &server_port) != 1) {
            server_port = -1;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }
        if (server_port < 1024 || server_port > 65535) {
            printf("Valore per la porta non valido.\n");
        }
    } while (server_port < 1024 || server_port > 65535);
    
    struct sockaddr_in server_address;
    struct sockaddr_in client_address;

    memset(&client_address, 0, sizeof(client_address));
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons((unsigned short)server_port);

    if (inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr) <= 0) {
        printf("Indirizzo IP del server non valido.\n");
        closesocket(server_socket);
        #if defined _WIN32
            WSACleanup();
        #endif
        return -3;
    }

    if (bind(server_socket, (struct sockaddr*) &server_address, sizeof(server_address)) != 0) {
        printf("Errore di binding della socket server.\n");
        closesocket(server_socket);
        #if defined _WIN32
            WSACleanup();
        #endif
        return -4;
    }

    unsigned int client_addr_len;
    char buffer[BUFFER_SIZE];
    int received_msg_size;

    while(1) {
        client_addr_len = sizeof(client_address);
        received_msg_size = recvfrom(server_socket, buffer, BUFFER_SIZE, 0, (struct sockaddr*) &client_address, &client_addr_len);

        printf("Messaggio ricevuto dal client: %s\n", inet_ntoa(client_address.sin_addr));
        printf("Ricevuto: %s\n", buffer);

    }
}
