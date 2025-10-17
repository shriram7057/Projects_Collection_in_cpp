/*
Project: Graph Algorithms Library (BFS, Dijkstra)
Language: C++17
Concepts: adjacency list, priority_queue, BFS, Dijkstra

Description:
- Build undirected weighted graph interactively
- Run BFS or Dijkstra from chosen source
- Prints distances and traversal order

Compile:
    g++ -std=c++17 graph_algos.cpp -o graph_algos

Run:
    ./graph_algos
*/

#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <string>
using namespace std;

struct Edge
{
    int to;
    int w;
};
using Graph = vector<vector<Edge>>;

void addEdge(Graph &g, int u, int v, int w)
{
    if ((size_t)max(u, v) >= g.size())
        g.resize(max(u, v) + 1);
    g[u].push_back({v, w});
    g[v].push_back({u, w});
}

void bfs(const Graph &g, int s)
{
    vector<int> vis(g.size(), 0);
    queue<int> q;
    q.push(s);
    vis[s] = 1;
    cout << "BFS order: ";
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        cout << u << " ";
        for (auto &e : g[u])
            if (!vis[e.to])
            {
                vis[e.to] = 1;
                q.push(e.to);
            }
    }
    cout << "\n";
}

void dijkstra(const Graph &g, int src)
{
    int n = g.size();
    const int INF = numeric_limits<int>::max();
    vector<int> dist(n, INF);
    using P = pair<int, int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty())
    {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u])
            continue;
        for (auto &e : g[u])
        {
            if (dist[e.to] > d + e.w)
            {
                dist[e.to] = d + e.w;
                pq.push({dist[e.to], e.to});
            }
        }
    }
    cout << "Distances from " << src << ":\n";
    for (int i = 0; i < n; i++)
        cout << i << " : " << (dist[i] == INF ? -1 : dist[i]) << "\n";
}

int main()
{
    cout << "=== Graph Algorithms Interactive ===\n";
    Graph g;
    while (true)
    {
        cout << "\n1. Add edge (u v w)\n2. BFS from node\n3. Dijkstra from node\n4. Exit\nChoice: ";
        int ch;
        if (!(cin >> ch))
            break;
        if (ch == 1)
        {
            int u, v, w;
            cin >> u >> v >> w;
            addEdge(g, u, v, w);
            cout << "Edge added.\n";
        }
        else if (ch == 2)
        {
            int s;
            cout << "Source node: ";
            cin >> s;
            bfs(g, s);
        }
        else if (ch == 3)
        {
            int s;
            cout << "Source node: ";
            cin >> s;
            dijkstra(g, s);
        }
        else
            break;
    }
    cout << "Goodbye.\n";
    return 0;
}
