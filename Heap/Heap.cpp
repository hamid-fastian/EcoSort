#include "Heap.h"

// RequestHeap
RequestHeap::RequestHeap(int size)
{
    capacity = (size > 0) ? size : 50;
    heapSize = 0;
    heap = new HeapNode[capacity];
}

RequestHeap::~RequestHeap()
{
    delete[] heap;
}

bool RequestHeap::isEmpty()
{
    return heapSize == 0;
}

void RequestHeap::insert(int reqId, int priority)
{
    if (heapSize == capacity)
    {
        cout << "Error: Heap is full! Cannot insert Request " << reqId << ".\n";
        return;
    }

    heap[heapSize].RequestId = reqId;
    heap[heapSize].priority = priority;
    heapSize++;
    heapifyUp(heapSize - 1);
}

void RequestHeap::heapifyUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;
        if (heap[index].priority > heap[parent].priority)
        {
            swap(heap[index], heap[parent]);
            index = parent;
        }
        else
        {
            break;
        }
    }
}

void RequestHeap::heapifyDown(int index)
{
    while (true)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = index;

        if (left < heapSize && heap[left].priority > heap[largest].priority)
            largest = left;

        if (right < heapSize && heap[right].priority > heap[largest].priority)
            largest = right;

        if (largest == index)
            break;

        swap(heap[index], heap[largest]);
        index = largest;
    }
}

HeapNode RequestHeap::extractMax()
{
    if (isEmpty())
    {
        cout << "Error: Heap is empty! No pending priority requests.\n";
        return { -1, -1 };
    }

    HeapNode maxNode = heap[0];
    heap[0] = heap[heapSize - 1];
    heapSize--;

    if (!isEmpty())
        heapifyDown(0);

    return maxNode;
}

HeapNode RequestHeap::peek()
{
    if (isEmpty())
    {
        cout << "Error: Heap is empty!\n";
        return { -1, -1 };
    }
    return heap[0];
}

void RequestHeap::displayHeap()
{
    if (isEmpty())
    {
        cout << "Priority Heap is empty!\n";
        return;
    }

    cout << "------------------------------------------\n";
    cout << "| " << left << setw(10) << "Index"
        << setw(15) << "Request ID"
        << setw(14) << "Priority" << "|\n";
    cout << "------------------------------------------\n";

    for (int i = 0; i < heapSize; i++)
    {
        cout << "| " << left << setw(10) << i
            << setw(15) << heap[i].RequestId
            << setw(14) << heap[i].priority << "|\n";
    }
    cout << "------------------------------------------\n";
}
