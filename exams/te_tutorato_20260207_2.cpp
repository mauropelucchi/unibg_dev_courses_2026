#include <iostream>
#include <cstring>
#include <cstdlib>  // atoi buffer
using namespace std;
struct VERBALE  {
	char codice_verbale[16];
	char data_emissione[11];     //aaaa-mm-gg
	char data_appelo[11];  
	char data_superamento[11];   
	char codice_insegnemento[11];
	char nome_docente[51];
	char matricola_studente[8];
	int voto;     // 31=30 lode
};
 
struct NODO{
	VERBALE info;
	NODO *next;
};
 
int cerca_insegnamento(char codice_insegnamento,
                       char *insegnamenti[], int size){
	for(int i=0; i < size; i++){
		if(strcmp(codice_insegnamento, insegnamenti[i])==0) return i;
	}
	return -1;
}
 
bool isAnno2025(char data[]){
	if(data[0]=='2'
       && data[1]=='0'
       && data[2] == '2'
       && data[3]=='5') return true;	
}
 
void CalcolaConteggi(NODO *lista, char *insegnamenti[], int conteggi[],
                     float medie[],
		             int somme[],
		             int size, bool init) {
	NODO *p = lista;
	if (init == true) {
		for(int i = 0; i < size; i++) {
			conteggi[i] = 0;
			somme[i] = 0;
			medie[i] = -1.0;
		}
	}
 
	while (p != NULL) {
		if(isAnno2025(p->info.data_appello)) {
			int pos = cerca_insegnamento(p->info.codice_insegnamento,
					             insegnamenti, size);
			if (pos >= 0) {
				conteggi[pos]++;
				somme[pos] = somme[pos] + p->info.voto;
			}
		}
		p = p->next;
	}
 
	for(int i = 0; i < size; i++) {
		if (conteggi[i] > 0) {
			medie[i] = somme[i] / (float) conteggi[i];
		}
	}
 
}
 
int CalcolaIsBest(int conteggi[], float medie[], int size, char *insegnamenti[]) {
	int max_pos = -1; // -1 = errore
	int max_conteggio = 0;
	float max_media = -1.0;
	for (int i = 0; i < size; i++) { // [0, 7, 7, 0]
		if (conteggi[i] > 0) {
			bool aggiorna_max = false;
			if (conteggi[i] > max_conteggio) {
				aggiorna_max = true;
			} else if (conteggi[i] == max_conteggio && medie[i] > max_media) {
				aggiorna_max = true;
			} else if (conteggi[i] == max_conteggio && medie[i] == max_media) {
				if(strcmp(insegnamenti[i], insegnamenti[max_pos]) < 0) {
					aggiorna_max = true;
				}
			}
			if (aggiorna_max) {
				max_pos = i;
				max_conteggio = conteggi[i];
				max_media = medie[i];
			}
		}
	}
	return max_pos;
}
 
int ins_testa(NODO * &head, VERBALE info) {
    NODO *t = new NODO;
    if (t == NULL) {
        cout << "Errore Allocazione";
        return -1;
    }
    t->info= info;
    t->next = head;
    head = t;
    return 0;
}
 
int CopiaVerbaliSelezionati(NODO *lista, char *insBest, float media, NODO *&listaOut) {
	NODO *p = lista;
 
	while (p != NULL) {
		if(isAnno2025(p->info.data_appello) &&
		   strcmp(p->info.codice_insegnamento, insBest) == 0 &&
                   p->info.voto > media)
			if(ins_testa(listaOut, p->info) == -1) {
				return -1;
			}
		p = p->next;
	}
 
	return 0;
}
 
 
NODO *CopiaVerbaliDifficili(NODO *lista1,
                          NODO *lista2, char *insegnamenti[], int size) {
	if (size < 0) {
		return NULL;
	}
	NODO *listaOut = NULL;
	int conteggi[size];
	int somme[size];
	float medie[size];
	CalcolaConteggi(lista1, insegnamenti, conteggi, medie, somme, size, true);
	CalcolaConteggi(lista2, insegnamenti, conteggi, medie, somme, size, false);
	int best_pos = CalcolaIsBest(conteggi, medie, size, insegnamenti);
	if (best_pos == -1) {
		return NULL;
	}
	if (CopiaVerbaliSelezionati(lista1, insegnamenti[best_pos],
                                    medie[best_pos], listaOut) == -1) {
		return NULL;
	}
	return listaOut;
}