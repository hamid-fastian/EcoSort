#include "Hash_Table.h"

// HashNode
HashNode::HashNode(int k, void* val)
{
    key = k;
    value = val;
    next = nullptr;
}

// HashTable
HashTable::HashTable(int size)
{
    tableSize = (size > 0) ? size : 17;
    table = new HashNode * [tableSize];
    for (int i = 0; i < tableSize; i++)
    {
        table[i] = nullptr;
    }
}

HashTable::~HashTable()
{
    for (int i = 0; i < tableSize; i++)
    {
        HashNode* current = table[i];
        while (current != nullptr)
        {
            HashNode* temp = current;
            current = current->next;
            delete temp;
        }
    }
    delete[] table;
}

int HashTable::hashFunction(int key) const
{
    if (key < 0) key = -key;
    return key % tableSize;
}

bool HashTable::insert(int key, void* value)
{
    int index = hashFunction(key);

    HashNode* current = table[index];
    while (current != nullptr)
    {
        if (current->key == key)
        {
            return false;
        }
        current = current->next;
    }

    HashNode* newNode = new HashNode(key, value);
    newNode->next = table[index];
    table[index] = newNode;
    return true;
}

void* HashTable::search(int key) const
{
    int index = hashFunction(key);
    HashNode* current = table[index];

    while (current != nullptr)
    {
        if (current->key == key)
        {
            return current->value;
        }
        current = current->next;
    }
    return nullptr;
}

bool HashTable::remove(int key)
{
    int index = hashFunction(key);
    HashNode* current = table[index];
    HashNode* prev = nullptr;

    while (current != nullptr)
    {
        if (current->key == key)
        {
            if (prev == nullptr)
                table[index] = current->next;
            else
                prev->next = current->next;

            delete current;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

void HashTable::displayTable(const string& title) const
{
    cout << "=== Hash Table: " << title << " ===\n";
    for (int i = 0; i < tableSize; i++)
    {
        cout << "Bucket [" << setw(2) << i << "]: ";
        HashNode* current = table[i];
        if (!current)
        {
            cout << "Empty";
        }
        while (current != nullptr)
        {
            cout << "[" << current->key << "]";
            if (current->next) cout << " -> ";
            current = current->next;
        }
        cout << "\n";
    }
    cout << "====================================\n";
}
