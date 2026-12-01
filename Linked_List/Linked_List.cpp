
#include "Linked_List.h"

// Truck
Truck::Truck(int a, string b, bool c, int loc)
{
    next = nullptr;
    TruckId = a;
    Driver = b;
    status = "pending";
    isAvailable = c;
    locationId = loc;
}

// Linklist
Linklist::Linklist()
{
    Head = nullptr;
    Tail = nullptr;
    Current = nullptr;
}

void Linklist::InsertTruck(int a, string b, bool c, int loc)
{
    Truck* check = Head;

    if (check) {
        do {
            if (check->TruckId == a) {
                cout << "Error: Truck ID " << a << " already exists!\n";
                return;
            }
            check = check->next;
        } while (check != Head);
    }

    Truck* newTruck = new Truck(a, b, c, loc);

    if (!Head)
    {
        Head = newTruck;
        Tail = newTruck;
        Tail->next = Head;
        Current = Head;
        return;
    }

    Tail->next = newTruck;
    Tail = newTruck;
    Tail->next = Head;
}

void Linklist::displayTrucks()
{
    Truck* p = Head;

    if (!p)
    {
        cout << "NO truck registered yet!" << endl;
        return;
    }

    cout << "---------------------------------------------------------------------\n";
    cout << "| " << left << setw(12) << "Truck ID"
        << setw(15) << "Driver"
        << setw(15) << "Is Available"
        << setw(15) << "Location ID" << "|\n";
    cout << "---------------------------------------------------------------------\n";

    do
    {
        cout << "| " << left << setw(12) << p->TruckId
            << setw(15) << p->Driver
            << setw(15) << (p->isAvailable ? "Yes" : "No")
            << setw(15) << p->locationId << "|\n";

        p = p->next;
    } while (p != Head);

    cout << "---------------------------------------------------------------------\n";
}

void Linklist::displayTruck(Truck* p)
{
    if (!p) return;

    cout << "Truck ID     : " << p->TruckId << endl;
    cout << "Truck Driver : " << p->Driver << endl;
    cout << "Is Available : " << (p->isAvailable ? "Yes" : "No") << endl;
    cout << "Location ID  : " << p->locationId << endl;
}

void Linklist::deleteTruck(int id)
{
    Truck* p = Head;

    if (!p)
    {
        cout << "No Truck to delete!" << endl;
        return;
    }

    if (Current && Current->TruckId == id)
    {
        if (Head == Tail)
            Current = nullptr;
        else
            Current = Current->next;
    }

    if (Head == Tail && Tail->TruckId == id)
    {
        delete Head;
        Head = nullptr;
        Tail = nullptr;
        Current = nullptr;
        return;
    }

    if (Head->TruckId == id)
    {
        Truck* temp = Head;
        Head = p->next;
        Tail->next = Head;
        delete temp;
        return;
    }

    while (p->next != Head)
    {
        if (p->next->TruckId == id)
        {
            Truck* q = p->next;

            if (q == Tail)
                Tail = p;

            p->next = q->next;
            delete q;
            return;
        }

        p = p->next;
    }

    cout << "Truck ID " << id << " not found!" << endl;
}

Truck* Linklist::searchTruck(int id)
{
    Truck* p = Head;

    if (!p)
    {
        cout << "No Truck is registered" << endl;
        return nullptr;
    }

    do
    {
        if (p->TruckId == id)
            return p;

        p = p->next;

    } while (p != Head);

    cout << "*** No Truck Found ***" << endl;
    return nullptr;
}

Linklist::~Linklist()
{
    if (!Head) return;

    Truck* current = Head;
    Tail->next = nullptr;

    while (current != nullptr)
    {
        Truck* nextNode = current->next;
        delete current;
        current = nextNode;
    }

    Head = nullptr;
    Tail = nullptr;
    Current = nullptr;
}

void Linklist::UpdateTruck(int id, string newDriver, bool availability)
{
    Truck* p = searchTruck(id);

    if (!p) return;

    p->Driver = newDriver;
    p->isAvailable = availability;
}

int Linklist::countTrucks()
{
    Truck* p = Head;

    if (!p) return 0;

    int c = 0;

    do
    {
        c++;
        p = p->next;

    } while (p != Head);

    return c;
}

Truck* Linklist::TruckRotation()
{
    if (!Current)
        Current = Head;

    if (!Current)
        return nullptr;

    return TruckRotation(Current);
}

Truck* Linklist::TruckRotation(Truck* p)
{
    if (!p) return nullptr;

    Truck* q = p;

    do
    {
        if (p->isAvailable == true)
        {
            p->isAvailable = false;
            Current = p->next;
            return p;
        }

        p = p->next;

    } while (p != q);

    return nullptr;
}

// Find nearest available truck using Dijkstra
Truck* Linklist::NearestTruck(Graph& graph, int destination)
{
    if (!Head)
        return nullptr;

    Truck* nearest = nullptr;
    int minDistance = INT_MAX;

    Truck* p = Head;

    do
    {
        if (p->isAvailable == true)
        {
            vector<int> distances = graph.dijkstra(p->locationId);

            if (!distances.empty() &&
                destination >= 0 &&
                destination < distances.size())
            {
                if (distances[destination] < minDistance)
                {
                    minDistance = distances[destination];
                    nearest = p;
                }
            }
        }

        p = p->next;

    } while (p != Head);

    // Reserve the selected truck
    if (nearest)
        nearest->isAvailable = false;

    return nearest;
}

void Linklist::CompleteCollection(int id, int newLocationId)
{
    Truck* p = searchTruck(id);

    if (!p)
    {
        cout << "*** No Truck Found! ***" << endl;
        return;
    }

    p->locationId = newLocationId;
    p->isAvailable = true;

    cout << "Truck " << p->TruckId
        << " completed its work and is now available!" << endl;

    cout << "Truck's new location ID: "
        << p->locationId << endl;
}

// Bin
void Bin::AddBin(int a, string b, string c)
{
    BinId = a;
    Location = b;
    type = c;
}

void Bin::displayBin() const
{
    cout << "Bin Id       : " << BinId << endl;
    cout << "Bin Location : " << Location << endl;
    cout << "Waste Type   : " << type << endl;
}

Bin* Bin::searchBin(Bin bins[], int size, int id)
{
    for (int i = 0; i < size; i++)
    {
        if (bins[i].BinId == id)
            return &bins[i];
    }

    return nullptr;
}

// CollectionRequest
void CollectionRequest::createRequest(int ReqId, int BID, int prio, string sta)
{
    RequestId = ReqId;
    BinId = BID;
    locationId = 0;
    priority = prio;
    status = sta;
    assignedTruckId = -1;
}

void CollectionRequest::displayRequest() const
{
    cout << "Request Id        : " << RequestId << endl;
    cout << "Bin Id            : " << BinId << endl;
    cout << "Priority          : " << priority << endl;
    cout << "Collection Status : " << status << endl;
    cout << "Assigned Truck    : "
        << (assignedTruckId == -1 ? "None" : to_string(assignedTruckId))
        << endl;
}

void CollectionRequest::UpdateStatus(CollectionRequest req[], int size, int ReqId)
{
    CollectionRequest* p = CollectionRequest::FindRequest(req, size, ReqId);

    if (p)
    {
        p->status = "complete";
        return;
    }

    cout << "No request found!" << endl;
}

CollectionRequest* CollectionRequest::FindRequest(CollectionRequest req[], int size, int reqId)
{
    for (int i = 0; i < size; i++)
    {
        if (req[i].RequestId == reqId)
            return &req[i];
    }

    return nullptr;
}

Bin* CollectionRequest::FindBinForRequest(CollectionRequest req[], int reqSize, Bin bins[], int binsize, int reqId)
{
    CollectionRequest* p = CollectionRequest::FindRequest(req, reqSize, reqId);

    if (p)
        return Bin::searchBin(bins, binsize, p->BinId);

    return nullptr;
}

bool CollectionRequest::FindBinInRequests(CollectionRequest req[], int reqSize, int BID)
{
    for (int i = 0; i < reqSize; i++)
    {
        if (req[i].BinId == BID &&
            (req[i].status == "Pending" || req[i].status == "Assigned"))
        {
            return true;
        }
    }

    return false;
}

// CollectionManger
CollectionManger::CollectionManger(int a, int b)
    : priorityHeap(b), binTable(17), requestTable(17), graph(a)
{
    maxBins = a;
    maxReqs = b;
    binCount = 0;
    reqCount = 0;

    bins = new Bin[a];
    requests = new CollectionRequest[b];
}

CollectionManger::~CollectionManger()
{
    delete[] bins;
    delete[] requests;
}

void CollectionManger::AddBin(int id, string loc, string type)
{
    if (binTable.search(id) != nullptr)
    {
        cout << "Error: Bin " << id << " already exists!\n";
        return;
    }

    if (binCount >= maxBins)
    {
        cout << "Bin storage is full!\n";
        return;
    }

    bins[binCount].AddBin(id, loc, type);

    // Assign a Graph vertex to this Bin
    bins[binCount].locationId = binCount;

    binTable.insert(id, &bins[binCount]);

    binCount++;
}

void CollectionManger::createRequest(int reqId, int bId, int priority, string status)
{
    if (findRequestFast(reqId) != nullptr)
    {
        cout << "Request ID already exists.\n";
        return;
    }

    Bin* b = findBinFast(bId);

    if (b == nullptr)
    {
        cout << "Bin does not exist.\n";
        return;
    }

    if (CollectionRequest::FindBinInRequests(requests, reqCount, bId))
    {
        cout << "An active request already exists for this bin.\n";
        return;
    }

    if (reqCount >= maxReqs)
    {
        cout << "Request limit reached.\n";
        return;
    }

    requests[reqCount].createRequest(reqId, bId, priority, status);

    // Assign the associated Bin's Graph vertex to the request
    requests[reqCount].locationId = b->locationId;

    requestTable.insert(reqId, &requests[reqCount]);

    if (status == "Pending")
    {
        priorityHeap.insert(reqId, priority);
        pendingQueue.Enqueue(&requests[reqCount]);
    }

    reqCount++;

    cout << "Request created successfully.\n";
}

Bin* CollectionManger::findBinFast(int binId)
{
    return static_cast<Bin*>(binTable.search(binId));
}

CollectionRequest* CollectionManger::findRequestFast(int reqId)
{
    return static_cast<CollectionRequest*>(requestTable.search(reqId));
}

void CollectionManger::InsertTruck(int a, string b, bool c, int startingBinId)
{
    Bin* startingBin = findBinFast(startingBinId);

    if (!startingBin)
    {
        cout << "Cannot register Truck " << a
            << ": Starting Bin does not exist!\n";
        return;
    }

    l.InsertTruck(a, b, c, startingBin->locationId);

    cout << "Truck " << a << " registered at Bin "
        << startingBinId << endl;
}

void CollectionManger::DisplayAllTrucks()
{
    l.displayTrucks();
}

void CollectionManger::ProcessRequest(int reqId)
{
    CollectionRequest* req = findRequestFast(reqId);

    if (!req)
    {
        cout << "Request " << reqId << " not found!\n";
        return;
    }

    Bin* b = findBinFast(req->BinId);

    if (!b)
    {
        cout << "Associated Bin " << req->BinId << " not found!\n";
        return;
    }

    if (req->status != "Pending")
    {
        cout << "Request " << reqId
            << " cannot be processed (Current Status: "
            << req->status << ").\n";
        return;
    }

    cout << "\nAssociated Bin Found:\n";
    b->displayBin();

    // Select the nearest available truck using Graph distances
    Truck* t = l.NearestTruck(graph, req->locationId);

    if (t)
    {
        req->assignedTruckId = t->TruckId;
        req->status = "Assigned";

        pendingQueue.Remove(reqId);

        cout << "\nNearest Truck Assigned:\n";
        l.displayTruck(t);

        // Get shortest route from truck to destination
        vector<int> route = graph.shortestPath(
            t->locationId, req->locationId
        );

        // Get shortest distances to calculate total distance
        vector<int> distances = graph.dijkstra(t->locationId);

        if (!route.empty() && !distances.empty())
        {
            cout << "\n========== TRUCK ROUTE ==========\n";

            cout << "Starting Bin : ";

            if (t->locationId >= 0 && t->locationId < binCount)
                cout << bins[t->locationId].BinId << endl;
            else
                cout << "Unknown\n";

            cout << "Destination  : " << req->BinId << endl;

            cout << "Shortest Route: ";

            for (int i = 0; i < route.size(); i++)
            {
                if (route[i] >= 0 && route[i] < binCount)
                {
                    cout << bins[route[i]].BinId;
                }
                else
                {
                    cout << route[i];
                }

                if (i != route.size() - 1)
                    cout << " -> ";
            }

            cout << endl;

            cout << "Total Distance: "
                << distances[req->locationId] << endl;

            cout << "=================================\n";
        }
        else
        {
            cout << "Unable to display truck route.\n";
        }
    }
    else
    {
        req->status = "Pending";
        req->assignedTruckId = -1;

        cout << "No available truck can reach this Bin!\n";
        cout << "Request remains Pending.\n";
    }
}

void CollectionManger::ProcessHighestPriorityRequest()
{
    while (!priorityHeap.isEmpty())
    {
        HeapNode top = priorityHeap.extractMax();

        CollectionRequest* req = findRequestFast(top.RequestId);

        if (!req || req->status != "Pending")
        {
            continue;
        }

        cout << "\n>>> Processing Highest Priority Request ["
            << top.RequestId << "] (Priority: "
            << top.priority << ") <<<\n";

        ProcessRequest(top.RequestId);

        if (req->status == "Pending")
        {
            priorityHeap.insert(top.RequestId, top.priority);
        }

        return;
    }

    cout << "No pending requests in the Priority Heap!\n";
}

void CollectionManger::UpdateRequestStatus(int reqId, string newStatus)
{
    CollectionRequest* p = findRequestFast(reqId);

    if (!p)
    {
        cout << "Error: Request ID " << reqId
            << " does not exist!" << endl;
        return;
    }

    p->status = newStatus;

    if (newStatus != "Pending")
    {
        pendingQueue.Remove(reqId);
    }

    cout << "Request " << reqId
        << " status updated to: " << newStatus << endl;
}

void CollectionManger::CompleteRequest(int reqId)
{
    CollectionRequest* p = findRequestFast(reqId);

    if (p)
    {
        if (p->assignedTruckId != -1)
        {
            cout << "Request " << reqId << " closed.\n";

            if (p->status != "Cancelled")
            {
                p->status = "complete";
            }

            pendingQueue.Remove(reqId);

            // Update truck location to the collected Bin
            l.CompleteCollection(p->assignedTruckId, p->locationId);

            p->assignedTruckId = -1;
        }
        else
        {
            cout << "Request " << reqId
                << " has not been assigned a truck yet!\n";
        }
    }
    else
    {
        cout << "No Such Request Exists!" << endl;
    }
}

void CollectionManger::DisplayPendingQueue()
{
    pendingQueue.Display();
}

void CollectionManger::DisplayAllBins()
{
    if (binCount == 0)
    {
        cout << "No bins registered yet!" << endl;
        return;
    }

    cout << "-----------------------------------------------------\n";
    cout << "| " << left << setw(12) << "Bin ID"
        << setw(20) << "Location"
        << setw(18) << "Waste Type" << "|\n";
    cout << "-----------------------------------------------------\n";

    for (int i = 0; i < binCount; i++)
    {
        cout << "| " << left << setw(12) << bins[i].BinId
            << setw(20) << bins[i].Location
            << setw(18) << bins[i].type << "|\n";
    }

    cout << "-----------------------------------------------------\n";
}

void CollectionManger::DisplayAllRequests()
{
    if (reqCount == 0)
    {
        cout << "No collection requests created yet!" << endl;
        return;
    }

    cout << "------------------------------------------------------------------------------\n";
    cout << "| " << left << setw(14) << "Request ID"
        << setw(12) << "Bin ID"
        << setw(12) << "Priority"
        << setw(18) << "Status"
        << setw(19) << "Assigned Truck ID" << "|\n";
    cout << "------------------------------------------------------------------------------\n";

    for (int i = 0; i < reqCount; i++)
    {
        cout << "| " << left << setw(14) << requests[i].RequestId
            << setw(12) << requests[i].BinId
            << setw(12) << requests[i].priority
            << setw(18) << requests[i].status
            << setw(19)
            << (requests[i].assignedTruckId == -1
                ? "None" : to_string(requests[i].assignedTruckId))
            << "|\n";
    }

    cout << "------------------------------------------------------------------------------\n";
}

void CollectionManger::DisplayPriorityQueue()
{
    priorityHeap.displayHeap();
}

void CollectionManger::DisplayHashTables()
{
    binTable.displayTable("Bins (by Bin ID)");
    requestTable.displayTable("Requests (by Request ID)");
}

// Graph Integration
void CollectionManger::AddRoad(int binId1, int binId2, int distance)
{
    Bin* b1 = findBinFast(binId1);
    Bin* b2 = findBinFast(binId2);

    if (!b1 || !b2)
    {
        cout << "Invalid Bin ID!\n";
        return;
    }

    if (distance < 0)
    {
        cout << "Negative distance is not allowed!\n";
        return;
    }

    graph.addEdges(b1->locationId, b2->locationId, distance);

    cout << "Road added successfully between Bin "
        << binId1 << " and Bin " << binId2 << endl;
}

void CollectionManger::DisplayGraph()
{
    graph.ShowAdjList();
}

void CollectionManger::DisplayShortestDistances(int sourceBinId)
{
    Bin* source = findBinFast(sourceBinId);

    if (!source)
    {
        cout << "Source Bin does not exist!\n";
        return;
    }

    vector<int> distances = graph.dijkstra(source->locationId);

    if (distances.empty())
        return;

    cout << "\nShortest distances from Bin "
        << sourceBinId << ":\n";

    for (int i = 0; i < binCount; i++)
    {
        cout << "Bin " << bins[i].BinId << " : ";

        if (distances[bins[i].locationId] == INT_MAX)
        {
            cout << "Not Reachable\n";
        }
        else
        {
            cout << distances[bins[i].locationId] << endl;
        }
    }
}
