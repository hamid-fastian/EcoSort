#pragma once
#include<iostream>
#include<iomanip>
#include"CollectionRequest.h"
using namespace std;

class Node {
public:
    CollectionRequest* c;
    Node* next;
    Node(CollectionRequest* req);
};

class Queue {
private:
    Node* front;
    Node* rare;
    int count;

public:
    Queue();
    bool isEmpty();
    void Enqueue(CollectionRequest* req);
    CollectionRequest* Dequeue();
    CollectionRequest* Peek();
    void Remove(int reqId);
    int Size();
    void Display();
    ~Queue();
};
