#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "network.h"
#include "common.h"

//definizione funzione per ricevere un comando dal client
int recv_command(int sc, char* buffer) {
    int msg_len;
    int recv_len = sizeof(int);
    char* p = (char*)&msg_len;

    int byte_recv = 0;
    while (byte_recv < recv_len) {
        int n_byte_rcv = recv(sc, p + byte_recv, recv_len - byte_recv, 0);
        if (n_byte_rcv <= 0) {
            return 0;
        }
        byte_recv += n_byte_rcv;
    }
    
    msg_len = ntohl(msg_len); 

    if (msg_len <= 0 || msg_len >= RECV_BUFFER) {
        printf("errore: lunghezza comando non valida %d\n", msg_len);
        return 0;
    }

    byte_recv = 0;
    while (byte_recv < msg_len) {
        int n_byte_rcv = recv(sc, buffer + byte_recv, msg_len - byte_recv, 0);
        if (n_byte_rcv <= 0) {
            printf("errore: messaggio incompleto\n");
            return 0;
        }
        byte_recv += n_byte_rcv;
    }
    buffer[msg_len] = '\0';

    printf("comando ricevuto: %s\n", buffer);
    return 1;
}

//definizione funzione per inviare una risposta al client
void send_response(int sc, const char* res) {
    int msg_len = strlen(res);
    int msg_len_nbo = htonl(msg_len); 
    int dim = sizeof(int);

    char* p = (char*)&msg_len_nbo;

    int byte_snd = 0;
    while (byte_snd < dim) {
        int n_byte_sent = send(sc, p + byte_snd, dim - byte_snd, 0);
        if (n_byte_sent <= 0) {
            return;
        }
        byte_snd += n_byte_sent;
    }

    byte_snd = 0;
    while (byte_snd < msg_len) {
        int n_byte_sent = send(sc, res + byte_snd, msg_len - byte_snd, 0);
        if (n_byte_sent <= 0) {
            return;
        }
        byte_snd += n_byte_sent;
    }
}