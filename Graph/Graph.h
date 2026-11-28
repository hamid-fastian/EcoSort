#pragma once

#include<iostream>
#include<list>
#include<vector>
#include<queue>
#include<stack>
using namespace std;

class Graph {
private:
    list<pair<int, int>>* l;
    int V;

public:
    Graph(int V);
    void addEdges(int u, int v, int weight);
    void ShowAdjList();
    void bfs();
    void dfs();
    bool Cycle();
    ~Graph();
};
