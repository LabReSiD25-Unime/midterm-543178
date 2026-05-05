#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "network.h"

int main() {
    int sd;
    char cmd_buffer[SEND_BUFFER];
    char res_buffer[RECV_BUFFER];

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8081);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr); /*conversione dell'indirizzo IP del server da una
    rappresentazione testuale ad una rappresentazione binaria in Network Byte Order */

    if ((sd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("errore nella creazione della socket del client");
        exit(EXIT_FAILURE);
    }
    
    if (connect(sd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("connessione al server fallita");
        exit(EXIT_FAILURE);
    }

    printf("\nConnesso al server bancario, puoi iniziare ad inviare i comandi\n");
    printf("\ncomandi disponibili:\n");
    printf(" - ADD <importo> <causale>\n");
    printf(" - LIST\n");
    printf(" - UPDATE <id> <importo> <causale>\n");
    printf(" - DELETE <id>\n");
    printf("digita QUIT per uscire\n");
    
    while (1) {
        printf("\nInserisci comando > ");
        
        //lettura dell'input da tastiera
        if (fgets(cmd_buffer, sizeof(cmd_buffer), stdin) == NULL) {
            break;
        }

        if (strchr(cmd_buffer, '\n') == NULL) {
            //sanificazione del buffer di input
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        } else {
            //l'input è stato letto interamente, rimuoviamo il carattere '\n' lasciato da fgets
            cmd_buffer[strcspn(cmd_buffer, "\n")] = 0;
        }

        //gestione terminazione client
        if (strcmp(cmd_buffer, "QUIT") == 0 || strcmp(cmd_buffer, "quit") == 0) {
            printf("\nclient disconnesso\n");
            break;
        }

        //evitare di inviare stringhe vuote
        if (strlen(cmd_buffer) == 0) {
            continue;
        }

        send_command(sd, cmd_buffer); //invio del comando

        //ricezione della risposta
        if (!recv_response(sd, res_buffer)) {
            printf("\nerrore: impossibile ricevere la risposta\n");
            break;
        }

        printf("\nrisposta del server: %s\n", res_buffer);
    }
    
    close(sd);
    return 0;
}