#include "bellman.h"
#include <iostream>
#include <string>

using namespace std;

// Define a large value for INF
#define INF 100000

void BF(int arr[][30], int num_vertices, char start, int dis[30], int prev[30]) {
    int startIndex = static_cast<int>(start) - 'A';
    int cur_dis[30];

    // Initialize distances and predecessors only for the first call
    if (dis[startIndex] == -1) {
        for (int i = 0; i < num_vertices; i++) {
            dis[i] = (i == startIndex) ? 0 : -1;
            prev[i] = -1;
        }
    }

    // Copy current distances to a temporary array
    for (int i = 0; i < num_vertices; i++) {
        cur_dis[i] = dis[i];
    }

    // Relax edges iteratively
    for (int source = 0; source < num_vertices; source++) {
        if (cur_dis[source] == -1) {
            continue;
        }
        for (int destination = 0; destination < num_vertices; destination++) {
            if (arr[source][destination] == 0) {
                continue;
            }
            int newDistance = cur_dis[source] + arr[source][destination];
            if (dis[destination] == -1 || newDistance < dis[destination]) {
                dis[destination] = newDistance;
                prev[destination] = source;
            }
        }
    }
}
string BF_Path(int graph[30][30], int numVertices, char start, char goal) {
    // Convert start and goal characters to integer indices (A=0, B=1, ..., Z=25)
    int startIdx = start - 'A';
    int goalIdx = goal - 'A';

    // Initialize values and previous vertex array
    int val[30];   // value from start to each vertex
    int prev[30];  // To reconstruct the path

    // Initialize the values to infinity, except for the start vertex
    for (int i = 0; i < numVertices; i++) {
        val[i] = INF;
        prev[i] = -1;
    }
    val[startIdx] = 0;  // value to the start vertex is 0

    // Relax edges up to numVertices - 1 times
    for (int i = 0; i < numVertices - 1; i++) {
        for (int u = 0; u < numVertices; u++) {
            for (int v = 0; v < numVertices; v++) {
                // Check if there's an edge and that we're not at infinity
                if (graph[u][v] != 0 && graph[u][v] != INF && val[u] != INF) {
                    if (val[u] + graph[u][v] < val[v]) {
                        val[v] = val[u] + graph[u][v];
                        prev[v] = u;
                    }
                }
            }
        }
    }

    // If the goal is unreachable
    if (val[goalIdx] == INF) {
        return "";
    }

    // Reconstruct the shortest path from goal to start using the prev array
    string path = "";
    int current = goalIdx;

    // Reconstruct the path from goal to start
    while (current != -1) {
        path = string(1, (char)(current + 'A')) + (path.empty() ? "" : " ") + path;
        current = prev[current];
    }

    return path;
}
