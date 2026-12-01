#pragma once

#include <iostream>
#include <string>
using namespace std;
class Bin;
class CollectionRequest {
public:
    int RequestId;
    int BinId;
    int locationId;
    int priority;
    string status;
    int assignedTruckId;

    CollectionRequest()
        : RequestId(0), BinId(0), locationId(0),
        priority(1), status("Pending"), assignedTruckId(-1) {
    }

    void createRequest(int ReqId, int BID, int prio = 1,
        string sta = "Pending");

    void displayRequest() const;

    static void UpdateStatus(CollectionRequest req[], int size, int ReqId);

    static CollectionRequest* FindRequest(CollectionRequest req[], int size, int reqId);

    static Bin* FindBinForRequest(CollectionRequest req[], int reqSize,
        Bin bins[], int binsize, int reqId);

    static bool FindBinInRequests(CollectionRequest req[], int reqSize, int BID);
};
