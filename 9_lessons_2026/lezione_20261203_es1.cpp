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

