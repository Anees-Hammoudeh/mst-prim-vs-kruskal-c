// name : Anis DarHammouda ID:1230834 Sec: 3 DR.Radi
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_CITIES 200
#define MAX_EDGES 1000
#define NAME_LENGTH 50
#define INF 999999

double timePrim = -1, timeKruskal = -1; // global variables for time and cost of both algorithims
int costPrim = -1, costKruskal = -1;


typedef struct node* Node;
struct node {   // the general node for the graph
    int city; // destination
    int weight;
    Node next;
};

struct edge {  // for kruskal
    int src,des,weight;
};
typedef struct edge Edge;


struct graph {
    int numCities;
    int numEdges;
    char cities[MAX_CITIES][NAME_LENGTH];
    Node adjList[MAX_CITIES]; // prim
    Edge edgeList[MAX_EDGES]; // kruskal
};
typedef struct graph* Graph;

typedef struct {
    int data[MAX_CITIES];  // Holds city indices
    int pos[MAX_CITIES];   // Position of city in heap
    int key[MAX_CITIES];   // Distance from source
    int size;              // Current heap size
} Heap;

Graph createGraph();
int findCity(Graph G, char* name);
int insertCity(Graph G,char* name);
void freeGraph(Graph G);
void mergeSort(Edge arr[], int left, int right);
void merge(Edge arr[], int left, int mid, int right);
void decreaseKey(Heap* h, int city, int newKey);
int extractMin(Heap* h);
void heapifyUp(Heap* h, int i);
void heapifyDown(Heap* h, int i);
void swap(Heap* h, int i, int j);
void initHeap(Heap* h, int numCities, int src);

void applyPrim(Graph G,int src);
int findRoot(int parent[],int u);
void applyKruskal(Graph G);
void unionSet(int parent[],int u, int v);
void makeSet(int parent[],int n);
void compareAlgorithms(Graph G);
void viewMenu();
void LoadCities(Graph G);


int main(void) {
    int ch;
    Graph G = createGraph();
    do {
        viewMenu();
        scanf("%d",&ch);
        switch (ch) {
            case 1:
                LoadCities(G);
                break;
            case 2:
                if (G->numCities == 0) {
                    printf("There is no cities loaded yet");
                    break;
                }
                printf("Enter the name of source city");
                char srcName[NAME_LENGTH];
                scanf("%s",srcName);
                int src = findCity(G,srcName);
                if (src == -1) {
                    printf("City not found!\n");
                    break;
                }
                applyPrim(G,src);
                break;
            case 3:
                if (G->numCities == 0) {
                    printf("There is no cities loaded yet");
                    break;
                }
                applyKruskal(G);
                break;
            case 4:
                if (G->numCities == 0) {
                    printf("There is no cities loaded yet");
                    break;
                }
                compareAlgorithms(G);
                break;
            case 5:
                printf("Good Bye!!");
                freeGraph(G);
                exit(0);
            default:
                printf("invalid choice");
        }
    }while (ch != 5);

    return 0;
}

void viewMenu() {
    printf("==================|Main Menu|==================\n");
    printf("1. Load cities\n");
    printf("2. Apply Prim Algorithm\n");
    printf("3. Apply Kruskal Algorithm\n");
    printf("4. Compare the two algorithms\n");
    printf("5. Exit\n");
    printf("Enter your choice\n");
}

void LoadCities(Graph G) {
    FILE *file = fopen("cities.txt","r");
    if (file == NULL) {
        printf("ERROR: File does not exist\n\n");
        return;
    }

    printf("Loading cities File...\n");

    char line[100];
    char city1[NAME_LENGTH],city2[NAME_LENGTH];
    int distance;

    while (fgets(line,sizeof(line),file)) {
        if (G->numCities >= MAX_CITIES || G->numEdges >= MAX_EDGES) {
            printf("Graph is full\n");
            break;
        }
        char *token = strtok(line, "#");
        strcpy(city1,token);
        token = strtok(NULL, "#");
        strcpy(city2,token);
        token = strtok(NULL, "#");
        distance = atoi(token);

        int src = insertCity(G,city1);
        int des = insertCity(G,city2);

        Node n1 = (Node)malloc(sizeof(struct node));
        Node n2 = (Node)malloc(sizeof(struct node));
        n1->city = des;
        n1->weight = distance;
        n1->next = G->adjList[src];
        G->adjList[src] = n1;

        n2->city = src;
        n2->weight = distance;
        n2->next = G->adjList[des];
        G->adjList[des] = n2;

        // for the edge list
        G->edgeList[G->numEdges].src = src;
        G->edgeList[G->numEdges].des = des;
        G->edgeList[G->numEdges].weight = distance;
        G->numEdges++;
    }
    fclose(file);
    printf("Cities loaded successfully\n");
    printf("graph order = %d\ngraph size = %d\n",G->numCities,G->numEdges);
}

Graph createGraph() {
    Graph G = (Graph)malloc(sizeof(struct graph));
    if (G == NULL) {
        printf("out of space!");
        return NULL;
    }
    G->numCities = 0;
    G->numEdges = 0;

    for (int i = 0;i < MAX_CITIES;i++)
        G->adjList[i] = NULL;
    return G;
}

int findCity(Graph G, char* name) {
    int index = -1;
    for (int i = 0;i < G->numCities;i++) {
        if (strcmp(name,G->cities[i]) == 0) {
            index = i;
            break;
        }
    }
    return index;
}

int insertCity(Graph G,char* name) {
    int index = findCity(G,name);
    if (index != -1)
        return index;
    index = G->numCities;
    strcpy(G->cities[G->numCities],name); // add it at a new index
    G->adjList[G->numCities] = NULL;    // a list for the city added
    G->numCities++;
    return index;
}

void freeGraph(Graph G) {
    for (int i = 0;i < G->numCities;i++) {
        Node current = G->adjList[i];
        while (current != NULL) {
            Node temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(G);
}

void mergeSort(Edge arr[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

void merge(Edge arr[], int l, int m, int r) {
    int i = l, j = m + 1, k = 0;
    Edge temp[r - l + 1];

    while (i <= m && j <= r) {
        if (arr[i].weight <= arr[j].weight)
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }
    while (i <= m)
        temp[k++] = arr[i++];
    while (j <= r)
        temp[k++] = arr[j++];

    for (int x = 0; x < k; x++)
        arr[l + x] = temp[x];
}

void makeSet(int parent[],int n) {
    for (int i = 0; i < n; i++)
        parent[i] = i;
}

int findRoot(int parent[],int u) {
    while (u != parent[u])
        u = parent[u];
    return u;
}

void unionSet(int parent[],int u, int v) {
    int uRoot = findRoot(parent,u);
    int vRoot = findRoot(parent,v);
    if (uRoot != vRoot)
        parent[uRoot] = vRoot;
}

void applyKruskal(Graph G) {
    printf("Kruskal's Algorithm...\n");

    clock_t start = clock();

    mergeSort(G->edgeList, 0, G->numEdges - 1);

    int parent[MAX_CITIES];
    makeSet(parent,G->numCities);

    int cost = 0;
    int edgesUsed = 0;

    printf("Edges in MST:\n");
    for (int i = 0; i < G->numEdges && edgesUsed < G->numCities - 1; i++) {
        Edge x = G->edgeList[i];
        if (findRoot(parent,x.src) != findRoot(parent,x.des)) {
            unionSet(parent,x.src, x.des);
            printf("%s - %s (%d)\n", G->cities[x.src], G->cities[x.des], x.weight);
            cost += x.weight;
            edgesUsed++;
        }
    }

    clock_t end = clock();
    double duration = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Total MST Cost = %d\n", cost);
    printf("Execution Time = %.6f seconds\n", duration);
    timeKruskal = duration;
    costKruskal = cost;
}

void initHeap(Heap* h, int numCities, int src) {
    h->size = numCities;
    for (int i = 0; i < numCities; i++) {
        h->data[i] = i;
        h->pos[i] = i;
        h->key[i] = INF;
    }
    h->key[src] = 0;
}

void swap(Heap* h, int i, int j) {
    int temp = h->data[i];
    h->data[i] = h->data[j];
    h->data[j] = temp;

    h->pos[h->data[i]] = i;
    h->pos[h->data[j]] = j;
}

void heapifyDown(Heap* h, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < h->size && h->key[h->data[left]] < h->key[h->data[smallest]])
        smallest = left;
    if (right < h->size && h->key[h->data[right]] < h->key[h->data[smallest]])
        smallest = right;

    if (smallest != i) {
        swap(h, i, smallest);
        heapifyDown(h, smallest);
    }
}

void heapifyUp(Heap* h, int i) {
    while (i > 0 && h->key[h->data[i]] < h->key[h->data[(i - 1) / 2]]) {
        swap(h, i, (i - 1) / 2);
        i = (i - 1) / 2;
    }
}

int extractMin(Heap* h) {
    if (h->size <= 0) return -1;

    int root = h->data[0];
    h->data[0] = h->data[h->size - 1];
    h->pos[h->data[0]] = 0;
    h->pos[root] = -1;
    h->size--;
    heapifyDown(h, 0);
    return root;
}

void decreaseKey(Heap* h, int city, int newKey) {
    int i = h->pos[city];
    if (i == -1) return; // Not in heap
    if (newKey >= h->key[city]) return; // Only decrease!
    h->key[city] = newKey;
    heapifyUp(h, i);
}

void applyPrim(Graph G, int src) {
    int parent[MAX_CITIES];
    int isVisited[MAX_CITIES] = {0};    // it is like a flag for each city if had been added to the MST or not
    int key[MAX_CITIES]; // edge weights
    Heap heap;
    clock_t start = clock();
    initHeap(&heap, G->numCities, src);
    swap(&heap, 0, heap.pos[src]); // put the source as the MinHeap (key = 0 when others keys = infinity)
    for (int i = 0; i < G->numCities; i++) {
        parent[i] = -1;
        key[i] = INF; // initialize key array
    }
    key[src] = 0;

    int totalCost = 0;

    printf("MST:\n");
    while (heap.size > 0) {
        int u = extractMin(&heap);

        isVisited[u] = 1;

        if (parent[u] != -1) {
            printf("%-10s --- %-10s w = %d\n", G->cities[parent[u]], G->cities[u], key[u]);
            totalCost += key[u];
        }

        Node curr = G->adjList[u];
        while (curr != NULL) {
            int v = curr->city;
            int weight = curr->weight;
            if (!isVisited[v] && weight < key[v]) {
                key[v] = weight;         // update MST key
                parent[v] = u;
                decreaseKey(&heap, v, weight);
            }
            curr = curr->next;
        }
    }

    clock_t end = clock();
    double time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("MST Total Cost = %d\n", totalCost);
    printf("Execution Time = %f seconds\n", time);
    costPrim = totalCost;
    timePrim = time;
}

void compareAlgorithms(Graph G) {
    if (timePrim < 0 || timeKruskal < 0) {
        printf("Please run both Prim and Kruskal algorithms first\n");
        return;
    }

    printf("\n=== MST Comparison ===\n");
    printf("Kruskal  |cost = %d |time consumed: %f\n", costKruskal, timeKruskal);
    printf("Prim     |cost = %d |time consumed: %f\n", costPrim, timePrim);
}
