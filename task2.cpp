#include <iostream>
using namespace std;

class Node {
public:
    int vertex;
    Node* next;

    Node(int v) {
        vertex = v;
        next = NULL;
    }
};

class Graph {
public:
    int V;
    Node** adj;

    Graph(int vertices) {
        V = vertices;
        adj = new Node*[V];
        for (int i = 0; i < V; i++) {
            adj[i] = NULL;
        }
    }
    void addEdge(int u, int v) {
        Node* newNode1 = new Node(v);
        newNode1->next = adj[u];
        adj[u] = newNode1;

        Node* newNode2 = new Node(u);
        newNode2->next = adj[v];
        adj[v] = newNode2;
    }

    // Adjacency list display karna
    void printAdjList() {
        cout << "\nAdjacency List:\n";
        for (int i = 0; i < V; i++) {
            cout << i << " -> ";
            Node* temp = adj[i];
            while (temp != NULL) {
                cout << temp->vertex;
                if (temp->next != NULL) {
                    cout << " -> ";
                }
                temp = temp->next;
            }
            cout << endl;
        }
    }

    void BFS(int start) {
        bool* visited = new bool[V];
        for (int i = 0; i < V; i++) {
            visited[i] = false;
        }

        int* queue = new int[V];
        int front = 0, rear = 0;

        visited[start] = true;
        queue[rear++] = start;

        cout << "BFS Order: ";
        while (front < rear) {
            int curr = queue[front++];
            cout << curr << " ";

            Node* temp = adj[curr];
            while (temp != NULL) {
                int neighbor = temp->vertex;
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    queue[rear++] = neighbor;
                }
                temp = temp->next;
            }
        }
        cout << endl;

        delete[] visited;
        delete[] queue;
    }
    void dfsHelper(int curr, bool visited[]) {
        visited[curr] = true;
        cout << curr << " ";

        Node* temp = adj[curr];
        while (temp != NULL) {
            int neighbor = temp->vertex;
            if (!visited[neighbor]) {
                dfsHelper(neighbor, visited);
            }
            temp = temp->next;
        }
    }

    void DFS(int start) {
        bool* visited = new bool[V];
        for (int i = 0; i < V; i++) {
            visited[i] = false;
        }

        cout << "DFS Order: ";
        dfsHelper(start, visited);
        cout << endl;

        delete[] visited;
    }
 
    bool hasCycleDFS(int curr, bool visited[], int parent) {
        visited[curr] = true;

        Node* temp = adj[curr];
        while (temp != NULL) {
            int neighbor = temp->vertex;

            if (!visited[neighbor]) {
                if (hasCycleDFS(neighbor, visited, curr)) {
                    return true;
                }
            } else if (neighbor != parent) {
                // Visited neighbor jo parent nahi hai -> cycle mil gayi
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    bool checkCycle() {
        bool* visited = new bool[V];
        for (int i = 0; i < V; i++) {
            visited[i] = false;
        }

        // Disconnected components ke liye bhi loop chalaya hai
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                if (hasCycleDFS(i, visited, -1)) {
                    delete[] visited;
                    return true;
                }
            }
        }

        delete[] visited;
        return false;
    }
};

int main() {
    int N, E;
    cout << "Enter number of vertices (N): ";
    cin >> N;
    cout << "Enter number of edges (E): ";
    cin >> E;

    Graph g(N);

    cout << "Enter " << E << " edges (u v):" << endl;
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        if (u >= 0 && u < N && v >= 0 && v < N) {
            g.addEdge(u, v);
        } else {
            cout << "Invalid edge! Vertices must be between 0 and " << N - 1 << endl;
        }
    }

    g.printAdjList();

    int start;
    cout << "\nEnter starting vertex (0 to " << N - 1 << "): ";
    cin >> start;

    if (start < 0 || start >= N) {
        cout << "Invalid starting vertex!" << endl;
        return 1;
    }

    cout << endl;
    g.BFS(start);
    g.DFS(start);

    cout << endl;
    if (g.checkCycle()) {
        cout << "Cycle Detected in Graph" << endl;
    } else {
        cout << "No Cycle Found in Graph" << endl;
    }

    return 0;
}