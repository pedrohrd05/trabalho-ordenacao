

#ifndef SELECAO_DIRETA_HPP
#define SELECAO_DIRETA_HPP

void selecaoDireta(int vet[], int tam) {
    for (int i = 0; i <= tam - 2; i++) {
        int posMenor = i;
        for (int j = i + 1; j <= tam - 1; j++) {
            if (vet[j] < vet[posMenor]) {
                posMenor = j;
            }
        }
        int temp = vet[i];
        vet[i] = vet[posMenor];
        vet[posMenor] = temp;
    }
}

#endif
