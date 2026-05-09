#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>

const long long INFINITO = 1e18;

// Estrutura para representar o estado na Fila de Prioridade
struct Estado {
    int u;            // Sala atual
    int mascara;      // Máscara de bits dos interruptores
    long long dist;   // Distância acumulada

    // Operador para ordenar a fila de prioridade (menor custo primeiro)
    bool operator>(const Estado& outro) const {
        return dist > outro.dist;
    }
};

struct Aresta {
    int para;
    int peso;
};

struct Pai {
    int u;
    int mascara;
};

int main() {
    int N, M, T;

    if (std::scanf("%d %d %d", &N, &M, &T) == EOF) return 0;

    // Mapeamento de interruptores para índices de bits (0 a T-1)
    std::vector<int> indice_interruptor(N + 1, -1);
    for (int i = 0; i < T; ++i) {
        int s;
        if (std::scanf("%d", &s) == 1) {
            indice_interruptor[s] = i;
        }
    }

    // Grafo representado por lista de adjacência
    std::vector<std::vector<Aresta>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int u, v, c;
        if (std::scanf("%d %d %d", &u, &v, &c) == 3) {
            adj[u].push_back({v, c});
            adj[v].push_back({u, c});
        }
    }

    // Tabela de distâncias: distancias[sala][máscara_de_interruptores]
    int num_mascaras = (1 << T);
    std::vector<std::vector<long long>> distancias(N + 1, std::vector<long long>(num_mascaras, INFINITO));
    
    // Tabela para reconstrução do caminho
    std::vector<std::vector<Pai>> progenitor(N + 1, std::vector<Pai>(num_mascaras, {-1, -1}));

    // Dijkstra com fila de prioridade (PQ)
    std::priority_queue<Estado, std::vector<Estado>, std::greater<Estado>> fila_prioridade;

    // Estado inicial: Sala 1
    int mascara_inicial = 0;
    if (indice_interruptor[1] != -1) {
        mascara_inicial |= (1 << indice_interruptor[1]);
    }
    
    distancias[1][mascara_inicial] = 0;
    fila_prioridade.push({1, mascara_inicial, 0});

    int mascara_objetivo = (1 << T) - 1;

    while (!fila_prioridade.empty()) {
        Estado atual = fila_prioridade.top();
        fila_prioridade.pop();

        int u = atual.u;
        int m = atual.mascara;

        if (atual.dist > distancias[u][m]) continue;

        // Se chegamos na sala final N com todos os interruptores ativados
        if (u == N && m == mascara_objetivo) break;

        for (const auto& aresta : adj[u]) {
            int v = aresta.para;
            int proxima_mascara = m;
            
            // Ativa o bit se a sala de destino for um interruptor
            if (indice_interruptor[v] != -1) {
                proxima_mascara |= (1 << indice_interruptor[v]);
            }

            if (distancias[v][proxima_mascara] > distancias[u][m] + aresta.peso) {
                distancias[v][proxima_mascara] = distancias[u][m] + aresta.peso;
                progenitor[v][proxima_mascara] = {u, m};
                fila_prioridade.push({v, proxima_mascara, distancias[v][proxima_mascara]});
            }
        }
    }

    if (distancias[N][mascara_objetivo] == INFINITO) return 0;

    std::vector<int> caminho;
    int atual_u = N;
    int atual_m = mascara_objetivo;

    while (atual_u != -1) {
        caminho.push_back(atual_u);
        Pai p = progenitor[atual_u][atual_m];
        atual_u = p.u;
        atual_m = p.mascara;
    }

    std::reverse(caminho.begin(), caminho.end());

    // Saída: Custo Total e Quantidade de salas
    std::printf("%lld %d\n", distancias[N][mascara_objetivo], (int)caminho.size());
    
    // Lista de salas visitadas
    for (int i = 0; i < (int)caminho.size(); ++i) {
        std::printf("%d%c", caminho[i], (i == (int)caminho.size() - 1 ? '\n' : ' '));
    }

    return 0;
}