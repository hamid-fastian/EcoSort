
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

    if (weight < 0)
    {
        cout << "Negative weight is not allowed\n";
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

    for (int i = 0; i < V; i++)
    {
        if (!visit[i])
        {
            Q.push(i);
            visit[i] = true;

            while (!Q.empty())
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
        }
    }

    cout << endl;
}

void Graph::dfs()
{
    stack<int> s;
    vector<bool> vis(V, false);

    for (int i = 0; i < V; i++)
    {
        if (!vis[i])
        {
            s.push(i);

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
    }

    cout << endl;
}

bool Graph::Cycle()
{
    queue<pair<int, int>> Q;
    vector<bool> visit(V, false);

    for (int i = 0; i < V; i++)
    {
        if (!visit[i])
        {
            Q.push({ i, -1 });
            visit[i] = true;

            while (!Q.empty())
            {
                int u = Q.front().first;
                int parent = Q.front().second;
                Q.pop();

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
        }
    }

    return false;
}

vector<int> Graph::dijkstra(int src)
{
    if (src < 0 || src >= V)
    {
        cout << "Invalid Source\n";
        return {};
    }

    vector<int> dist(V, INT_MAX);
    vector<bool> visited(V, false);

    int E = 0;

    for (int i = 0; i < V; i++)
    {
        E += l[i].size();
    }

    E /= 2;

    PriorityQueue pq(2 * E + 1);

    dist[src] = 0;
    pq.insert(src, 0);

    while (!pq.isEmpty())
    {
        int u = pq.deleteHighest();

        if (visited[u])
        {
            continue;
        }

        visited[u] = true;

        for (pair<int, int> neighbour : l[u])
        {
            int v = neighbour.first;
            int wt = neighbour.second;

            if (!visited[v] && dist[u] != INT_MAX &&
                dist[u] + wt < dist[v])
            {
                dist[v] = dist[u] + wt;
                pq.insert(v, dist[v]);
            }
        }
    }

    return dist;
}

// Find shortest route between two vertices
vector<int> Graph::shortestPath(int src, int dest)
{
    if (src < 0 || src >= V || dest < 0 || dest >= V)
    {
        cout << "Invalid Source or Destination\n";
        return {};
    }

    vector<int> dist(V, INT_MAX);
    vector<int> parent(V, -1);
    vector<bool> visited(V, false);

    int E = 0;

    for (int i = 0; i < V; i++)
    {
        E += l[i].size();
    }

    E /= 2;

    PriorityQueue pq(2 * E + 1);

    dist[src] = 0;
    pq.insert(src, 0);

    while (!pq.isEmpty())
    {
        int u = pq.deleteHighest();

        if (visited[u])
        {
            continue;
        }

        visited[u] = true;

        for (pair<int, int> neighbour : l[u])
        {
            int v = neighbour.first;
            int wt = neighbour.second;

            if (!visited[v] && dist[u] != INT_MAX &&
                dist[u] + wt < dist[v])
            {
                dist[v] = dist[u] + wt;
                parent[v] = u;

                pq.insert(v, dist[v]);
            }
        }
    }

    // Destination cannot be reached
    if (dist[dest] == INT_MAX)
    {
        return {};
    }

    // Reconstruct path using parent array
    vector<int> path;

    int current = dest;

    while (current != -1)
    {
        path.push_back(current);
        current = parent[current];
    }

    // Reverse path manually
    int start = 0;
    int end = path.size() - 1;

    while (start < end)
    {
        int temp = path[start];
        path[start] = path[end];
        path[end] = temp;

        start++;
        end--;
    }

    return path;
}

Graph::~Graph()
{
    delete[] l;
}

PriorityQueue::PriorityQueue(int size)
{
    capacity = size;
    values = new int[capacity];
    priorities = new int[capacity];
    count = 0;
}

bool PriorityQueue::isEmpty()
{
    return count == 0;
}

bool PriorityQueue::isFull()
{
    return count == capacity;
}

void PriorityQueue::insert(int value, int priority)
{
    if (isFull())
    {
        cout << "Overflow!" << endl;
        return;
    }

    values[count] = value;
    priorities[count] = priority;
    count++;
}

int PriorityQueue::deleteHighest()
{
    if (isEmpty())
    {
        cout << "Queue is Empty\tCannot Delete any thing";
        return -1;
    }

    int highestpriorty = 0;

    for (int i = 1; i < count; i++)
    {
        if (priorities[i] < priorities[highestpriorty])
        {
            highestpriorty = i;
        }
    }

    int val = values[highestpriorty];

    for (int i = highestpriorty; i < count - 1; i++)
    {
        values[i] = values[i + 1];
        priorities[i] = priorities[i + 1];
    }

    count--;
    return val;
}

PriorityQueue::~PriorityQueue()
{
    delete[] values;
    delete[] priorities;
}
