#pragma once

#include <iostream>
#include <iomanip>
#include <string>
#include "Queue.h"
#include "Heap.h"
#include "Hash_Table.h"
#include "CollectionRequest.h"
#include "Graph.h"
using namespace std;

class Truck {
public:
    int TruckId;
    string Driver;
    string status;
    bool isAvailable;
    int locationId;
    Truck* next;

    Truck(int a, string b, bool c, int loc);
};

class Linklist {
private:
    Truck* Head;
    Truck* Tail;
    Truck* Current;

public:
    Linklist();
    ~Linklist();

    void InsertTruck(int a, string b, bool c, int loc);
    void displayTrucks();
    void displayTruck(Truck* p);
    void deleteTruck(int id);
    Truck* searchTruck(int id);
    void UpdateTruck(int id, string newDriver, bool availability);
    int countTrucks();
    Truck* TruckRotation();
    Truck* TruckRotation(Truck* p);
    Truck* NearestTruck(Graph& graph, int destination);
    void CompleteCollection(int id, int newLocationId);
        Truck* getHead() const {
    return Head;
}
};

class Bin {
public:
    int BinId;
    string Location;
    string type;
    int locationId;

    Bin() : BinId(0), Location(""), type(""), locationId(-1) {}

    void AddBin(int a, string b, string c);
    void displayBin() const;
    static Bin* searchBin(Bin bins[], int size, int id);
};

class CollectionManger {
private:
    Bin* bins;
    CollectionRequest* requests;
    int maxBins;
    int maxReqs;
    int binCount;
    int reqCount;

    Linklist l;
    RequestHeap priorityHeap;
    HashTable binTable;
    HashTable requestTable;

    Queue pendingQueue;
    Graph graph;

public:
    CollectionManger(int a, int b);
    ~CollectionManger();

    void AddBin(int id, string loc, string type);
    void createRequest(int reqId, int bId, int priority = 1, string status = "Pending");
    void DisplayPendingQueue();
    Bin* findBinFast(int binId);
    CollectionRequest* findRequestFast(int reqId);

    void InsertTruck(int a, string b, bool c, int startingBinId);
    void DisplayAllTrucks();

    void ProcessRequest(int reqId);
    void ProcessHighestPriorityRequest();
    void UpdateRequestStatus(int reqId, string newStatus);
    void CompleteRequest(int reqId);

    void DisplayAllBins();
    void DisplayAllRequests();
    void DisplayPriorityQueue();
    void DisplayHashTables();

    // Graph integration
    void AddRoad(int binId1, int binId2, int distance);
    void DisplayGraph();
    void DisplayShortestDistances(int sourceBinId);

// Getters for server.cpp
const Bin* getBins() const {
    return bins;
}

int getBinCount() const {
    return binCount;
}

const CollectionRequest* getRequests() const {
    return requests;
}

int getReqCount() const {
    return reqCount;
}

const Truck* getTrucksHead() const {
    return l.getHead();
}
};