#include "Graph.h"

Graph::Graph(int V)
{
    this->V = V;
    l = new list<pair<int, int>>[V];
}

void Graph::addEdges(int u, int v, int weight)
{
    if (u < 0 || u >= V || v < 0 || v >= V)
    {
        cout << "Invalid Vertex\n";
        return;
    }

    l[u].push_back({ v, weight });
    l[v].push_back({ u, weight });
}

void Graph::ShowAdjList()
{
    for (int i = 0; i < V; i++)
    {
        cout << i << ": ";

        for (pair<int, int> neighbour : l[i])
        {
            cout << "(" << neighbour.first << ", "
                << neighbour.second << ") ";
        }

        cout << endl;
    }
}

void Graph::bfs()
{
    queue<int> Q;
    vector<bool> visit(V, false);

    Q.push(0);
    visit[0] = true;

    while (Q.size() > 0)
    {
        int u = Q.front();
        Q.pop();

        cout << u << " ";

        for (pair<int, int> neighbour : l[u])
        {
            int v = neighbour.first;

            if (!visit[v])
            {
                visit[v] = true;
                Q.push(v);
            }
        }
    }

    cout << endl;
}

void Graph::dfs()
{
    stack<int> s;
    vector<bool> vis(V, false);

    s.push(0);

    while (!s.empty())
    {
        int u = s.top();
        s.pop();

        if (!vis[u])
        {
            cout << u << " ";
            vis[u] = true;

            for (pair<int, int> neighbour : l[u])
            {
                int v = neighbour.first;

                if (!vis[v])
                {
                    s.push(v);
                }
            }
        }
    }
}

bool Graph::Cycle()
{
    queue<pair<int, int>> Q;
    vector<bool> visit(V, false);

    Q.push({ 0, -1 });
    visit[0] = true;

    while (Q.size() > 0)
    {
        int u = Q.front().first;
        int parent = Q.front().second;
        Q.pop();

        cout << u << " ";

        for (pair<int, int> neighbour : l[u])
        {
            int v = neighbour.first;

            if (!visit[v])
            {
                visit[v] = true;
                Q.push({ v, u });
            }
            else if (v != parent)
            {
                return true;
            }
        }
    }

    return false;
}

Graph::~Graph()
{
    delete[] l;
}
