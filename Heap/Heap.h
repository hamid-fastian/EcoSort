#pragma once
#include <iostream>
#include <iomanip>
#include <utility>
using namespace std;

struct HeapNode
{
    int RequestId;
    int priority;
};

class RequestHeap
{
private:
    HeapNode* heap;
    int capacity;
    int heapSize;

public:
    RequestHeap(int size = 50);
    ~RequestHeap();

    void insert(int reqId, int priority);
    void heapifyUp(int index);
    void heapifyDown(int index);
    HeapNode extractMax();
    HeapNode peek();
    bool isEmpty();
    void displayHeap();
};
