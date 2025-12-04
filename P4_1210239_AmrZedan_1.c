// ID: 1210239 || Name: Amr Zedan
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CITIES 300
#define INFINITY 999999

typedef struct
{
    char name[100];
    int distance;
} City;

typedef struct
{
    City cities[MAX_CITIES];
    int distance[MAX_CITIES][MAX_CITIES];
    int numCities;
} Graph;

void display_menu();
void showCities(Graph *);
void loadCities(Graph *);
int getCityIndex(Graph *, int);
void addEdge(Graph *, int, int, int);
void dijkstra(Graph *, int, int, int[], int[]);
void bfs(Graph *, int, int, int[], int[]);
void printShortestPath(Graph *, int, int, int[], int[], char *);
void printOutputsToFile(Graph *, int, int, int[], int[], FILE *);
void printShortestPathToFile(Graph *, int, int, int[], int[], char *, FILE *);

int main()
{
    int sourceIndex = -1, destIndex = -1;
    int prev[MAX_CITIES], dist[MAX_CITIES];
    int option;

    Graph graph;
    graph.numCities = 0;

    printf("==============================================\n");
    printf(".::: Welcome To City Shortest Path System :::.\n");
    printf("==============================================\n");

    FILE *file = fopen("shortest_distance.txt", "a");
    if (file == NULL)
    {
        printf("Error opening file for writing :(\n");
        return 0;
    }

    while (1)
    {
        display_menu(); // Display the menu options

        printf("\nEnter An Option From The Menu ==> ");
        scanf("%d", &option);

        switch (option)
        {
        case 1:
            loadCities(&graph); // Load cities from file
            break;
        case 2:
        {
            int sourceCity;
            printf("Enter The Source City Index: ");
            scanf("%d", &sourceCity);
            sourceIndex = getCityIndex(&graph, sourceCity); // Get the index of the source city
            if (sourceIndex == -1)
                printf("City NOT Found !\n");
            break;
        }
        case 3:
        {
            int destCity;
            printf("Enter The Destination City Index: ");
            scanf("%d", &destCity);
            destIndex = getCityIndex(&graph, destCity); // Get the index of the destination city
            if (destIndex == -1)
                printf("City NOT Found !\n");
            else
            {
                printf("\n");
                dijkstra(&graph, sourceIndex, destIndex, prev, dist); // Dijkstra's algorithm
                printShortestPath(&graph, sourceIndex, destIndex, prev, dist, "Dijkstra's");
                printf("\n");
                bfs(&graph, sourceIndex, destIndex, prev, dist); // BFS algorithm
                printShortestPath(&graph, sourceIndex, destIndex, prev, dist, "BFS");
                printOutputsToFile(&graph, sourceIndex, destIndex, prev, dist, file); // Save outputs to file
            }
            break;
        }
        case 4:
            fclose(file);
            printf("Outputs Saved To (shortest_distance.txt)\n");
            printf("Exiting Program ... Good Bye!\n");
            exit(0);
        default:
            printf("No Such Option! Please Try Again\n");
            break;
        }
    }
    return 0;
}

void display_menu()
{
    printf("\n= Menu: ======================================\n");
    printf("(1) Load Cities\n");
    printf("(2) Enter Source\n");
    printf("(3) Enter Destination\n");
    printf("(4) Exit\n");
}

// This function displays all the cities loaded from the "cities.txt" file
void showCities(Graph *graph)
{
    printf("\nAll Cities In File:\n");
    for (int i = 0; i < graph->numCities; i++)
    {
        printf("%d) %s\n", i + 1, graph->cities[i].name);
    }
}

void loadCities(Graph *graph)
{
    /*
        This function reads each line from the "cities.txt" file,
        extracts the city names and distances, and adds the cities to the graph along with their distances
    */
    char line[100];

    FILE *file = fopen("cities.txt", "r");
    if (file == NULL)
    {
        printf("Error Opening File :(\n");
        return;
    }

    while (fgets(line, sizeof(line), file))
    {
        char *city1 = strtok(line, "\t");
        char *city2 = strtok(NULL, "\t");
        char *distance = strtok(NULL, "km");

        int dist = atoi(distance);
        int cityIndex1 = -1, cityIndex2 = -1;

        for (int i = 0; i < graph->numCities; i++)
        {
            if (strcmp(graph->cities[i].name, city1) == 0)
                cityIndex1 = i;
            else if (strcmp(graph->cities[i].name, city2) == 0)
                cityIndex2 = i;
        }

        if (cityIndex1 == -1)
        {
            strcpy(graph->cities[graph->numCities].name, city1);
            graph->cities[graph->numCities].distance = INFINITY; // Set initial distance to infinity
            cityIndex1 = graph->numCities++;
        }

        if (cityIndex2 == -1)
        {
            strcpy(graph->cities[graph->numCities].name, city2);
            graph->cities[graph->numCities].distance = INFINITY; // Set initial distance to infinity
            cityIndex2 = graph->numCities++;
        }

        addEdge(graph, cityIndex1, cityIndex2, dist);

        graph->cities[cityIndex1].distance = dist; // Update distance for city 1
        graph->cities[cityIndex2].distance = dist; // Update distance for city 2
    }
    fclose(file);

    printf("Cities Loaded Successfully :)\n");
    showCities(graph);
}

int getCityIndex(Graph *graph, int cityNumber)
{
    /*
    This function takes a city number and returns the corresponding index in the graph data structure.
    It subtracts 1 from the city number to convert it to a zero-based index.
    */
    if (cityNumber < 1 || cityNumber > graph->numCities)
        return -1;

    return cityNumber - 1;
}

void addEdge(Graph *graph, int cityIndex1, int cityIndex2, int dist)
{
    /*
    This function adds an edge between two cities in the graph data structure,
    It takes the index of the two cities and the distance as input and updates the graph
    */
    graph->distance[cityIndex1][cityIndex2] = dist;
    // graph->distance[cityIndex2][cityIndex1] = dist; // To convert graph to undirected
}

void dijkstra(Graph *graph, int sourceIndex, int destIndex, int prev[], int dist[])
{
    /*
        This function implements Dijkstra's algorithm to find the shortest path between a source city and a destination city in the graph.
        It takes the graph, source index, destination index, an array to store the previous vertex for each vertex,
        and an array to store the distance from the source vertex to each vertex.
        It updates the prev and dist arrays with the shortest path information.
    */
    int visited[MAX_CITIES];
    int i, j;

    // Initialize distance and visited arrays
    for (i = 0; i < graph->numCities; i++)
    {
        dist[i] = INFINITY;
        visited[i] = 0;
        prev[i] = -1;
    }

    dist[sourceIndex] = 0; // Set distance of source vertex to 0

    for (i = 0; i < graph->numCities - 1; i++)
    {
        int u = -1;
        int minDist = INFINITY;

        // Find the vertex with the minimum distance value
        for (j = 0; j < graph->numCities; j++)
        {
            if (!visited[j] && dist[j] < minDist)
            {
                minDist = dist[j];
                u = j;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        // Update the distance and previous vertex for each unvisited neighbor of the current vertex
        for (j = 0; j < graph->numCities; j++)
        {
            if (!visited[j] && graph->distance[u][j] != 0 && dist[u] + graph->distance[u][j] < dist[j])
            {
                dist[j] = dist[u] + graph->distance[u][j];
                prev[j] = u;
            }
        }
    }
}

void bfs(Graph *graph, int sourceIndex, int destIndex, int prev[], int dist[])
{
    int visited[MAX_CITIES];
    int queue[MAX_CITIES];
    int front = 0, rear = 0;

    // Initialize visited, previous, and distance arrays
    for (int i = 0; i < graph->numCities; i++)
    {
        visited[i] = 0;
        prev[i] = -1;
        dist[i] = INFINITY;
    }

    visited[sourceIndex] = 1;    // Mark the source vertex as visited
    dist[sourceIndex] = 0;       // Set the distance of the source vertex to 0
    queue[rear++] = sourceIndex; // Enqueue the source vertex

    while (front != rear)
    {
        int u = queue[front++]; // Dequeue a vertex from the queue

        if (u == destIndex) // If the destination vertex is reached, exit the loop
            break;

        // Process all unvisited neighbors of the current vertex
        for (int v = 0; v < graph->numCities; v++)
        {
            if (!visited[v] && graph->distance[u][v] != 0)
            {
                visited[v] = 1;                            // Mark the neighbor as visited
                prev[v] = u;                               // Set the previous vertex for the neighbor
                dist[v] = dist[u] + graph->distance[u][v]; // Update the distance to the neighbor
                queue[rear++] = v;                         // Enqueue the neighbor
            }
        }
    }
}

void printShortestPath(Graph *graph, int sourceIndex, int destIndex, int prev[], int dist[], char *algorithm)
{
    int i;
    int path[MAX_CITIES], pathLength = 0;
    int current = destIndex;
    int numEdges = 0; // To count the number of edges

    // Construct the path by backtracking from the destination vertex to the source vertex
    while (current != -1)
    {
        path[pathLength++] = current;
        current = prev[current];
    }

    printf("Shortest path from %s to %s using %s algorithm:\n", graph->cities[sourceIndex].name, graph->cities[destIndex].name, algorithm);

    printf("Path: ");
    for (i = pathLength - 1; i >= 0; i--)
    {
        printf("%s", graph->cities[path[i]].name);

        // Print the distance between cities
        if (i > 0)
        {
            printf(" -> ");
            numEdges++; // Increment the number of edges
            int city1 = path[i];
            int city2 = path[i - 1];
            printf("(%d km) -> ", graph->distance[city1][city2]);
        }
    }

    if (strcmp(algorithm, "BFS") == 0)
    {
        printf("\nTotal Distance: %d km", dist[destIndex]);
        printf("\t\tTotal Cost: %d\n", numEdges); // Print the number of edges
    }
    else
        printf("\nTotal Distance: %d km\n", dist[destIndex]);
}

void printOutputsToFile(Graph *graph, int sourceIndex, int destIndex, int prev[], int dist[], FILE *file)
{
    dijkstra(graph, sourceIndex, destIndex, prev, dist);
    printShortestPathToFile(graph, sourceIndex, destIndex, prev, dist, "Dijkstra's", file);
    bfs(graph, sourceIndex, destIndex, prev, dist);
    printShortestPathToFile(graph, sourceIndex, destIndex, prev, dist, "BFS", file);
}

void printShortestPathToFile(Graph *graph, int sourceIndex, int destIndex, int prev[], int dist[], char *algorithm, FILE *file)
{
    int i;
    int path[MAX_CITIES], pathLength = 0;
    int current = destIndex;
    int numEdges = 0; // To count the number of edges

    // Construct the path by backtracking from the destination vertex to the source vertex
    while (current != -1)
    {
        path[pathLength++] = current;
        current = prev[current];
    }

    fprintf(file, "Shortest path from %s to %s using %s algorithm:\n", graph->cities[sourceIndex].name, graph->cities[destIndex].name, algorithm);

    fprintf(file, "Path: ");
    for (i = pathLength - 1; i >= 0; i--)
    {
        fprintf(file, "%s", graph->cities[path[i]].name);

        // Print the distance between cities
        if (i > 0)
        {
            fprintf(file, " -> ");
            numEdges++; // Increment the number of edges
            int city1 = path[i];
            int city2 = path[i - 1];
            fprintf(file, "(%d km) -> ", graph->distance[city1][city2]);
        }
    }

    if (strcmp(algorithm, "BFS") == 0)
    {
        fprintf(file, "\nTotal Distance: %d km", dist[destIndex]);
        fprintf(file, "\t\tTotal Cost: %d\n", numEdges); // Print the number of edges
        fprintf(file, "======================================================\n");
    }
    else
        fprintf(file, "\nTotal Distance: %d km\n\n", dist[destIndex]);
}