#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>

#include "common.h"
#include "network.h"
#include "bank.h"

/*dichiarazione, definizione ed inizializzazione delle variabili globali che compongono lo stato privato del
server, con una visibilità limitata soltanto a questo file*/
static int num_clienti = 0;
static pthread_mutex_t num_clienti_lock;

//la start routine eseguita dai thread all'avvio viene definita ed è visibile solo in questo file
static void* client_handler(void* arg) {
    int sc = *((int*)arg);
    free(arg);

    char cmd_buffer[RECV_BUFFER];

    printf("inizio a ricevere le operazioni da eseguire\n");

    while (recv_command(sc, cmd_buffer)) {
        if (strncmp(cmd_buffer, "ADD ", 4) == 0) {
            create_moviment(sc, cmd_buffer);
        } else if (strcmp(cmd_buffer, "LIST") == 0) {
            list_moviment(sc);
        } else if (strncmp(cmd_buffer, "UPDATE ", 7) == 0) {
            update_moviment(sc, cmd_buffer);
        } else if (strncmp(cmd_buffer, "DELETE ", 7) == 0) {
            delete_moviment(sc, cmd_buffer);
        } else {
            send_response(sc, "comando non riconosciuto");
        }
    }
    
    close(sc);
    pthread_mutex_lock(&num_clienti_lock);
    printf("client disconnesso, client attualmente connessi %d\n", --num_clienti);
    pthread_mutex_unlock(&num_clienti_lock);

    pthread_exit(NULL);
}

int main(int argc, char const *argv[]) {
    pthread_mutex_init(&num_clienti_lock, NULL); //inizializzazione del mutex che protegge lo stato privato del server
    init_bank(); //inizializzazione del mutex che protegge lo stato privato della banca

    struct sockaddr_in my_addr;
    my_addr.sin_family = AF_INET;
    my_addr.sin_addr.s_addr = INADDR_ANY;
    my_addr.sin_port = htons(8081);

    int listen_socket;
    if ((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("errore nel creare la socket");
        exit(EXIT_FAILURE);
    }

    if (bind(listen_socket, (struct sockaddr*)&my_addr, sizeof(my_addr)) < 0) {
        perror("errore nel bind");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_socket, 5) < 0) {
        perror("errore nella listen");
        exit(EXIT_FAILURE);
    }

    printf("server in ascolto\n");

    int* sc;
    while (1) {
        //ciclo di servizio del server
        sc = malloc(sizeof(int));
        if ((*sc = accept(listen_socket, NULL, NULL)) < 0) {
            free(sc);
            continue;
        }

        pthread_mutex_lock(&num_clienti_lock);
        if (num_clienti >= MAX_CLIENT) {
            pthread_mutex_unlock(&num_clienti_lock);
            close(*sc);
            free(sc);
            printf("connessione rifiutata, massimo numero di client raggiunto\n");
            continue;
        }
        printf("connessione accettata, client attualmente connessi %d\n", ++num_clienti);
        pthread_mutex_unlock(&num_clienti_lock);

        pthread_t tid;
        pthread_create(&tid, NULL, client_handler, sc);
        pthread_detach(tid);
    }

    close(listen_socket);
    return 0;
}