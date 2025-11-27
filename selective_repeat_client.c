#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9009
#define WINDOW_SIZE 4
#define TOTAL_FRAMES 10

int main() {
    int client_socket;
    struct sockaddr_in server_addr;
    char frame[10];
    char ack[10];
    int sent_frames[TOTAL_FRAMES] = {0};
    
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        printf("Error in socket creation\n");
        exit(1);
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    if (connect(client_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        printf("Connection failed\n");
        exit(1);
    }
    
    int base = 0;
    while (base < TOTAL_FRAMES) {
        for (int i = 0; i < WINDOW_SIZE && (base + i) < TOTAL_FRAMES; i++) {
            if (!sent_frames[base + i]) {
                sprintf(frame, "%d", base + i);
                printf("Sending frame: %s\n", frame);
                send(client_socket, frame, sizeof(frame), 0);
            }
        }
        
        recv(client_socket, ack, sizeof(ack), 0);
        int ack_no = atoi(ack);
        if (ack_no >= base) {
            printf("ACK received for frame %d\n", ack_no);
            sent_frames[ack_no] = 1;
            while (sent_frames[base]) base++;
        } else {
            printf("Frame %d lost, resending...\n", ack_no);
            sent_frames[ack_no] = 0;
        }
    }
    
    close(client_socket);
    return 0;
}

