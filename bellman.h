#ifndef BELLMAN_H
#define BELLMAN_H

#include <string>

using namespace std;

void BF(int graph[][30], int numVertices, int start, int BFval[], int BFprev[]);

string BF_Path(int graph[][30], int numVertices, int start, int goal, int dist[], int prev[]);

#endif