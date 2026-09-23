#include <iostream>
#include <cstring>

using namespace std;

struct VERBALE {
    char codice[16];
    char data_emissione[11];     // aaaa-mm-gg
    char data_appello[11];       // aaaa-mm-gg
    char data_superamento[11];   // aaaa-mm-gg
    char codice_insegnamento[11];
    char nome_docente[51];
    char matricola[8];
    int voto;
};

struct NODO {
    VERBALE dato;
    NODO *next;
};

int ins_testa(NODO * &head, VERBALE dato) {
    NODO *t = new NODO;
    if (t == NULL) {
        cout << "Errore Allocazione";
        return -1;
    }
    t->dato = dato;
    t->next = head;
    head = t;
    return 0;
}

bool isAnno2025(char data[]) {
    // Verifica se l'anno è 2025 (primi 4 caratteri)
    return (data[0] == '2' && data[1] == '0' && 
            data[2] == '2' && data[3] == '5');
}

int cerca_insegnamento(char codice[], char *Insegnamenti[], int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(codice, Insegnamenti[i]) == 0)
            return i;
    }
    return -1;
}

void CalcolaConteggiInsegnamenti(NODO *lista,
                                 char *Insegnamenti[], int size,
                                 int conteggi[], bool init) {
    NODO *p = lista;
    int pos;

    if (init) {
        for (int i = 0; i < size; i++)
            conteggi[i] = 0;
    }

    while (p != NULL) {
        // Conta solo se l'appello è del 2025
        if (isAnno2025(p->dato.data_appello)) {
            pos = cerca_insegnamento(p->dato.codice_insegnamento, 
                                    Insegnamenti, size);
            if (pos >= 0)
                conteggi[pos]++;
        }
        p = p->next;
    }
}

int CalcolaMaxPos(int conteggi[], int size) {
    int max_pos = -1;
    int max_val = 0;

    for (int i = 0; i < size; i++) {
        if (conteggi[i] > max_val) {
            max_val = conteggi[i];
            max_pos = i;
        }
    }

    return max_pos;
}

int CopiaSeInsMax(NODO *lista, char insMax[], NODO * &listaOut) {
    NODO *p = lista;
    while (p != NULL) {
        // Copia solo se è del 2025 e dell'insegnamento insMax
        if (isAnno2025(p->dato.data_appello) &&
            strcmp(p->dato.codice_insegnamento, insMax) == 0) {
            if (ins_testa(listaOut, p->dato) == -1)
                return -1; // errore allocazione
        }
        p = p->next;
    }
    return 0;
}

NODO* CopiaAlcuniVerbali(NODO *lista1, NODO *lista2, 
                         char *Insegnamenti[], int size) {
    if (size < 1)
        return NULL;

    int conteggi[size];
    NODO *listaOut = NULL;

    // (1) Conteggio (una scansione per lista)
    CalcolaConteggiInsegnamenti(lista1, Insegnamenti, size, conteggi, true);
    CalcolaConteggiInsegnamenti(lista2, Insegnamenti, size, conteggi, false);

    // (2) insMax (se esiste)
    int max_pos = CalcolaMaxPos(conteggi, size);
    if (max_pos < 0)
        return NULL;

    char *insMax = Insegnamenti[max_pos];

    // (3) Copia (seconda scansione solo di lista1)
    if (CopiaSeInsMax(lista1, insMax, listaOut) == -1)
        return NULL;

    return listaOut;
}