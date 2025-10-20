#include <stdio.h>
#include <stdlib.h>

float calcolaMedia(int *voti, int numeroVoti) {
    if (numeroVoti == 0) return 0;
    int somma = 0;
    for (int i = 0; i < numeroVoti; i++) {
        somma += voti[i];
    }
    return (float)somma / numeroVoti;
}


int main(void) {
    int *voti = NULL;
    char *presenze = NULL;
    int numeroVoti = 0;
    int numeroGiorni = 0;
    int assenzeConsecutive = 0;
    int totaleAssenze = 0;

    while (1) {
        int presente;
        printf("Lo studente è presente oggi? (1=SI, 0=NO, numero negativo=terminare): ");
        scanf("%d", &presente);

        if (presente < 0) break;

        numeroGiorni++;
        presenze = realloc(presenze, numeroGiorni * sizeof(char));


        if (presente == 1) {
            presenze[numeroGiorni - 1] = 'P'; //devo andare nella prima posizione dell'array
            assenzeConsecutive = 0;

            int ciSonoVoti;
            printf("Ci sono voti da inserire? (1=SI, 0=NO): ");
            scanf("%d", &ciSonoVoti);

            if (ciSonoVoti == 1) {
                int voto;
                printf("Inserisci il voto: ");
                scanf("%d", &voto);

                numeroVoti++;
                voti = realloc(voti, numeroVoti * sizeof(int));

                voti[numeroVoti - 1] = voto;
            }

        } else {
            presenze[numeroGiorni - 1] = 'A';
            assenzeConsecutive++;
            totaleAssenze++;

            if (assenzeConsecutive == 5) {
                printf("⚠️  Alert! 5 assenze consecutive!\n");
            }
        }
    }
    printf("Presenze e Assenze: ");
    for (int i = 0; i < numeroGiorni; i++) {
        printf("%c ", presenze[i]);
    }

    printf("\nVoti: ");
    for (int i = 0; i < numeroVoti; i++) {
        printf("%d ", voti[i]);
    }

    float media = calcolaMedia(voti, numeroVoti);
    printf("\nMedia voti: %.2f\n", media);

    float percentualeAssenze = 0;
    if (numeroGiorni > 0)
        percentualeAssenze = totaleAssenze / numeroGiorni * 100;

    if (media > 6 && percentualeAssenze < 20)
        printf("Studente promosso!\n");
    else
        printf("Studente non promosso.\n");

    free(voti);
    free(presenze);

    return 0;
}