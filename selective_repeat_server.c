#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>

#define PORT 9009
#define WINDOW_SIZE 4
#define TOTAL_FRAMES 10

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char frame[10];
    char ack[10];
    int received_frames[TOTAL_FRAMES] = {0};
    
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        printf("Error in socket creation\n");
        exit(1);
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        printf("Binding failed\n");
        exit(1);
    }
    
    listen(server_socket, 1);
    printf("Server listening on port %d...\n", PORT);
    
    addr_size = sizeof(client_addr);
    client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_size);
    if (client_socket < 0) {
        printf("Connection failed\n");
        exit(1);
    }
    
    int expected_frame = 0;
    while (expected_frame < TOTAL_FRAMES) {
        recv(client_socket, frame, sizeof(frame), 0);
        int received_frame = atoi(frame);
        
        if (received_frame >= expected_frame && received_frame < expected_frame + WINDOW_SIZE) {
            printf("Received frame: %d\n", received_frame);
            received_frames[received_frame] = 1;
            sprintf(ack, "%d", received_frame);
            send(client_socket, ack, sizeof(ack), 0);
        } else {
            printf("Frame %d out of order, resending last ACK for %d\n", received_frame, expected_frame - 1);
            sprintf(ack, "%d", expected_frame - 1);
            send(client_socket, ack, sizeof(ack), 0);
        }
        
        while (received_frames[expected_frame]) expected_frame++;
    }
    
    close(client_socket);
    close(server_socket);
    return 0;
}

