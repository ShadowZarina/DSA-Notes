// Credits to Adrian Zander Cauguiran

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define INF 9999

typedef struct {
    int **adj;
    int vertices;
} Graph;

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

void initGraph (Graph *graph, int vertices)
{
    graph->adj = malloc(sizeof(int*) * vertices);
    for(int i = 0; i < vertices; ++i)
    {
        graph->adj[i] = malloc(vertices * sizeof(int));
    }
    
    for(int i = 0; i < vertices; ++i)
    {
        for(int j = 0; j < vertices; j++)
        {
            graph->adj[i][j] = INF;
            if(i == j)
                graph->adj[i][j] = 0;
        }
    }
    graph->vertices = vertices;
}

void insertE (Graph *graph, int src, int dest, int weight)
{
    if(src >= 0 && src < graph->vertices && dest >= 0 && dest < graph->vertices)
    {
        graph->adj[src][dest] = weight;
        graph->adj[dest][src] = weight;
    }
}

void insertE2(Graph *graph, int src, int dest, int weight)
{
    if(src >= 0 && src < graph->vertices && dest >= 0 && dest < graph->vertices)
    {
        graph->adj[src][dest] = weight;
    }
}

void deleteE (Graph *graph, int src, int dest)
{
    if(src >= 0 && src < graph->vertices && dest >= 0 && dest < graph->vertices)
    {
        graph->adj[src][dest] = INF;
        graph->adj[dest][src] = INF;
    }
}

bool member(Graph *graph, int src, int dest)
{
    if(src >= 0 && src < graph->vertices && dest >= 0 && dest < graph->vertices)
        return graph->adj[src][dest] == 1; // if weighted != 0
    return false;
}

int getDegree(Graph *graph, int vertex)
{
    int degree = 0;
    if(vertex >= 0 && vertex < graph->vertices)
    {
        for(int i = 0; i < graph->vertices; ++i)
        {
            if(graph->adj[vertex][i] == 1) degree++;
        }
    }
    return degree;
}

// DFS

void DFS (Graph *graph, int startVertex)
{
    if(startVertex < 0 || startVertex >= graph->vertices) return;
    bool *visited = calloc(graph->vertices, sizeof(bool));
    int stack[graph->vertices];
    int top = -1;
    stack[++top] = startVertex;
    
    while(top != -1)
    {
        int curr = stack[top--]; 
        if(!visited[curr]) 
        {
            printf("%d ", curr);
            visited[curr] = true;
        }
        
        for(int i = graph->vertices - 1; i >= 0; --i)
        {
            if(graph->adj[curr][i] == 1 && !visited[i])
            {
                stack[++top] = i;
            }
        }
    }
    free(visited);
    printf("\n");
}

// BFS
void BFS (Graph *graph, int startVertex)
{
    if(startVertex < 0 || startVertex >= graph->vertices) return;
    bool *visited = calloc(graph->vertices, sizeof(bool));
    int queue[graph->vertices];
    int front = 0, rear = 0;
    queue[rear++] = startVertex;
    visited[startVertex] = true;
    
    while(front < rear)
    {
        int curr = queue[front++]; 
        printf("%d ", curr);
        
        for(int i = 0; i < graph->vertices; ++i)
        {
            if(graph->adj[curr][i] == 1 && !visited[i])
            {
                queue[rear++] = i;
                visited[i] = true;
            }
        }
    }
    free(visited);
    printf("\n");
}

void printGraph(Graph graph)
{
    for(int i = 0; i < graph.vertices; ++i)
    {
        for(int j = 0; j < graph.vertices; ++j)
        {
            printf("%d ", graph.adj[i][j]);
        }
        printf("\n");
    }
}

void Dijkstra (Graph *graph, int src, int dest)
{
    int n = graph->vertices;
    bool visited[n];
    int pred[n];
    int dist[n];
    
    for(int i = 0; i < n; ++i)
    {
        visited[i] = false;
        pred[i] = -1;
        dist[i] = INF;
    }
    
    dist[src] = 0;
    
    for(int i = 0; i < n; ++i) // realistically n - 1
    {
        int smallest = -1; // smallest index
        for(int j = 0; j < n; ++j)
        {
            if(!visited[j] && dist[j] < INF && (smallest == -1 || dist[j] < dist[smallest]))
                smallest = j;
        }
        
        if(smallest == -1) break;
        visited[smallest] = true;
        
        for(int k = 0; k < n; k++)
        {
            int w = graph->adj[smallest][k];
            if(!visited[k] && w != INF && smallest != k && dist[smallest] + w < dist[k])
            {
                dist[k] = dist[smallest] + w;
                pred[k] = smallest;
            }
        }
    }
    
    if(dist[dest] == INF) return; // no path exists to destination
    
    int i = dest;
    while(i != -1)
    {
        printf("%d ", i);
        i = pred[i];
    }
    printf("\n");
}

void Prims(Graph *graph, int src)
{
    int n = graph->vertices;
    bool visited[n];
    int parent[n];
    int key[n];
    
    for(int i = 0; i < n; ++i)
    {
        visited[i] = false;
        parent[i] = -1;
        key[i] = INF;
    }
    
    key[src] = 0;
    
    for(int i = 0; i < n; ++i) // realistically n - 1
    {
        int smallest = -1; // smallest index
        for(int j = 0; j < n; ++j)
        {
            if(!visited[j] && key[j] < INF && (smallest == -1 || key[j] < key[smallest]))
                smallest = j;
        }
        
        if(smallest == -1) break;
        visited[smallest] = true;
        
        for(int k = 0; k < n; k++)
        {
            int w = graph->adj[smallest][k];
            if(!visited[k] && w != INF && smallest != k && w < key[k])
            {
                key[k] = w;
                parent[k] = smallest;
            }
        }
    }
    
    for(int i = 0; i < n; ++i)
    {
        if(i != src && parent[i] == -1)
        {
            return;
        }
    }
    
    int sum = 0;
    for(int i = 0; i < n; ++i)
    {
        if(i == src) continue;
        printf("%d -> %d = %d\n", parent[i], i, key[i]);
        sum += key[i];
    }
    
    printf("Total weight: %d\n", sum);
}

void floydWarshall (Graph *graph)
{
    int n = graph->vertices;
    
    int dist[n][n];
    
    for(int i = 0; i < n; ++i)
    {
        for(int j = 0; j < n; ++j)
        {
            dist[i][j] = graph->adj[i][j];
        }
    }
    
    for(int k = 0; k < n; ++k)
    {
        for(int from = 0; from < n; ++from) // from
        {
            for(int to = 0; to < n; ++to) // to
            {
                if(dist[from][k] != INF && dist[k][to] != INF && dist[from][k] + dist[k][to] < dist[from][to])
                {
                    dist[from][to] = dist[from][k] + dist[k][to]; 
                }
            }
        }
    }
    
    for(int i = 0; i < n; ++i)
    {
        for(int j = 0; j < n; ++j)
        {
            if(dist[i][j] >= INF)
                printf("INF ");
            else
                printf("%d ", dist[i][j]);
        }
        printf("\n");
    }
}

void Kruskal (Graph *graph)
{
    int n = graph->vertices;
    
    Edge allEdges[n * (n - 1) / 2];
    int allEdgeCount = 0;
    
    // Collect all Edges
    for(int i = 0; i < n; ++i)
    {
        for(int j = i + 1; j < n; ++j)
        {
            if(graph->adj[i][j] != INF)
            {
                allEdges[allEdgeCount].from = i;
                allEdges[allEdgeCount].to = j;
                allEdges[allEdgeCount++].weight = graph->adj[i][j];
            }
        }
    }
    
    // sort
    for(int i = 0; i < allEdgeCount - 1; ++i)
    {
        for(int j = 0; j < allEdgeCount - i - 1; ++j)
        {
            if(allEdges[j].weight > allEdges[j + 1].weight)
            {
                Edge temp = allEdges[j];
                allEdges[j] = allEdges[j + 1];
                allEdges[j + 1] = temp;
            }
        }
    }
    
    // leader array
    int leader[n];
    for(int i = 0; i < n; ++i)
    {
        leader[i] = i;
    }
    
    Edge chosen[n - 1];
    int chosenEdgeCount = 0;
    int total = 0;
    
    // go to each edge and combine different sets
    for(int i = 0; i < allEdgeCount && chosenEdgeCount < n - 1; ++i)
    {
        // follow leaders until we reach a vertex that is its own leader
        int leaderFrom = allEdges[i].from;
        
        while(leader[leaderFrom] != leaderFrom)
            leaderFrom = leader[leaderFrom];
        
        int leaderTo = allEdges[i].to;
        
        while(leader[leaderTo] != leaderTo)
        {
            leaderTo = leader[leaderTo];
        }
        
        
        //merge the diff groups
        if(leaderFrom != leaderTo)
        {
            leader[leaderFrom] = leaderTo;
            chosen[chosenEdgeCount++] = allEdges[i];
        }
        
        total += allEdges[i].weight;
    }

    // check if connected
    
    if(chosenEdgeCount < n - 1) return;
    
    for(int i = 0; i < chosenEdgeCount; i++)
    {
        printf("%d -> %d = %d\n", chosen[i].from, chosen[i].to, chosen[i].weight);
    }
    
    printf("Total weight: %d\n", total);
}

int main () {
    Graph graph;
    initGraph(&graph, 6);
    insertE(&graph, 0, 1, 7);
    insertE(&graph, 0, 2, 3);
    insertE(&graph, 1, 2, 2);
    insertE(&graph, 1, 3, 4);
    insertE(&graph, 2, 3, 8);
    insertE(&graph, 3, 4, 1);
    insertE(&graph, 2, 4, 6);
    insertE(&graph, 4, 5, 5);
    insertE(&graph, 3, 5, 9);
    Dijkstra(&graph, 0, 5);
    Prims(&graph, 0);
    
    Graph graph2;
    initGraph(&graph2, 4);
    insertE2(&graph2, 0, 1, 3);
    insertE2(&graph2, 0, 3, 7);
    insertE2(&graph2, 1, 0, 8);
    insertE2(&graph2, 3, 0, 2);
    insertE2(&graph2, 1, 2, 2);
    insertE2(&graph2, 2, 3, 1);
    insertE2(&graph2, 2, 0, 5);
    floydWarshall(&graph2);
    
    
    Kruskal(&graph);
}
