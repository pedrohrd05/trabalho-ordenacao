

#ifndef INSERCAO_DIRETA_HPP
#define INSERCAO_DIRETA_HPP

void insercaoDireta(int vet[], int tam) {
    for (int j = 1; j <= tam - 1; j++) {
        int chave = vet[j];
        int i = j - 1;
        while (i >= 0 && vet[i] > chave) {
            vet[i + 1] = vet[i];   
            i--;
        }
        vet[i + 1] = chave;
    }
}

#endif
