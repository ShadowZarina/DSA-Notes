// Credits to Adrian Zander Cauguiran

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct node {
    int to;
    int weight;
    struct node *next;
} Node;

typedef struct {
    int vertices;
    Node **list;
} Graph;

#define INF 9999

int getDegree(Graph *graph, int v);
void insertSorted(Node **head, int dest, int weight);

void initGraph (Graph *graph, int vertices)
{
    graph->list = calloc(vertices, sizeof(Node*));
    graph->vertices = vertices;
}


void insertEdge (Graph *graph, int src, int dest, int weight)
{
    // undirected graph
    insertSorted(&graph->list[src], dest, weight);
    insertSorted(&graph->list[dest], src, weight);
}


void insertSorted(Node **head, int dest, int weight)
{
    Node *newNode = malloc(sizeof(Node));
    newNode->weight = weight;
    newNode->to = dest;
    if(!*head || (*head)->to >= dest)
    {
        newNode->next = *head;
        *head = newNode;
        return;
    }
    
    Node *trav = *head;
    for(trav; trav->next && trav->next->to < dest; trav = trav->next){}
    newNode->next = trav->next;
    trav->next = newNode;
}

bool member(Graph *graph, int src, int dest)
{
    int n = graph->vertices;
    if(src >= 0 && src < n && dest >= 0 && dest < n)
    {
        Node *trav;
        for(trav = graph->list[src]; trav; trav = trav->next)
        {
            if(trav->to == dest)
            {
                return true;
            }
        }
    }
    return false;
}

void DFS (Graph *graph, int src)
{
    int n = graph->vertices;
    bool visited[n];
    int stack[n * n];
    int top = -1;
    
    for(int i = 0; i < n; ++i)
    {
        visited[i] = false;
        stack[i] = 0;
    }
    
    stack[++top] = src;
    
    while(top != -1)
    {
        int curr = stack[top--];
        if(!visited[curr])
        {
            printf("%d ", curr);
            visited[curr] = true;
        }
        
        Node *trav;
        int arr[getDegree(graph, curr) + 1];
        int arrSize = 0;
        for(trav = graph->list[curr]; trav; trav = trav->next)
        {
            arr[arrSize++] = trav->to;
            for(int i = arrSize - 1; i >= 0; --i)
            {
                if(!visited[arr[i]])
                    stack[++top] = arr[i];
            }
        }
    }
    printf("\n");
}

void BFS (Graph *graph, int src)
{
    int n = graph->vertices;
    bool visited[n];
    int queue[n];
    int front = 0, rear = 0;
    for(int i = 0; i < n; ++i)
    {
        visited[i] = false;
        queue[i] = 0;
    }
    queue[rear++] = src;
    visited[src] = true;
    
    while(front < rear)
    {
        int curr = queue[front++];
        printf("%d ", curr);
        
        Node *trav;
        for(trav = graph->list[curr]; trav; trav = trav->next)
        {
            if(!visited[trav->to])
            {
                visited[trav->to] = true;
                queue[rear++] = trav->to;
            }
        }
    }
    printf("\n");
}

int getDegree(Graph *graph, int v)
{
    int degree = 0;
    Node *trav;
    for(trav = graph->list[v]; trav; trav = trav->next)
    {
        degree++;
    }
    return degree;
}

void printGraph (Graph *graph)
{
    int n = graph->vertices;
    for(int i = 0; i < n; ++i)
    {
        printf("%d ", i);
        Node *trav;
        for(trav = graph->list[i]; trav; trav = trav->next)
        {
            printf("%d(%d) ", trav->to, trav->weight);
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
    
    for(int i = 0; i < n; ++i)
    {
        int smallest = -1;
        for(int j = 0; j < n; ++j)
        {
            if(!visited[j] && dist[j] < INF && (smallest == -1 || dist[j] < dist[smallest]))
            {
                smallest = j;
            }
        }
        
        if(smallest == -1) break;
        visited[smallest] = true;
        
        Node *trav;
        for(trav = graph->list[smallest]; trav; trav = trav->next)
        {
            int w = trav->weight;
            int k = trav->to;
            if(!visited[k] && dist[smallest] + w < dist[k])
            {
                dist[k] = dist[smallest] + w;
                pred[k] = smallest;
            }
        }
    }
    
    if(dist[dest] == INF) return; // no path to dest

    int i = dest;
    while(i != -1)
    {
        printf("%d ", i);
        i = pred[i];
    }
    printf("\n");
}



int main () 
{
    Graph graph;
    initGraph(&graph, 6);
    insertEdge(&graph, 0, 1, 7);
    insertEdge(&graph, 0, 2, 3);
    insertEdge(&graph, 1, 2, 2);
    insertEdge(&graph, 1, 3, 4);
    insertEdge(&graph, 2, 3, 8);
    insertEdge(&graph, 3, 4, 1);
    insertEdge(&graph, 2, 4, 6);
    insertEdge(&graph, 4, 5, 5);
    insertEdge(&graph, 3, 5, 9);
    DFS(&graph, 0);
    BFS(&graph, 0);
    printGraph(&graph);
    Dijkstra(&graph, 0, 5);
}
