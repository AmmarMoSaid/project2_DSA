#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX = 26;  // max vertices [a->z]
const int INF = 1e9; // infinity

class GraphNode
{
public:
    int neighbour_idx;
    int weight;
    GraphNode* next; // next neighbour

    GraphNode(int v, int w) : neighbour_idx(v), weight(w), next(nullptr) {}
};

template <typename T>
class DirectedGraph
{
private:
    GraphNode* adj[MAX]; // array of adjacency-list heads
    bool exists[MAX];    // true if this vertex is in the graph
    int numVertices;     // num of vertices exist

    // ── helpers funcs
    int toIndex(T ch) const { return (int)(ch - 'a'); }
    T toChar(int i) const { return (T)('a' + i); }
    void addEdge(T src, T dst, int weight)
    {
        int s = toIndex(src);
        int d = toIndex(dst);

        if (!exists[s])
        {
            exists[s] = true;
            numVertices++;
        }
        if (!exists[d])
        {
            exists[d] = true;
            numVertices++;
        }

        // !!prepend not append
        GraphNode* n = new GraphNode(d, weight);
        n->next = adj[s];
        adj[s] = n;
    }

public:
    // ── constructor & destructor
    DirectedGraph() : numVertices(0)
    {
        for (int i = 0; i < MAX; i++)
        {
            adj[i] = nullptr;
            exists[i] = false;
        }
    }
    ~DirectedGraph()
    {
        for (int i = 0; i < MAX; i++)
        {
            GraphNode* cur = adj[i];
            while (cur)
            {
                GraphNode* tmp = cur;
                cur = cur->next;
                delete tmp;
            }
        }
    }

    // ── read the graph from a file
    T loadFromFile(const string& filename)
    {
        ifstream file(filename);
        if (!file.is_open())
        {
            cout << "Error: cannot open '" << filename << "'\n";
            exit(1);
        }

        int V, E;
        file >> V >> E;

        for (int i = 0; i < E; i++)
        {
            char src, dst;
            int w;
            file >> src >> dst >> w;
            addEdge((T)src, (T)dst, w);
        }

        char startVertex;
        file >> startVertex; // start g

        file.close();
        return (T)startVertex;
    }

    // ── Dijkstra's algorithm
    void dijkstra(T startChar, int dist[], int prev[])
    {
        int start = toIndex(startChar);
        bool visited[MAX];

        for (int i = 0; i < MAX; i++)
        {
            dist[i] = INF;
            prev[i] = -1;
            visited[i] = false;
        }
        dist[start] = 0;
        prev[start] = start; // src -> to itself

        for (int iter = 0; iter < numVertices; iter++)
        {

            int u = -1;
            for (int i = 0; i < MAX; i++)
            {
                if (exists[i] && !visited[i])
                {
                    if (u == -1 || dist[i] < dist[u])
                        u = i;
                }
            }

            if (u == -1 || dist[u] == INF)
                break;

            visited[u] = true;

            GraphNode* cur = adj[u];
            while (cur)
            {
                int v = cur->neighbour_idx;
                int newDist = dist[u] + cur->weight;

                if (!visited[v] && newDist < dist[v])
                {
                    dist[v] = newDist;
                    prev[v] = u;
                }
                cur = cur->next;
            }
        }
    }

    // ── Print result table
    void displayTable(T startChar, int dist[], int prev[])
    {
        cout << "\nNode\tCost\tPrevious\n";
        for (int i = 0; i < MAX; i++)
        {
            if (!exists[i])
                continue;

            cout << toChar(i) << "\t";
            if (dist[i] == INF)
                cout << "INF\t";
            else
                cout << dist[i] << "\t";
            if (prev[i] == -1)
                cout << "-";
            else
                cout << toChar(prev[i]);
            cout << "\n";
        }
    }

    // ── Print shortest path from src to one destination
    void shortestPath(T startChar, T endChar, int dist[], int prev[])
    {
        int s = toIndex(startChar);
        int e = toIndex(endChar);

        cout << "Shortest Distance = "
            << (dist[e] == INF ? -1 : dist[e]) << "\n";
        cout << "Path from " << startChar << " to " << endChar << ": ";

        if (dist[e] == INF)
        {
            cout << "unreachable\n";
            return;
        }

        // Trace backwards through prev[] and store in array
        int path[MAX], len = 0, cur = e;
        while (cur != s)
        {
            path[len++] = cur;
            cur = prev[cur];
        }
        path[len++] = s;

        // Print in forward order
        for (int i = len - 1; i >= 0; i--)
        {
            cout << toChar(path[i]);
            if (i > 0)
                cout << " -> ";
        }
        cout << "\n";
    }

    // ── Handle output
    void standardOutput(T startChar, T destChar)
    {
        int dist[MAX], prev[MAX];
        dijkstra(startChar, dist, prev);
        displayTable(startChar, dist, prev);
        shortestPath(startChar, destChar, dist, prev);
    }
};

//int main()
//{
//    DirectedGraph<char> myGraph;
//
//    char src = myGraph.loadFromFile("graph.txt");
//    char dist = 'c';
//
//    myGraph.standardOutput(src, dist);
//    return 0;
//}
