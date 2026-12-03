/*
Lezione del 03/12/2026 - Esercizio 2
Strutture + liste: inserimento ordinato, due liste, niente duplicati

Una biblioteca gestisce i prestiti. Un prestito e' descritto dal tipo
strutturato PRESTITO: codice (10 caratteri, identifica univocamente il
prestito), data del prestito e data di scadenza (stringhe aaaa-mm-gg),
codice del libro (10 caratteri), email dell'utente (250 caratteri),
stato (1 = in corso, 2 = restituito).

Si definisca la lista dinamica con campo informativo di tipo PRESTITO.

Si scriva la funzione InserisciPrestitiInCorso, che riceve due liste di
prestiti, lista1 e lista2. lista2 e' ordinata per data di scadenza
crescente. La funzione inserisce in lista2, mantenendola ordinata, una
copia di tutti i prestiti in corso (stato 1) di lista1 che non sono gia'
presenti in lista2 (si usi il codice del prestito per la verifica).
A parita' di data di scadenza, il nuovo prestito va dopo quelli gia'
presenti.
La funzione restituisce il numero di prestiti inseriti, -1 in caso di
errore.

N.B. lista2 potrebbe essere vuota all'inizio.
N.B. lista1 non deve essere modificata.
N.B. Si eviti la duplicazione del codice.
*/

#include <iostream>
#include <cstring>

using namespace std;

struct PRESTITO {
    char codice[10 + 1];
    char data_prestito[10 + 1];     // aaaa-mm-gg
    char data_scadenza[10 + 1];     // aaaa-mm-gg
    char codice_libro[10 + 1];
    char email[250 + 1];
    int stato;                      // 1 in corso, 2 restituito
};

struct NODO {
    PRESTITO dato;
    NODO *next;
};

// Inserimento ordinato per data_scadenza crescente.
// Le date aaaa-mm-gg si confrontano direttamente con strcmp:
// l'ordine alfabetico coincide con l'ordine cronologico.
int ins_ordinato(NODO *&head, PRESTITO dato) {
    NODO *t = new NODO;
    if (t == NULL) {
        cout << "Errore Allocazione";
        return -1;
    }
    t->dato = dato;

    // caso 1: lista vuota oppure il nuovo nodo va prima della testa
    if (head == NULL ||
        strcmp(dato.data_scadenza, head->dato.data_scadenza) < 0) {
        t->next = head;
        head = t;
        return 0;
    }

    // caso 2: ci si ferma sul nodo che PRECEDE il punto di inserimento
    // (<= : a parita' di data si va dopo quelli gia' presenti)
    NODO *p = head;
    while (p->next != NULL &&
           strcmp(p->next->dato.data_scadenza, dato.data_scadenza) <= 0)
        p = p->next;

    t->next = p->next;
    p->next = t;
    return 0;
}

// true se nella lista c'e' gia' un prestito con quel codice
bool esiste(NODO *lista, char codice[]) {
    for (NODO *p = lista; p != NULL; p = p->next) {
        if (strcmp(p->dato.codice, codice) == 0)
            return true;
    }
    return false;
}

// lista2 per reference: se e' vuota, o se si inserisce prima della
// testa, il puntatore del chiamante deve cambiare
int InserisciPrestitiInCorso(NODO *lista1, NODO *&lista2) {
    int inseriti = 0;

    for (NODO *p = lista1; p != NULL; p = p->next) {
        if (p->dato.stato == 1 && !esiste(lista2, p->dato.codice)) {
            if (ins_ordinato(lista2, p->dato) == -1)
                return -1;
            inseriti++;
        }
    }
    return inseriti;
}

// ---------------------------------------------------------------------
// "Una lista e' vuota, oppure un nodo seguito da
// una lista": se il dato non va qui, va nella lista che segue.
// ---------------------------------------------------------------------
int ins_ordinato_ric(NODO *&head, PRESTITO dato) {
    if (head == NULL ||
        strcmp(dato.data_scadenza, head->dato.data_scadenza) < 0) {
        NODO *t = new NODO;
        if (t == NULL)
            return -1;
        t->dato = dato;
        t->next = head;
        head = t;
        return 0;
    }
    return ins_ordinato_ric(head->next, dato);
}

// ---------------------------------------------------------------------
// Solo per provare in aula (nb. all'esame il main non e' richiesto)
// ---------------------------------------------------------------------
void stampa(NODO *lista) {
    for (NODO *p = lista; p != NULL; p = p->next)
        cout << p->dato.data_scadenza << " " << p->dato.codice
             << " stato " << p->dato.stato << endl;
}

int main() {
    PRESTITO a[] = {
        {"PR00000001", "2026-11-01", "2026-12-01", "LIB0000010", "a@unibg.it", 1},
        {"PR00000002", "2026-11-05", "2026-12-20", "LIB0000011", "b@unibg.it", 1},
        {"PR00000003", "2026-10-01", "2026-11-01", "LIB0000012", "c@unibg.it", 2}, // restituito
        {"PR00000004", "2026-11-20", "2027-01-10", "LIB0000013", "d@unibg.it", 1},
        {"PR00000005", "2026-11-10", "2026-12-10", "LIB0000014", "e@unibg.it", 1}, // gia' in lista2
        {"PR00000006", "2026-11-12", "2026-12-10", "LIB0000015", "f@unibg.it", 1}  // stessa scadenza di 5
    };
    PRESTITO b[] = {
        {"PR00000005", "2026-11-10", "2026-12-10", "LIB0000014", "e@unibg.it", 1},
        {"PR00000009", "2026-11-15", "2026-12-15", "LIB0000020", "g@unibg.it", 1}
    };

    // lista1 NON ordinata (inserimento in testa "a mano")
    NODO *lista1 = NULL;
    for (int i = 5; i >= 0; i--) {
        NODO *t = new NODO;
        t->dato = a[i];
        t->next = lista1;
        lista1 = t;
    }

    NODO *lista2 = NULL;
    ins_ordinato(lista2, b[1]);
    ins_ordinato(lista2, b[0]);

    cout << "lista2 prima:" << endl;
    stampa(lista2);

    int n = InserisciPrestitiInCorso(lista1, lista2);
    cout << endl << "inseriti: " << n << " (atteso 4)" << endl;
    cout << "lista2 dopo (atteso: 1, 5, 6, 9, 2, 4):" << endl;
    stampa(lista2);

    // lista2 vuota + versione ricorsiva
    NODO *lista3 = NULL;
    for (int i = 0; i < 6; i++)
        ins_ordinato_ric(lista3, a[i]);
    cout << endl << "ricorsiva (atteso: 3, 1, 5, 6, 2, 4):" << endl;
    stampa(lista3);

    NODO *vuota = NULL;
    cout << endl << "su lista2 vuota, inseriti: "
         << InserisciPrestitiInCorso(lista1, vuota) << " (atteso 5)" << endl;

    return 0;
}
