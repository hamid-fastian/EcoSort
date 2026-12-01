#include "Linked_List.h"

int main()
{
    CollectionManger manager(10, 10);

    // Step 1: Add Bins
    cout << "\n========== ADD BINS ==========\n";

    manager.AddBin(101, "Area A", "Plastic");
    manager.AddBin(102, "Area B", "Paper");
    manager.AddBin(103, "Area C", "Glass");
    manager.AddBin(104, "Area D", "Metal");
    manager.AddBin(105, "Area E", "Organic");

    manager.DisplayAllBins();


    // Step 2: Connect Bins using Roads
    cout << "\n========== ADD ROADS ==========\n";

    manager.AddRoad(101, 102, 5);
    manager.AddRoad(102, 103, 3);
    manager.AddRoad(101, 104, 8);
    manager.AddRoad(104, 103, 2);
    manager.AddRoad(103, 105, 4);
    manager.AddRoad(104, 105, 10);


    // Step 3: Display Graph
    cout << "\n========== GRAPH ==========\n";

    manager.DisplayGraph();


    // Step 4: Display Shortest Distances
    cout << "\n========== SHORTEST DISTANCES ==========\n";

    manager.DisplayShortestDistances(101);


    // Step 5: Register Trucks
    cout << "\n========== REGISTER TRUCKS ==========\n";

    manager.InsertTruck(1, "Ali", true, 101);
    manager.InsertTruck(2, "Ahmed", true, 103);
    manager.InsertTruck(3, "Usman", true, 105);

    manager.DisplayAllTrucks();


    // Step 6: Create Collection Request
    cout << "\n========== CREATE REQUEST ==========\n";

    manager.createRequest(1, 104, 5);

    manager.DisplayPendingQueue();


    // Step 7: Process Highest Priority Request
    cout << "\n========== PROCESS REQUEST 1 ==========\n";

    manager.ProcessHighestPriorityRequest();

    manager.DisplayAllRequests();
    manager.DisplayAllTrucks();


    // Step 8: Complete Collection
    cout << "\n========== COMPLETE REQUEST 1 ==========\n";

    manager.CompleteRequest(1);

    manager.DisplayAllTrucks();


    // Step 9: Create Second Request
    cout << "\n========== CREATE REQUEST 2 ==========\n";

    manager.createRequest(2, 102, 4);

    manager.DisplayPendingQueue();


    // Step 10: Process Second Request
    cout << "\n========== PROCESS REQUEST 2 ==========\n";

    manager.ProcessHighestPriorityRequest();

    manager.DisplayAllRequests();
    manager.DisplayAllTrucks();


    // Step 11: Complete Second Request
    cout << "\n========== COMPLETE REQUEST 2 ==========\n";

    manager.CompleteRequest(2);

    manager.DisplayAllTrucks();


    // Step 12: Display Final Information
    cout << "\n========== FINAL STATUS ==========\n";

    manager.DisplayAllRequests();
    manager.DisplayAllTrucks();

    system("pause");
    return 0;
}
