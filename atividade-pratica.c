#include <stdio.h>
#include <time.h>

#define MAX 10000

//BUBBLE SORT
double bubbleSort(int arr[], int n, long long *comparacoes, long long *movimentacoes) {
    int i, j, temp, trocou;
    clock_t inicio, fim;

    *comparacoes = 0;
    *movimentacoes = 0;

    inicio = clock();

    for (i = 0; i < n - 1; i++) {
        trocou = 0;

        for (j = 0; j < n - 1; j++) {
            (*comparacoes)++;
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                (*movimentacoes)++; // 1 por troca 
                trocou = 1;
            }
        }

        if (trocou == 0) break;
    }

    fim = clock();
    return (double)(fim - inicio) * 1000.0 / CLOCKS_PER_SEC;
}

//SELECTION SORT
double selectionSort(int arr[], int n, long long *comparacoes, long long *movimentacoes) {
    int i, j, minIndex, temp;
    clock_t inicio, fim;

    *comparacoes = 0;
    *movimentacoes = 0;

    inicio = clock();

    for (i = 0; i < n - 1; i++) {
        minIndex = i;

        for (j = i + 1; j < n; j++) {
            (*comparacoes)++;
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            temp = arr[minIndex];
            arr[minIndex] = arr[i];
            arr[i] = temp;
            (*movimentacoes)++; // 1 por troca
        }
    }

    fim = clock();
    return (double)(fim - inicio) * 1000.0 / CLOCKS_PER_SEC;
}

// AUXILIARES 
void preencherDecrescente(int v[], int n) {
    int i;
    for (i = 0; i < n; i++) v[i] = n - i;
}

void copiarVetor(int destino[], int origem[], int n) {
    int i;
    for (i = 0; i < n; i++) destino[i] = origem[i];
}

// MAIN
int main() {
    int tamanhos[3] = {100, 1000, 10000};
    int base[MAX];
    int v[MAX];

    int t, n;
    long long comp, mov;
    double tempo;

    printf("Algoritmo\tTamanho\tTempo (ms)\tComparacoes\tMovimentacoes\n");

    // PRIMEIRO: Bubble Sort (100, 1000, 10000) 
    for (t = 0; t < 3; t++) {
        n = tamanhos[t];

        preencherDecrescente(base, n);
        copiarVetor(v, base, n);

        tempo = bubbleSort(v, n, &comp, &mov);

        printf("Bubble Sort\t%d\t%.3f\t\t%lld\t\t%lld\n", n, tempo, comp, mov);
    }

    // DEPOIS: Selection Sort (100, 1000, 10000) 
    for (t = 0; t < 3; t++) {
        n = tamanhos[t];

        preencherDecrescente(base, n);
        copiarVetor(v, base, n);

        tempo = selectionSort(v, n, &comp, &mov);

        printf("Selection Sort\t%d\t%.3f\t\t%lld\t\t%lld\n", n, tempo, comp, mov);
    }

    return 0;
}

