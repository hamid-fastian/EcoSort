#pragma once

#include<iostream>
#include<list>
#include<vector>
#include<queue>
#include<stack>
#include<climits>
using namespace std;

class PriorityQueue {
private:
    int* values;
    int* priorities;
    int capacity;
    int count;

public:
    PriorityQueue(int size);
    bool isEmpty();
    bool isFull();
    void insert(int value, int priority);
    int deleteHighest();
    ~PriorityQueue();
};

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
    vector<int> dijkstra(int src);
    vector<int> shortestPath(int src, int dest);
    ~Graph();
};
