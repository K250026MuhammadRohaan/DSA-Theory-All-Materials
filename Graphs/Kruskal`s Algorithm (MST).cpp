#include <iostream>
using namespace std;

#define MAX 10

int findParent(int parent[], int v)
{
    while (parent[v] != v)
    {
        v = parent[v];
    }
    return v;
}

int main()
{
    int n;
    int graph[MAX][MAX];

    int edgeU[MAX * MAX];
    int edgeV[MAX * MAX];
    int edgeW[MAX * MAX];

    int parent[MAX];
    int edgeCount = 0;

    cout << "Enter number of vertices: ";
    cin >> n;
    cout << "Enter adjacency matrix (0 for no edge):\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> graph[i][j];
        }
    }

    // Initialize parent array
    for (int i = 0; i < n; i++)
    {
        parent[i] = i;
    }

    // Extract edges from adjacency matrix
    // j = i + 1 avoids duplicate edges
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (graph[i][j] != 0)
            {
                edgeU[edgeCount] = i;
                edgeV[edgeCount] = j;
                edgeW[edgeCount] = graph[i][j];
                edgeCount++;
            }
        }
    }

    // Sort edges in ascending order
    // Using Bubble Sort
    for (int i = 0; i < edgeCount - 1; i++)
    {
        for (int j = 0; j < edgeCount - i - 1; j++)
        {
            if (edgeW[j] > edgeW[j + 1])
            {
                // Swap weights
                int temp = edgeW[j];
                edgeW[j] = edgeW[j + 1];
                edgeW[j + 1] = temp;

                // Swap starting vertices
                temp = edgeU[j];
                edgeU[j] = edgeU[j + 1];
                edgeU[j + 1] = temp;

                // Swap ending vertices
                temp = edgeV[j];
                edgeV[j] = edgeV[j + 1];
                edgeV[j + 1] = temp;
            }
        }
    }

    int totalCost = 0;
    int selectedEdges = 0;
    cout << "\nEdges in Minimum Spanning Tree:\n";

    // Kruskal's Algorithm
    for (int i = 0; i < edgeCount; i++)
    {
        int u = edgeU[i];
        int v = edgeV[i];
        int w = edgeW[i];

        int parentU = findParent(parent, u);
        int parentV = findParent(parent, v);

        // Check for cycle
        if (parentU != parentV)
        {
            cout << u << " - " << v
                 << " : " << w << endl;

            totalCost += w;
            selectedEdges++;

            // Merge both sets
            parent[parentU] = parentV;
        }

        // MST requires exactly V-1 edges
        if (selectedEdges == n - 1)
        {
            break;
        }
    }

    if (selectedEdges != n - 1)
    {
        cout << "\nMST does not exist. Graph is disconnected.";
    }
    else
    {
        cout << "\nTotal MST Cost = " << totalCost;
    }

    return 0;
}

