#ifndef NETWORK_H
#define NETWORK_H

/*dichiarazione funzioni che astraggono la logica di basso livello delle socket fornendo funzionalità di alto livello
per la comunicazione con il client*/

//prototipo funzione per ricevere un comando dal client
int recv_command(int sc, char* buffer);

//prototipo funzione per inviare una risposta al client
void send_response(int sc, const char* msg);

#endif