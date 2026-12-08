

#ifndef MERGESORT_HPP
#define MERGESORT_HPP


void mesclar(int v[], int comeco, int meio, int fim) {
    int com1 = comeco;
    int com2 = meio + 1;
    int tam = fim - comeco + 1;
    int comAux = 0;
    int* vetAux = new int[tam];     

    while (com1 <= meio && com2 <= fim) {
        if (v[com1] < v[com2]) {
            vetAux[comAux] = v[com1];
            com1++;
        } else {
            vetAux[comAux] = v[com2];
            com2++;
        }
        comAux++;
    }
    while (com1 <= meio) {          
        vetAux[comAux] = v[com1];
        comAux++;
        com1++;
    }
    while (com2 <= fim) {          
        vetAux[comAux] = v[com2];
        comAux++;
        com2++;
    }
    for (comAux = comeco; comAux <= fim; comAux++) {
        v[comAux] = vetAux[comAux - comeco];
    }

    delete[] vetAux;
}

void mergeSort(int v[], int comeco, int fim) {
    if (comeco == fim) {
        return;
    }
    int meio = (comeco + fim) / 2;
    mergeSort(v, comeco, meio);
    mergeSort(v, meio + 1, fim);
    mesclar(v, comeco, meio, fim);
}

#endif
