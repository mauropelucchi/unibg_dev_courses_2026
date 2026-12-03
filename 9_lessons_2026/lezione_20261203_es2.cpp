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

