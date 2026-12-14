#include <iostream>
using namespace std;

// Maximum number of vertices
#define MAX_V 10

// Maximum number of edges in a simple undirected graph
#define MAX_E 45

// Node structure for the adjacency linked list
class Node
{
public:
    int vertex;     // Stores the adjacent vertex
    int weight;     // Stores the edge weight
    Node* next;     // Points to the next node

    // Constructor to initialize a new node
    Node(int v, int w)
    {
        vertex = v;
        weight = w;
        next = NULL;
    }
};

// Function to insert a node at the end of a linked list
void insertNode(Node*& head, int v, int w)
{
    // Create a new node
    Node* newNode = new Node(v, w);
    // If the linked list is empty
    if (head == NULL)
    {
        head = newNode;
        return;
    }

    // Traverse to the last node
    Node* temp = head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    // Connect the new node at the end
    temp->next = newNode;
}

// Function to display the adjacency matrix
void displayAdjacencyMatrix(int matrix[MAX_V][MAX_V], int n)
{
    cout << "\n========== ADJACENCY MATRIX ==========\n";
    // Display column headings
    cout << "    ";
    for (int i = 0; i < n; i++)
    {
        cout << i << " ";
    }

    cout << endl;

    // Display matrix values
    for (int i = 0; i < n; i++)
    {
        // Display row heading
        cout << i << " : ";
        for (int j = 0; j < n; j++)
        {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
}

// Function to display the incidence matrix
void displayIncidenceMatrix(int matrix[MAX_V][MAX_E],
                            int n, int m)
{
    cout << "\n========== INCIDENCE MATRIX ==========\n";
    // Display edge headings
    cout << "    ";
    for (int j = 0; j < m; j++)
    {
        cout << "E" << j << " ";
    }

    cout << endl;

    // Display matrix values
    for (int i = 0; i < n; i++)
    {
        // Display vertex heading
        cout << i << " : ";
        for (int j = 0; j < m; j++)
        {
            cout << matrix[i][j] << "  ";
        }
        cout << endl;
    }
}

// Function to display the adjacency list
void displayAdjacencyList(Node* adjList[], int n)
{
    cout << "\n========== ADJACENCY LIST ==========\n";
    // Visit every vertex
    for (int i = 0; i < n; i++)
    {
        cout << i << " : ";

        // Start from the head of the linked list
        Node* temp = adjList[i];
        // Traverse the linked list
        while (temp != NULL)
        {
            cout << "(" << temp->vertex
                 << ", W=" << temp->weight << ")";
            cout << " -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
}

// Main function
int main()
{
    int n, m;
    // Declare adjacency matrix
    int adjMatrix[MAX_V][MAX_V];
    // Declare incidence matrix
    int incMatrix[MAX_V][MAX_E];
    // Declare adjacency list
    Node* adjList[MAX_V];
    // Take number of vertices and edges
    cout << "Enter number of vertices: ";
    cin >> n;
    cout << "Enter number of edges: ";
    cin >> m;

    // Validate input limits
    if (n < 1 || n > MAX_V ||
        m < 0 || m > MAX_E)
    {
        cout << "Invalid number of vertices or edges!";
        return 0;
    }

    // Initialize adjacency matrix with 0
    // 0 means no edge exists between two vertices
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            adjMatrix[i][j] = 0;
        }
    }
    // Initialize incidence matrix with 0
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            incMatrix[i][j] = 0;
        }
    }
    // Initialize all adjacency list heads with NULL
    for (int i = 0; i < n; i++)
    {
        adjList[i] = NULL;
    }

    // Take edge information from the user
    cout << "\nEnter edges (source destination weight):\n";

    for (int i = 0; i < m; i++)
    {
        int u, v, w;

        cout << "Edge " << i << ": ";
        cin >> u >> v >> w;
        // Validate vertices and edge weight
        if (u < 0 || u >= n ||
            v < 0 || v >= n ||
            u == v || w <= 0)
        {
            cout << "Invalid edge input!";
            return 0;
        }

        // 1. Construct Adjacency Matrix
        // Since the graph is undirected,
        // update both directions
        adjMatrix[u][v] = w;
        adjMatrix[v][u] = w;

        // 2. Construct Incidence Matrix
        // Each column represents one edge
        // Put 1 at both endpoint vertices
        incMatrix[u][i] = 1;
        incMatrix[v][i] = 1;

        // 3. Construct Adjacency List
        // Insert v in the linked list of u
        insertNode(adjList[u], v, w);

        // Insert u in the linked list of v
        // because the graph is undirected
        insertNode(adjList[v], u, w);
    }

    // Display all three graph representations
    displayAdjacencyMatrix(adjMatrix, n);
    displayIncidenceMatrix(incMatrix, n, m);
    displayAdjacencyList(adjList, n);

    // Free dynamically allocated linked list nodes
    for (int i = 0; i < n; i++)
    {
        Node* temp = adjList[i];

        while (temp != NULL)
        {
            Node* del = temp;
            temp = temp->next;
            delete del;
        }
    }

    return 0;
}