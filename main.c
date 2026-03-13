#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define V 5 // Numero de vertices (pontos de interesse)

// Estrutura para armazenar as distancias e facilitar a ordenacao
typedef struct {
    int id_destino;
    int distancia;
} Rota;

// Funcao auxiliar para trocar duas rotas de posicao
void trocar(Rota* a, Rota* b) {
    Rota t = *a;
    *a = *b;
    *b = t;
}

// Logica de particao do algoritmo QuickSort
int particionar(Rota arr[], int baixo, int alto) {
    int pivo = arr[alto].distancia;
    int i = (baixo - 1);

    for (int j = baixo; j <= alto - 1; j++) {
        if (arr[j].distancia < pivo) {
            i++;
            trocar(&arr[i], &arr[j]);
        }
    }
    trocar(&arr[i + 1], &arr[alto]);
    return (i + 1);
}

// Algoritmo QuickSort para ordenar as rotas pela menor distancia
void quickSort(Rota arr[], int baixo, int alto) {
    if (baixo < alto) {
        int pi = particionar(arr, baixo, alto);
        quickSort(arr, baixo, pi - 1);
        quickSort(arr, pi + 1, alto);
    }
}

// Funcao para encontrar o vertice com a menor distancia
int distanciaMinima(int dist[], int sptSet[]) {
    int min = INT_MAX, min_index = -1;

    for (int v = 0; v < V; v++) {
        if (sptSet[v] == 0 && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }

    return min_index;
}

// Algoritmo de Dijkstra para encontrar o menor percurso em um grafo
void dijkstra(int grafo[V][V], int origem) {
    int dist[V];
    int sptSet[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        sptSet[i] = 0;
    }

    dist[origem] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = distanciaMinima(dist, sptSet);
        if (u == -1) {
            break;
        }
        sptSet[u] = 1;

        for (int v = 0; v < V; v++) {
            if (!sptSet[v] && grafo[u][v] && dist[u] != INT_MAX
                && dist[u] + grafo[u][v] < dist[v]) {
                dist[v] = dist[u] + grafo[u][v];
            }
        }
    }

    // Armazenando o resultado do Dijkstra para ser ordenado
    Rota rotas[V];
    for (int i = 0; i < V; i++) {
        rotas[i].id_destino = i;
        rotas[i].distancia = dist[i];
    }

    // Chamada do algoritmo QuickSort exigido no escopo da ordenacao
    quickSort(rotas, 0, V - 1);

    // Impressao limpa dos resultados processados
    printf("\n--- Rotas a partir do Ponto %d ---\n", origem);
    printf("Destinos ordenados pelo menor percurso:\n\n");
    printf("Ponto \t Custo/Distancia\n");
    printf("------------------------\n");

    for (int i = 0; i < V; i++) {
        if (rotas[i].distancia == INT_MAX) {
            printf("%d \t Inacessivel\n", rotas[i].id_destino);
        } else {
            printf("%d \t %d\n", rotas[i].id_destino, rotas[i].distancia);
        }
    }
    printf("\n");
}

int main() {
    // Grafo simulando um mapa urbano (Matriz de Adjacencia com pesos)
    int mapaUrbano[V][V] = {
        { 0, 15, 0, 40, 0 },
        { 15, 0, 25, 0, 0 },
        { 0, 25, 0, 10, 35 },
        { 40, 0, 10, 0, 50 },
        { 0, 0, 35, 50, 0 }
    };

    printf("========================================\n");
    printf(" SISTEMA DE ROTAS URBANAS (GRAFOS)\n");
    printf("========================================\n");

    // Testa a busca de caminhos a partir do vertice 0
    dijkstra(mapaUrbano, 0);

    return 0;
}
