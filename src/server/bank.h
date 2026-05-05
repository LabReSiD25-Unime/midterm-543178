#ifndef BANK_H
#define BANK_H

/*dichiarazione funzioni thread-safe per interagire con lo stato della banca e gestire le operazioni CRUD sulle
transazioni del conto dell'utente*/

//prototipi funzioni per interagire con lo stato della banca
void init_bank(void);
void create_moviment(int sc, char* buffer);
void list_moviment(int sc);
void update_moviment(int sc, char* buffer);
void delete_moviment(int sc, char* buffer);

#endif