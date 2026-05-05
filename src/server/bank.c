#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include "common.h"
#include "network.h"
#include "bank.h"

//definizione del nuovo tipo di dato Movimento, basato su una struttura anonima, che incapsula i vari campi
typedef struct {
    int id;
    float importo;
    char causale[128];
} Movimento;

/*dichiarazione, definizione ed inizializzazione delle variabili globali che compongono lo stato privato della banca
con una visibilità limitata soltanto a questo file (stato privato del modulo)*/

static int id_movimento = 1;
static pthread_mutex_t id_movimento_lock;

static Movimento movimenti[MAX_MOVIMENT];
static int num_movimenti = 0;
static pthread_mutex_t movimenti_lock;

/*definizione delle funzioni dichiarate nel file header bank.h che agiscono in maniera thread-safe sullo stato della
banca*/

void init_bank(void) {
    pthread_mutex_init(&id_movimento_lock, NULL);
    pthread_mutex_init(&movimenti_lock, NULL);
}

void create_moviment(int sc, char* buffer) {
    Movimento m;
    
    if (sscanf(buffer, "ADD %f %127[^\n]", &m.importo, m.causale) != 2) {
        send_response(sc, "ERR formato operazione ADD non valido");
        return;
    }

    pthread_mutex_lock(&id_movimento_lock);
    m.id = id_movimento++;
    pthread_mutex_unlock(&id_movimento_lock);

    int aggiunto = 0;
    pthread_mutex_lock(&movimenti_lock);
    if (num_movimenti < MAX_MOVIMENT) {
        movimenti[num_movimenti++] = m;
        aggiunto = 1;
    }
    pthread_mutex_unlock(&movimenti_lock);
    
    if (aggiunto) {
        char line[80];
        snprintf(line, 80, "OK movimento con ID %d aggiunto con successo", m.id);
        send_response(sc, line);
    } else {
        send_response(sc, "ERR massimo numero di movimenti raggiunto");
    }
}

void list_moviment(int sc) {
    char send_buffer[SEND_BUFFER];

    pthread_mutex_lock(&movimenti_lock);
    if (num_movimenti == 0) {
        snprintf(send_buffer, SEND_BUFFER, "non ci sono ancora movimenti da mostrare");
    } else {
        int offset = 0;
        for (int i = 0; i < num_movimenti; i++) {
            int n_byte_scritti = snprintf(send_buffer + offset, SEND_BUFFER - offset,
                "ID: %d, importo: %.2f, causale: %s\n", movimenti[i].id, movimenti[i].importo, movimenti[i].causale);
            if (n_byte_scritti >= (SEND_BUFFER - offset)) {
                break;
            }
            offset += n_byte_scritti;
        }
    }
    pthread_mutex_unlock(&movimenti_lock);
    send_response(sc, send_buffer);
}

void update_moviment(int sc, char* buffer) {
    int id;
    float new_importo;
    char new_causale[128];

    if (sscanf(buffer, "UPDATE %d %f %127[^\n]", &id, &new_importo, new_causale) != 3) {
        send_response(sc, "ERR formato operazione UPDATE non valido");
        return;
    }

    int aggiornato = 0;
    pthread_mutex_lock(&movimenti_lock);
    for (int i = 0; i < num_movimenti; i++) {
        if (movimenti[i].id == id) {
            movimenti[i].importo = new_importo;
            snprintf(movimenti[i].causale, 128, "%s", new_causale);
            aggiornato = 1;
            break;
        }
    }
    pthread_mutex_unlock(&movimenti_lock);
    
    if (aggiornato) {
        send_response(sc, "OK movimento aggiornato con successo");
    } else {
        send_response(sc, "ERR movimento con ID specificato non trovato");
    }
}

void delete_moviment(int sc, char* buffer) {
    int id;
    
    if (sscanf(buffer, "DELETE %d", &id) != 1) {
        send_response(sc, "ERR formato operazione DELETE non valido");
        return;
    }

    int cancellato = 0;
    pthread_mutex_lock(&movimenti_lock);
    for (int i = 0; i < num_movimenti; i++) {
        if (movimenti[i].id == id) {
            if (i != num_movimenti - 1) {
                movimenti[i] = movimenti[num_movimenti - 1];
            }
            num_movimenti--;
            cancellato = 1;
            break;
        }
    }
    pthread_mutex_unlock(&movimenti_lock);
    
    if (cancellato) {
        send_response(sc, "OK movimento eliminato con successo");
    } else {
        send_response(sc, "ERR movimento con ID specificato non trovato");
    }
}