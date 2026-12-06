
#include <iostream>
using namespace std;

int graph[10][10], n;
bool visited[10];

void DFS(int v)
{
    visited[v] = true;
    cout << v << " ";

    for (int i = 0; i < n; i++)
    {
        if (graph[v][i] != 0 && !visited[i])
            DFS(i);
    }
}

void BFS(int start)
{
    int q[10], front = 0, rear = 0;
    bool seen[10] = {false};

    q[rear++] = start;
    seen[start] = true;

    while (front < rear)
    {
        int v = q[front++];
        cout << v << " ";

        for (int i = 0; i < n; i++)
        {
            if (graph[v][i] != 0 && !seen[i])
            {
                q[rear++] = i;
                seen[i] = true;
            }
        }
    }
}

void dijkstra(int start)
{
    int dist[10];
    bool done[10] = {false};

    for (int i = 0; i < n; i++)
        dist[i] = 99999;

    dist[start] = 0;

    for (int i = 0; i < n; i++)
    {
        int u = -1;

        for (int j = 0; j < n; j++)
        {
            if (!done[j] && (u == -1 || dist[j] < dist[u]))
                u = j;
        }

        if (u == -1 || dist[u] == 99999)
            break;

        done[u] = true;

        for (int v = 0; v < n; v++)
        {
            if (graph[u][v] > 0 && !done[v] &&
                dist[u] + graph[u][v] < dist[v])
            {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    cout << "\nShortest Delivery Distances:\n";

    for (int i = 0; i < n; i++)
    {
        if (dist[i] == 99999)
            cout << i << " : Not Reachable\n";
        else
            cout << i << " : " << dist[i] << endl;
    }
}

void prim()
{
    int key[10];
    bool mst[10] = {false};
    int total = 0;

    for (int i = 0; i < n; i++)
        key[i] = 99999;

    key[0] = 0;

    for (int i = 0; i < n; i++)
    {
        int u = -1;

        for (int j = 0; j < n; j++)
        {
            if (!mst[j] && (u == -1 || key[j] < key[u]))
                u = j;
        }

        if (u == -1 || key[u] == 99999)
        {
            cout << "\nAll locations are not connected!";
            return;
        }

        mst[u] = true;
        total += key[u];

        for (int v = 0; v < n; v++)
        {
            if (graph[u][v] > 0 && !mst[v] &&
                graph[u][v] < key[v])
            {
                key[v] = graph[u][v];
            }
        }
    }

    cout << "\nMinimum Transportation Cost: " << total;
}

int main()
{
    int edges, u, v, w, start;

    cout << "Enter number of delivery locations: ";
    cin >> n;

    cout << "Enter number of roads: ";
    cin >> edges;

    for (int i = 0; i < edges; i++)
    {
        cout << "Enter two locations and distance: ";
        cin >> u >> v >> w;

        graph[u][v] = w;
        graph[v][u] = w;
    }

    cout << "Enter starting location: ";
    cin >> start;

    cout << "\nDFS Traversal: ";

    for (int i = 0; i < n; i++)
        visited[i] = false;

    DFS(start);

    cout << "\nBFS Traversal: ";
    BFS(start);

    dijkstra(start);

    prim();

    return 0;
}
