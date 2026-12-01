#pragma once

#include <iostream>
#include <iomanip>
using namespace std;

struct HashNode {
    int key;
    void* value;
    HashNode* next;

    HashNode(int k, void* val);
};

class HashTable {
private:
    HashNode** table;
    int tableSize;

    int hashFunction(int key) const;

public:
    HashTable(int size = 17);
    ~HashTable();

    bool insert(int key, void* value);
    void* search(int key) const;
    bool remove(int key);
    void displayTable(const string& title) const;
};
