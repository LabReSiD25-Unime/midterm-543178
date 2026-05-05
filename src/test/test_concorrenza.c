#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <time.h>

#define NUM_TEST_THREADS 12

void* stress_client(void* arg) {
    int id = *((int*)arg);

    int sd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8081);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("thread %d: errore nella connessione\n", id);
        close(sd);
        pthread_exit(NULL);
    }

    char cmd[128];
    snprintf(cmd, sizeof(cmd), "ADD %d.00 Deposito_da_Thread_%d", id, id);
    
    int msg_len = strlen(cmd);
    int msg_len_nbo = htonl(msg_len);

    send(sd, &msg_len_nbo, sizeof(int), 0);
    send(sd, cmd, msg_len, 0);
    
    sleep(2);

    int res_len_nbo;
    int byte_rcv = recv(sd, &res_len_nbo, sizeof(int), 0);

    if (byte_rcv <= 0) {
        printf("thread %d: connessione chiusa dal server\n", id);
        close(sd);
        pthread_exit(NULL);
    }

    int res_len = ntohl(res_len_nbo);
    char res_buffer[256] = {0};

    recv(sd, res_buffer, res_len, 0);

    printf("thread %d: risposta dal server: %s\n", id, res_buffer);

    close(sd);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads [NUM_TEST_THREADS];
    int tids [NUM_TEST_THREADS];

    printf("inizio del test, lancio di %d thread concorrenti\n", NUM_TEST_THREADS);

    //creazione dei thread client concorrenti
    for(int i = 0; i < NUM_TEST_THREADS; i++) {
        tids[i] = i+1;
        pthread_create(&threads[i], NULL, stress_client, &tids[i]);
    }

    //attesa della terminazione dei client lanciati
    for(int i = 0; i < NUM_TEST_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("test concluso\n");
    return 0;
}