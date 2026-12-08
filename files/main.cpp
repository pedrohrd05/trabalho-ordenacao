// Pedro Henrique Rondon
// Trabalho 3 - Ordenacao - Estruturas de Dados (UNIVALI)

#include <iostream>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <ctime>

#include "insercao_direta.hpp"
#include "selecao_direta.hpp"
#include "bolha.hpp"
#include "shellsort.hpp"
#include "quicksort.hpp"
#include "mergesort.hpp"

using namespace std;

int lerInteiro(char mensagem[], int minimo) {
    int valor;

    cout << mensagem;
    cin >> valor;

    if (!cin) {
        cout << "Digite um numero inteiro.\n";
        return -1;
    }

    if (valor < minimo) {
        cout << "O valor minimo e " << minimo << ".\n";
        return -1;
    }

    return valor;
}

void mostrarTipoVetor(int indice) {
    if (indice == 0) {
        cout << "crescente";
    }
    else if (indice == 1) {
        cout << "decrescente";
    }
    else {
        cout << "aleatorio";
    }
}

void gerarVetores(int vetores[], int m, int n) {
    for (int i = 0; i < n; i++) {
        vetores[i] = rand() % 99 + 1;
    }

    mergeSort(vetores, 0, n - 1);

    for (int i = 0; i < n; i++) {
        vetores[(long long)n + i] = vetores[n - 1 - i];
    }

    for (int v = 2; v < m; v++) {
        long long inicio = v;
        inicio = inicio * n;

        for (int i = 0; i < n; i++) {
            vetores[inicio + i] = vetores[i];
        }

        for (int i = n - 1; i > 0; i--) {
            int j = rand() % (i + 1);

            int auxiliar = vetores[inicio + i];
            vetores[inicio + i] = vetores[inicio + j];
            vetores[inicio + j] = auxiliar;
        }
    }
}

void copiarVetor(int destino[], int origem[], int n) {
    for (int i = 0; i < n; i++) {
        destino[i] = origem[i];
    }
}

void imprimirVetor(int vet[], int n) {
    for (int i = 0; i < n; i++) {
        cout << vet[i] << " ";
    }

    cout << "\n";
}

bool ordenacaoCorreta(int vet[], int original[], int n) {
    long long somaVet = 0;
    long long somaOriginal = 0;

    for (int i = 0; i < n; i++) {
        somaVet += vet[i];
        somaOriginal += original[i];

        if (i > 0 && vet[i - 1] > vet[i]) {
            return false;
        }
    }

    return somaVet == somaOriginal;
}

void executarAlgoritmo(int id, int vet[], int n) {
    switch (id) {
        case 0:
            insercaoDireta(vet, n);
            break;

        case 1:
            selecaoDireta(vet, n);
            break;

        case 2:
            bolha(vet, n);
            break;

        case 3:
            shellSort(vet, n);
            break;

        case 4:
            quickSort(vet, 0, n - 1);
            break;

        case 5:
            mergeSort(vet, 0, n - 1);
            break;
    }
}

void liberar(int originais[], int copia[], double medias[]) {
    delete[] originais;
    delete[] copia;
    delete[] medias;
}

int main() {
    cout << fixed << setprecision(3);

    char nomes[6][20] = {
        "Insercao direta",
        "Selecao direta",
        "Bolha",
        "Shellsort",
        "Quicksort",
        "Mergesort"
    };

    int numAlg = 6;

    char mensagemM[] = "Quantidade de vetores M (minimo 2): ";
    char mensagemN[] = "Tamanho de cada vetor N (minimo 1): ";
    char mensagemX[] = "Execucoes de cada metodo por vetor X (minimo 1): ";

    cout << "=== Trabalho 3 - Ordenacao ===\n";
    cout << "Vetor 1 = crescente, vetor 2 = decrescente, demais = aleatorios.\n";
    cout << "Todos usam os mesmos valores sorteados de 1 a 99.\n";

    int M = lerInteiro(mensagemM, 2);
    if (M < 0) {
        return 1;
    }

    int N = lerInteiro(mensagemN, 1);
    if (N < 0) {
        return 1;
    }

    int X = lerInteiro(mensagemX, 1);
    if (X < 0) {
        return 1;
    }

    srand((unsigned int)
        chrono::steady_clock::now().time_since_epoch().count());

    long long total = M;
    total = total * N;

    int* originais = new int[total];
    int* copia = new int[N];

    long long totalMedias = numAlg;
    totalMedias = totalMedias * M;

    double* medias = new double[totalMedias];

    gerarVetores(originais, M, N);

    if (N <= 20) {
        cout << "\nVetores gerados:\n";

        for (int v = 0; v < M; v++) {
            long long inicioVetor = v;
            inicioVetor = inicioVetor * N;

            cout << "Vetor " << v + 1 << " (";
            mostrarTipoVetor(v);
            cout << "): ";

            imprimirVetor(&originais[inicioVetor], N);
        }
    }

    int erros = 0;

    for (int a = 0; a < numAlg; a++) {
        if (a > 0) {
            int continuar = 0;

            do {
                cout << "\nDigite 1 para executar o proximo metodo: ";
                cin >> continuar;

                if (!cin) {
                    cout << "Digite um numero inteiro.\n";
                    liberar(originais, copia, medias);
                    return 1;
                }
            } while (continuar != 1);
        }

        long long inicioMedias = a;
        inicioMedias = inicioMedias * M;

        cout << "\n===== " << nomes[a] << " =====\n";

        for (int v = 0; v < M; v++) {
            long long inicioVetor = v;
            inicioVetor = inicioVetor * N;

            double somaTempos = 0;

            for (int x = 0; x < X; x++) {
                copiarVetor(copia, &originais[inicioVetor], N);

                chrono::system_clock::time_point horarioInicio =
                    chrono::system_clock::now();

                chrono::steady_clock::time_point inicio =
                    chrono::steady_clock::now();

                executarAlgoritmo(a, copia, N);

                chrono::steady_clock::time_point fim =
                    chrono::steady_clock::now();

                chrono::system_clock::time_point horarioFim =
                    chrono::system_clock::now();

                chrono::duration<double, micro> duracao = fim - inicio;

                double tempo = duracao.count();
                somaTempos += tempo;

                time_t inicioRelogio =
                    chrono::system_clock::to_time_t(horarioInicio);

                time_t fimRelogio =
                    chrono::system_clock::to_time_t(horarioFim);

                bool ok = ordenacaoCorreta(
                    copia, &originais[inicioVetor], N
                );

                if (!ok) {
                    erros++;
                }

                cout << "\n" << nomes[a]
                     << " | vetor " << v + 1 << " (";
                mostrarTipoVetor(v);

                cout << ") | execucao " << x + 1 << "/" << X << "\n";

                cout << "Horario inicial: "
                     << put_time(localtime(&inicioRelogio), "%H:%M:%S")
                     << "\n";

                cout << "Horario final:   "
                     << put_time(localtime(&fimRelogio), "%H:%M:%S")
                     << "\n";

                cout << "Tempo de execucao: " << tempo << " us | ";

                if (ok) {
                    cout << "Ordem e soma OK\n";
                }
                else {
                    cout << "ERRO NA ORDENACAO\n";
                }
            }

            medias[inicioMedias + v] = somaTempos / X;

            cout << "Media de " << nomes[a]
                 << " no vetor " << v + 1 << ": "
                 << medias[inicioMedias + v] << " us\n";
        }
    }

    cout << "\n=========== RESUMO ===========\n";
    cout << "Tempos em microssegundos.\n";
    cout << "Media do vetor = soma dos X tempos / X.\n";
    cout << "Media geral = soma das M medias / M.\n";

    for (int a = 0; a < numAlg; a++) {
        long long inicioMedias = a;
        inicioMedias = inicioMedias * M;

        int iMaior = 0;
        int iMenor = 0;
        double somaMedias = 0;

        for (int v = 0; v < M; v++) {
            if (medias[inicioMedias + v] >
                medias[inicioMedias + iMaior]) {
                iMaior = v;
            }

            if (medias[inicioMedias + v] <
                medias[inicioMedias + iMenor]) {
                iMenor = v;
            }

            somaMedias += medias[inicioMedias + v];
        }

        double mediaGeral = somaMedias / M;

        cout << "\n" << nomes[a] << ":\n";

        cout << "Vetor mais demorado: " << iMaior + 1 << " (";
        mostrarTipoVetor(iMaior);
        cout << "), media "
             << medias[inicioMedias + iMaior] << " us\n";

        cout << "Vetor menos demorado: " << iMenor + 1 << " (";
        mostrarTipoVetor(iMenor);
        cout << "), media "
             << medias[inicioMedias + iMenor] << " us\n";

        cout << "Media geral: " << mediaGeral << " us\n";
    }

    if (erros == 0) {
        cout << "\nNenhum erro detectado na verificacao de ordem e soma.\n";
    }
    else {
        cout << "\nOrdenacoes com erro: " << erros << "\n";
    }

    liberar(originais, copia, medias);

    return 0;
}