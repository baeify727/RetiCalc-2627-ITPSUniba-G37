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
    #include <sys/time.h>
    #define closesocket close
    #define INVALID_SOCKET (-1)
    typedef int socket_t;
    #define wait() sleep(2)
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

    socket_t client_socket = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (client_socket == INVALID_SOCKET) {
        printf("Creazione della socket fallita.\n");
        #if defined _WIN32
            wait();
            WSACleanup();
        #endif
        return -2;
    }

    #if defined _WIN32
        DWORD timeout = 3000;
        setsockopt(client_socket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
    #else
        struct timeval timeout;
        timeout.tv_sec = 3;
        timeout.tv_usec = 0;
        setsockopt(client_socket, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    #endif

    char server_ip_name[256];
    int server_port;

    struct sockaddr_in server_address;     
    int received_msg_size;                 
    unsigned int server_addr_len;          
    char buffer[BUFFER_SIZE];            

    do {                                

        printf("Inserisci il nome dell'indirizzo del server: ");
        scanf("%255s", server_ip_name);
        printf("Inserisci la porta del server: ");
        scanf("%d", &server_port);

        struct hostent *host;
        struct in_addr* addr;

        printf("GetHostByName potrebbe metterci un po'  ...\n");
        host = gethostbyname(server_ip_name);
        if (host == NULL) {
            printf("Errore nella risoluzione del nome.\n");
            received_msg_size = -1;
            continue;
        } else {
            addr = (struct in_addr*) host->h_addr_list[0];
        }

        memset(&server_address, 0, sizeof(server_address));
        server_address.sin_family = AF_INET;
        server_address.sin_port = htons((unsigned short)server_port);
        server_address.sin_addr = *addr;

        char string[BUFFER_SIZE];
        do {
            printf("Inserisci la stringa da inviare al server: ");
            scanf("%1023s", string);
            if (strlen(string) > BUFFER_SIZE) {
                printf("Stringa troppo lunga.\n");
            }
        } while (strlen(string) > BUFFER_SIZE);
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

        memset(buffer, 0, BUFFER_SIZE);                                                                                        
        server_addr_len = sizeof(server_address);                                                                              
        received_msg_size = recvfrom(client_socket, buffer, BUFFER_SIZE, 0, (struct sockaddr*) &server_address, &server_addr_len);

        if (received_msg_size <= 0 || strcmp(buffer, "OK") != 0) printf("Server non raggiungibile o porta errata\n");

    } while (received_msg_size <= 0 || strcmp(buffer, "OK") != 0);                                                             

    printf("Ricevuto: %s\n", buffer);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    char u_vocals[6] = "AEIOU";

    do {
        
        memset(buffer, 0, BUFFER_SIZE);
        printf("[STRINGA VUOTA PER CHIUDERE] Inserisci un'altra stringa da inviare al server: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\r\n")] = '\0';

        if (sendto(client_socket, buffer, BUFFER_SIZE, 0, (struct sockaddr*) &server_address, sizeof(server_address)) != BUFFER_SIZE) {
            printf("Errore nell'invio della stringa.\n");
            #if defined _WIN32
                wait();
                WSACleanup();
            #endif
            closesocket(client_socket);
            return -4;
        }

        received_msg_size = recvfrom(client_socket, buffer, BUFFER_SIZE, 0, (struct sockaddr*) &server_address, &server_addr_len);
        if (buffer[0] != '\0') {
            printf("Ricevuto con vocali in maiuscolo: %s\n", buffer);

            printf("Vocali: ");
            for (int i = 0; i < received_msg_size; i++) {
                for(int j = 0; j < 5; j++) {
                    if (buffer[i] == u_vocals[j]) {
                        printf("%c ", buffer[i]);
                    }
                }
            }
            printf("\n");
        }

    } while (buffer[0] != '\0');
    
    closesocket(client_socket);
    #if defined _WIN32
        WSACleanup();
    #endif
    return 0;
    
}