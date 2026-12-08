

#ifndef BOLHA_HPP
#define BOLHA_HPP

void bolha(int vet[], int tam) {
    bool troca = true;
    int lim = tam - 1;
    int k = 0;

    while (troca) {
        troca = false;
        for (int i = 0; i <= lim - 1; i++) {
            if (vet[i] > vet[i + 1]) {
                int temp = vet[i];
                vet[i] = vet[i + 1];
                vet[i + 1] = temp;
                k = i;
                troca = true;
            }
        }
        lim = k;
    }
}

#endif
