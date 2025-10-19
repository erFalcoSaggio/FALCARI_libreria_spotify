#include <stdio.h>
#include <stdlib.h>
#define MAX 100

struct Canzone {
    char titolo[100];
    char artista[100];
    int minuti;
    int secondi;
};

// INSERISCI CANZONE
void InserisciCanzone(struct Canzone* libreria[], int* numCanzoni) {
    if(*numCanzoni >= MAX) {
        printf("La libreria è piena!\n");
        return;
    }

    // alloc. dinamica
    libreria[*numCanzoni] = (struct Canzone*) malloc(sizeof(struct Canzone));
    if(libreria[*numCanzoni] == NULL) { // vado a controllare se effettivamente quel pezzo di memoria è stato allocato
                                        // se non dovesse essere così risulta == NULL
        printf("Errore di allocazione memoria!\n");
        return;
    }

    // add tit e artista
    printf("Titolo: ");
    scanf(" %[^\n]", libreria[*numCanzoni]->titolo); // legge stringhe con spazi
    printf("Artista: ");
    scanf(" %[^\n]", libreria[*numCanzoni]->artista);

    // add minuti con check (devono per forza essere numeri altrimenti il programma dà problemi inguardabili durante l'esecuzione
    int minuti, secondi;
    int check;
    do {
        printf("Minuti: ");
        check = scanf("%d", &minuti);
        if(check != 1) { // se non è un numero valido == 0 (altrimenti 1: è un bool)
            printf("Inserisci un numero valido!\n");
            while(getchar() != '\n'); // svuota buffer (altrimenti il prossimo scanf sarebbe automaticamente sbagliato)
        }
    } while(check != 1);

    // add secondi con check
    do {
        printf("Secondi: ");
        check = scanf("%d", &secondi);
        if(check != 1) {
            printf("Inserisci un numero valido!\n");
            while(getchar() != '\n'); // svuota buffer
        }
    } while(check != 1);

    // salva nella struct
    libreria[*numCanzoni]->minuti = minuti;
    libreria[*numCanzoni]->secondi = secondi;

    (*numCanzoni)++; // incremento
}



// LIBRERIA
void MostraLibreria(struct Canzone* libreria[], int numCanzoni) {
    if(numCanzoni == 0) {
        printf("La libreria è vuota!\n");
        return;
    }

    printf("\n--- Libreria musicale ---\n");
    for(int i = 0; i < numCanzoni; i++) {           // semplice for che scorre tutto l'array
        printf("%d. %s - %s (%d:%02d)\n", i+1,
               libreria[i]->titolo,
               libreria[i]->artista,
               libreria[i]->minuti,
               libreria[i]->secondi);
    }
    printf("------------------------\n");
}



// MAIN
int main() {
    struct Canzone* libreria[MAX]; // array di puntatori a Canzone
    int numCanzoni = 0;            // numero di canzoni inserite
    int scelta;

    // inizializziamo i puntatori a NULL
    for(int i = 0; i < MAX; i++) {
        libreria[i] = NULL;
    }

    do {
        // menu
        printf("\nMenu:\n");
        printf("1. Aggiungi canzone\n");
        printf("2. Visualizza libreria\n");
        printf("3. Esci\n");
        printf("Scelta: ");
        scanf("%d", &scelta);

        switch(scelta) {
            case 1:
                InserisciCanzone(libreria, &numCanzoni); // passo l'indirizzo di memoria di numCanzoni
                break;
            case 2:
                MostraLibreria(libreria, numCanzoni); // qua invece ho bisogno dell'effettivo valore di numCanzoni
                break;
            case 3:
                printf("Uscita dal programma.\n");
                break;
            default:
                printf("Scelta non valida!\n");
        }
    } while(scelta != 3);

    // pulisci memoria
    for(int i = 0; i < numCanzoni; i++) {
        free(libreria[i]);
    }

    return 0;
}


