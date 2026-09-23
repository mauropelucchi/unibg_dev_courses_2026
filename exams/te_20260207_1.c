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


// Estrae il valore numerico da una sottostringa della data
int estrai_valore(char data[], int ini, int len) {
    char buffer[len + 1];
    int i;
    for (i = 0; i < len; i++)
        buffer[i] = data[ini + i];
    buffer[i] = '\0';
    return atoi(buffer);
}

// Verifica se la data è nel secondo semestre 2025 (luglio-dicembre)
bool isSecondoSemestre2025(char data[]) {
    int anno = estrai_valore(data, 0, 4);
    int mese = estrai_valore(data, 5, 2);
    
    return (anno == 2025 && mese >= 7 && mese <= 12);
}

int cerca_insegnamento(char codice[], char *Insegnamenti[], int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(codice, Insegnamenti[i]) == 0)
            return i;
    }
    return -1;
}

// SCANSIONE 1: conta i verbali del secondo semestre 2025 per ogni insegnamento
void ContaVerbaliSecondoSemestre(NODO *listaIn, char *Insegnamenti[], 
                                 int size, int conteggi[]) {
    NODO *p = listaIn;
    int pos;

    // Inizializzazione
    for (int i = 0; i < size; i++)
        conteggi[i] = 0;

    // Scansione
    while (p != NULL) {
        if (isSecondoSemestre2025(p->dato.data_appello)) {
            pos = cerca_insegnamento(p->dato.codice_insegnamento, 
                                    Insegnamenti, size);
            if (pos >= 0)
                conteggi[pos]++;
        }
        p = p->next;
    }
}

// Trova l'insegnamento con il massimo numero di verbali
int CalcolaInsMax(int conteggi[], int size) {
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

// SCANSIONE 2: copia i verbali che soddisfano i criteri
int CopiaVerbaliSelezionati(NODO *listaIn, char *insMax, 
                            NODO * &listaOut) {
    NODO *p = listaIn;
    int num_copiati = 0;

    while (p != NULL) {
        // Copia solo se: appello secondo semestre 2025, insegnamento insMax, voto >= 27
        if (isSecondoSemestre2025(p->dato.data_appello) &&
            strcmp(p->dato.codice_insegnamento, insMax) == 0 &&
            p->dato.voto >= 27) {
            
            if (ins_testa(listaOut, p->dato) == -1)
                return -1; // errore allocazione
            
            num_copiati++;
        }
        p = p->next;
    }

    return num_copiati;
}

int CopiaVerbaliSecondoSemestre(NODO *listaIn, char *Insegnamenti[], 
                                int size, NODO * &listaOut) {
    if (size < 1 || listaIn == NULL)
        return -1;

    int conteggi[size];
    listaOut = NULL;

    // SCANSIONE 1: conta verbali secondo semestre 2025 per ogni insegnamento
    ContaVerbaliSecondoSemestre(listaIn, Insegnamenti, size, conteggi);

    // Punto 2: determina insMax
    int max_pos = CalcolaInsMax(conteggi, size);
    
    if (max_pos < 0)
        return -1; // nessun insegnamento con verbali secondo semestre 2025

    char *insMax = Insegnamenti[max_pos];

    // SCANSIONE 2: copia verbali selezionati
    int num_copiati = CopiaVerbaliSelezionati(listaIn, insMax, listaOut);
    
    if (num_copiati == -1) {
        return -1;
    }

    return num_copiati;
}