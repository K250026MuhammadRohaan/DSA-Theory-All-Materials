#include <iostream>
using namespace std;

#define MAX 10
#define INF 99999

int main()
{
    int n;
    int graph[MAX][MAX];
    int key[MAX];
    int parent[MAX];
    bool visited[MAX];

    cout << "Enter number of vertices: ";
    cin >> n;
    cout << "Enter adjacency matrix (0 for no edge):\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> graph[i][j];
            if (graph[i][j] == 0)
                graph[i][j] = INF;
        }
    }

    // Initialize arrays
    for (int i = 0; i < n; i++)
    {
        key[i] = INF;
        parent[i] = -1;
        visited[i] = false;
    }

    // Start from vertex 0
    key[0] = 0;
    int totalCost = 0;

    // Prim's Algorithm
    for (int count = 0; count < n; count++)
    {
        int min = INF;
        int u = -1;

        // Find minimum key vertex
        for (int i = 0; i < n; i++)
        {
            if (visited[i] == false && key[i] < min)
            {
                min = key[i];
                u = i;
            }
        }

        // Check disconnected graph
        if (u == -1)
        {
            cout << "\nMST does not exist.";
            return 0;
        }

        // Include vertex in MST
        visited[u] = true;

        // Update adjacent vertices
        for (int v = 0; v < n; v++)
        {
            if (graph[u][v] != INF &&
                visited[v] == false &&
                graph[u][v] < key[v])
            {
                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    // Display MST
    cout << "\nEdges in Minimum Spanning Tree:\n";

    for (int i = 1; i < n; i++)
    {
        cout << parent[i] << " - " << i
             << " : " << graph[i][parent[i]] << endl;
        totalCost += graph[i][parent[i]];
    }

    cout << "\nTotal MST Cost = " << totalCost;

    return 0;
}

