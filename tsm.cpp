#include <iostream>
#include <string>
#include "tsm.h"
 
using namespace std;
#define INF 100000
long long dp[30][1 << 20];  // DP table for memoization
int parent[30][1 << 20];    // Table for reconstructing the path

// Preprocess the graph to make it complete and compatible
void PreprocessGraph(int graph[][30], int numVertices) {
    for (int i = 0; i < numVertices; i++) {
        for (int j = 0; j < numVertices; j++) {
            if (i != j && graph[i][j] == 0) {
                graph[i][j] = INF;  // Replace missing edges with a large cost
            }
        }
    }
}

string Traveling(int graph[][30], int numVertices, char start) {
    if (numVertices > 20) {
        cout << "Error: Number of vertices exceeds 20. Reduce graph size." << endl;
        return "";
    }

    // Preprocess the graph to make it complete
    PreprocessGraph(graph, numVertices);

    // Initialize DP table and parent tracking
    for (int i = 0; i < numVertices; i++) {
        for (int mask = 0; mask < (1 << numVertices); mask++) {
            dp[i][mask] = INF;
            parent[i][mask] = -1;
        }
    }

    // Start city
    int startIndex = start - 'A';
    dp[startIndex][1 << startIndex] = 0;

    // Iterative DP for all subsets of nodes
    for (int mask = 0; mask < (1 << numVertices); mask++) {
        for (int current = 0; current < numVertices; current++) {
            if (!(mask & (1 << current))) continue;  // Skip if the current node is not in the subset

            // Update DP table for all neighbors
            for (int next = 0; next < numVertices; next++) {
                if ((mask & (1 << next)) || graph[current][next] == INF) continue;  // Skip visited or missing edge
                int nextMask = mask | (1 << next);
                long long newCost = dp[current][mask] + graph[current][next];
                if (newCost < dp[next][nextMask]) {
                    dp[next][nextMask] = newCost;
                    parent[next][nextMask] = current;
                }
            }
        }
    }

    // Find the minimum cost cycle that ends at the starting city
    long long minCost = INF;
    int finalMask = (1 << numVertices) - 1;
    int endCity = -1;

    for (int last = 0; last < numVertices; last++) {
        long long cost = dp[last][finalMask] + graph[last][startIndex];
        if (cost < minCost) {
            minCost = cost;
            endCity = last;
        }
    }

    if (minCost >= INF) {
        cout << "No valid path found" << endl;
        return "";
    }

    // Reconstruct the path and calculate its total cost
    string bestPath = "";
    int mask = finalMask;
    int currentCity = endCity;

    while (currentCity != -1) {
        if (!bestPath.empty()) {
            bestPath = string(1, (char)(currentCity + 'A')) + " " + bestPath; // Add space before existing path
        } else {
            bestPath = string(1, (char)(currentCity + 'A')); // No space for the first city
        }
        int prevCity = parent[currentCity][mask];
        mask ^= (1 << currentCity);
        currentCity = prevCity;
    }

    // Append the starting city to the end to complete the cycle
    bestPath += " " + string(1, start);
    cout << "Minimum cost: " << minCost << endl;  
    return bestPath;
}

   