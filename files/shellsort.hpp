

#ifndef SHELLSORT_HPP
#define SHELLSORT_HPP


void shellSegmento(int vet[], int inicio, int inc, int tam) {
    for (int i = inicio + inc; i <= tam - 1; i += inc) {
        int j = inicio;
        bool achei = false;

        
        while (j < i && !achei) {
            if (vet[i] < vet[j]) {
                achei = true;
            } else {
                j += inc;
            }
        }

        if (achei) {
            int chave = vet[i];
            int k = i - inc;
            while (k > j - inc) {     
                vet[k + inc] = vet[k];
                k -= inc;
            }
            vet[j] = chave;
        }
    }
}

void shellSort(int vet[], int tam) {
    
    int np = 0;
    int pot = 2;
    while (pot <= tam / 2) {
        np++;
        pot = pot * 2;
    }

    for (int i = np; i >= 0; i--) {
        int inc = 1;                      
        for (int c = 0; c < i; c++) {
            inc = inc * 2;
        }
        
        for (int j = 0; j <= inc - 1; j++) {
            shellSegmento(vet, j, inc, tam);
        }
    }
}

#endif
