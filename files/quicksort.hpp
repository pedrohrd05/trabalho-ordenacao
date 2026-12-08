
#ifndef QUICKSORT_HPP
#define QUICKSORT_HPP

void quickSort(int v[], int esq, int dir) {
    int i = esq;
    int j = dir;
    int x = v[(i + j) / 2];
    int aux;

    do {
        while (x > v[i]) {
            i++;
        }
        while (x < v[j]) {
            j--;
        }
        if (i <= j) {
            aux = v[i];
            v[i] = v[j];
            v[j] = aux;
            i++;
            j--;
        }
    } while (i <= j);

    if (esq < j) {
        quickSort(v, esq, j);
    }
    if (dir > i) {
        quickSort(v, i, dir);
    }
}

#endif
