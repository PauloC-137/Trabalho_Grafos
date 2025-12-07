#include <bits/stdc++.h>
using namespace std;
const long long INF = (1LL<<60);

struct FloydWarshall {
    int n;
    vector<vector<long long>> dist;
    vector<vector<int>> nxt; // for path reconstruction

    FloydWarshall(int n=0) { init(n); }

    void init(int n_) {
        n = n_;
        dist.assign(n, vector<long long>(n, INF));
        nxt.assign(n, vector<int>(n, -1));
        for (int i = 0; i < n; ++i) {
            dist[i][i] = 0;
            nxt[i][i] = i;
        }
    }

    // add directed edge u->v with weight w (0-indexed)
    void add_edge(int u, int v, long long w) {
        if (w < dist[u][v]) {
            dist[u][v] = w;
            nxt[u][v] = v;
        }
    }

    // run Floyd-Warshall and fill dist and nxt
    void run() {
        for (int k = 0; k < n; ++k) {
            for (int i = 0; i < n; ++i) {
                if (dist[i][k] == INF) continue;
                for (int j = 0; j < n; ++j) {
                    if (dist[k][j] == INF) continue;
                    long long nd = dist[i][k] + dist[k][j];
                    if (nd < dist[i][j]) {
                        dist[i][j] = nd;
                        nxt[i][j] = nxt[i][k]; // next on path i->...->j goes through k
                    }
                }
            }
        }
    }

    // reconstruct path from u to v (0-indexed). empty vector means no path.
    vector<int> path(int u, int v) {
        if (u < 0 || u >= n || v < 0 || v >= n) return {};
        if (nxt[u][v] == -1) return {};
        vector<int> route;
        int cur = u;
        route.push_back(cur);
        while (cur != v) {
            cur = nxt[cur][v];
            // safety to avoid infinite loop (shouldn't happen if nxt correct)
            if (cur == -1) return {};
            route.push_back(cur);
            if ((int)route.size() > n+5) return {}; 
        }
        return route;
    }

    bool has_negative_cycle() {
        for (int i = 0; i < n; ++i) if (dist[i][i] < 0) return true;
        return false;
    }
};

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Input format:
    // n m
    // m lines: u v w  (nodes 1..n or 0..n-1, we detect and convert)
    // If a filename is passed as first argument, read from it; otherwise stdin.
    istream* pin = &cin;
    ifstream fin;
    if (argc >= 2) {
        fin.open(argv[1]);
        if (!fin) {
            cerr << "Erro ao abrir arquivo: " << argv[1] << "\n";
            return 1;
        }
        pin = &fin;
    }

    int n, m;
    if (!(*pin >> n >> m)) {
        cerr << "Formato de entrada inválido. Esperado: n m\\n seguido de m linhas 'u v w'.\\n";
        return 1;
    }

    FloydWarshall fw(n);
    bool any_one_indexed = false;
    vector<tuple<int,int,long long>> edges;
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        (*pin) >> u >> v >> w;
        edges.emplace_back(u, v, w);
        if (u >= 1 && u <= n && v >= 1 && v <= n) any_one_indexed = true;
    }

    // If the input looks 1-indexed, convert to 0-indexed
    for (auto &e : edges) {
        int u, v; long long w;
        tie(u, v, w) = e;
        if (any_one_indexed) { u--; v--; }
        if (u < 0 || u >= n || v < 0 || v >= n) {
            cerr << "Aresta com vértice fora do intervalo: " << u << " -> " << v << "\n";
            return 1;
        }
        fw.add_edge(u, v, w);
    }

    fw.run();

    // Output distance matrix
    cout << "Matriz de distâncias (INF = sem caminho):\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (fw.dist[i][j] >= INF/4) cout << "INF";
            else cout << fw.dist[i][j];
            if (j+1 < n) cout << " ";
        }
        cout << "\n";
    }

    // Negative cycle check
    if (fw.has_negative_cycle()) {
        cout << "\nAVISO: Existe ciclo de peso negativo no grafo (dist[i][i] < 0 para algum i).\n";
    } else {
        cout << "\nNenhum ciclo de peso negativo detectado.\n";
    }

    // Example: print a path for each pair that has one (optional)
    cout << "\nExemplo de caminhos reconstruídos (mostra um por linha):\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            auto p = fw.path(i, j);
            if (!p.empty()) {
                cout << (i+1) << " -> " << (j+1) << ": ";
                for (size_t k = 0; k < p.size(); ++k) {
                    cout << (p[k]+1);
                    if (k+1 < p.size()) cout << " ";
                }
                cout << "\n";
            }
        }
    }

    return 0;
}
