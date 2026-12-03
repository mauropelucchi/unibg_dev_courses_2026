/*
Lezione del 03/12/2026 - Esercizio 1
Strutture + liste: inserimento in testa, esattamente DUE scansioni

Un corriere gestisce le proprie spedizioni. Una spedizione e' descritta
dal tipo strutturato SPEDIZIONE: codice (12 caratteri), data di spedizione
e data di consegna (stringhe aaaa-mm-gg), codice del deposito
(10 caratteri), peso (virgola mobile), stato (1 = in transito,
2 = consegnata, 3 = resa).

Si definisca la lista dinamica con campo informativo di tipo SPEDIZIONE.

Si scriva la funzione SpedizioniDepositoMax, che riceve la lista listaIn,
un vettore di stringhe depositi (vettore di puntatori a carattere) e
l'intero size (numero di elementi di depositi).
(1) Per ciascun deposito del vettore, la funzione conta le spedizioni
    consegnate (stato 2) la cui consegna e' avvenuta nello stesso anno
    e mese della spedizione.
(2) Trova il deposito con il massimo numero di spedizioni di questo tipo
    (se esiste; a parita' vale il primo nel vettore).
(3) Restituisce una nuova lista (listaOut) con una copia di tutte e sole
    le spedizioni contate al punto 1 per quel deposito.
In caso di errore, o se nessun deposito ha spedizioni di interesse,
la funzione restituisce NULL.

Vincoli: esattamente DUE scansioni di listaIn, senza modificarla e senza
copie temporanee; nessuna duplicazione di codice.
*/

#include <iostream>
#include <cstring>

using namespace std;

struct SPEDIZIONE {
    char codice[12 + 1];
    char data_spedizione[10 + 1];   // aaaa-mm-gg
    char data_consegna[10 + 1];     // aaaa-mm-gg
    char deposito[10 + 1];
    float peso;
    int stato;                      // 1 in transito, 2 consegnata, 3 resa
};

struct NODO {
    SPEDIZIONE dato;
    NODO *next;
};

// head per reference: la funzione deve poter cambiare la testa
int ins_testa(NODO *&head, SPEDIZIONE dato) {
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

// posizione del deposito nel vettore, -1 se non c'e'
int cerca_deposito(char deposito[], char *depositi[], int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(deposito, depositi[i]) == 0)
            return i;
    }
    return -1;
}

// La condizione del punto 1 sta in UNA sola funzione, usata in entrambe
// le scansioni: cosi' non si duplica codice.
// "aaaa-mm" sono i primi 7 caratteri: basta confrontare quelli.
bool da_contare(SPEDIZIONE s) {
    return s.stato == 2 &&
           strncmp(s.data_spedizione, s.data_consegna, 7) == 0;
}

NODO *SpedizioniDepositoMax(NODO *listaIn, char *depositi[], int size) {
    if (size < 1)
        return NULL;

    int contatori[size];
    int i, pos;
    NODO *p;
    NODO *listaOut = NULL;

    for (i = 0; i < size; i++)
        contatori[i] = 0;

    // PRIMA scansione: conteggio per deposito
    for (p = listaIn; p != NULL; p = p->next) {
        if (da_contare(p->dato)) {
            pos = cerca_deposito(p->dato.deposito, depositi, size);
            if (pos >= 0)
                contatori[pos]++;
        }
    }

    // massimo: si lavora sul vettore, NON e' una scansione della lista
    int max_pos = -1;
    int max_val = 0;
    for (i = 0; i < size; i++) {
        if (contatori[i] > max_val) {   // > stretto: a parita' vince il primo
            max_val = contatori[i];
            max_pos = i;
        }
    }
    if (max_pos < 0)
        return NULL;                    // nessuna spedizione di interesse

    // SECONDA scansione: copia in testa a listaOut
    for (p = listaIn; p != NULL; p = p->next) {
        if (da_contare(p->dato) &&
            strcmp(p->dato.deposito, depositi[max_pos]) == 0) {
            if (ins_testa(listaOut, p->dato) == -1)
                return NULL;
        }
    }

    return listaOut;
}

// ---------------------------------------------------------------------
// Solo per provare in aula (all'esame il main non e' richiesto)
// ---------------------------------------------------------------------
void stampa(NODO *lista) {
    for (NODO *p = lista; p != NULL; p = p->next)
        cout << p->dato.codice << " " << p->dato.deposito << " "
             << p->dato.data_spedizione << " -> " << p->dato.data_consegna
             << " stato " << p->dato.stato << endl;
}

int main() {
    SPEDIZIONE dati[] = {
        {"SPED00000001", "2026-10-03", "2026-10-07", "BG01", 2.5, 2},
        {"SPED00000002", "2026-10-28", "2026-11-02", "BG01", 1.0, 2}, // mese diverso
        {"SPED00000003", "2026-11-05", "2026-11-09", "MI02", 7.2, 2},
        {"SPED00000004", "2026-11-10", "2026-11-12", "MI02", 0.8, 2},
        {"SPED00000005", "2026-11-11", "2026-11-15", "MI02", 3.3, 1}, // in transito
        {"SPED00000006", "2026-11-20", "2026-11-22", "BS03", 4.1, 2}, // non nel vettore
        {"SPED00000007", "2026-11-21", "2026-11-25", "BG01", 9.9, 3}, // resa
        {"SPED00000008", "2025-11-21", "2026-11-25", "BG01", 9.9, 2}  // anno diverso
    };
    char d1[] = "BG01", d2[] = "MI02", d3[] = "CR04";
    char *depositi[] = {d1, d2, d3};

    NODO *lista = NULL;
    for (int i = 7; i >= 0; i--)
        ins_testa(lista, dati[i]);

    cout << "listaIn:" << endl;
    stampa(lista);

    NODO *out = SpedizioniDepositoMax(lista, depositi, 3);
    cout << endl << "listaOut (atteso: MI02, spedizioni 4 e 3):" << endl;
    stampa(out);

    char *solo_cr[] = {d3};
    if (SpedizioniDepositoMax(lista, solo_cr, 1) == NULL)
        cout << endl << "Nessun deposito di interesse: NULL (corretto)" << endl;

    return 0;
}
