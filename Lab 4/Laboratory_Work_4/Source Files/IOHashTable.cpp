#include "IOHashTable.h"
#include "IOUtils.h"
#include <iomanip>

void PrintHashTableState(const HashTable& table)
{
    std::cout << "Hash Table | Capacity: " << table.GetCapacity()
              << " | Size: " << table.GetSize()
              << " | Load: " << std::fixed << std::setprecision(2) << table.GetLoadFactor() << "\n";
    for (int i = 0; i < table.GetCapacity(); ++i)
    {
        std::cout << "[" << std::setw(2) << i << "]: ";
        KeyValuePair* node = table.GetBucket(i);
        if (node == nullptr)
        {
            std::cout << "EMPTY";
        }
        for (bool first = true; node != nullptr; node = node->GetNext(), first = false)
        {
            if (!first)
            {
                std::cout << ", ";
            }
            std::cout << "{" << node->GetKey() << ":" << node->GetValue() << "}";
        }
        std::cout << "\n";
    }
}

std::string DescribeRehash(int oldCapacity, int newCapacity)
{
    if (oldCapacity == newCapacity)
    {
        return "";
    }
    return " Rehash: capacity " + std::to_string(oldCapacity) + " -> " + std::to_string(newCapacity) + ".";
}

void HashTableMenu(std::unique_ptr<HashTable>& table)
{
    std::string message;
    while (true)
    {
        ClearScreen();
        PrintHashTableState(*table);
        std::cout << "\n=== Hash Table Menu ===\n"
                  << "1. Insert\n2. Find by key\n3. Remove by key\n4. Calculate hash of key\n"
                  << "5. Resize (rehash)\n6. Clear\n7. Recreate with capacity\n8. Back to Main Menu\n\n";
        PrintMessage(message);
        switch (ReadChoice(1, 8, message))
        {
        case 1:
        {
            std::string key = ReadString("Key: ");
            std::string value = ReadString("Value: ");
            int oldCapacity = table->GetCapacity();
            if (table->Insert(key, value))
            {
                message = "Inserted {" + key + ":" + value + "}." +
                          DescribeRehash(oldCapacity, table->GetCapacity());
            }
            else
            {
                message = "Pair {" + key + ":" + value + "} already exists, not added.";
            }
            break;
        }
        case 2:
        {
            std::string key = ReadString("Key: ");
            std::string value;
            message = table->Find(key, value) ? "Found: [" + key + "] = " + value + "."
                                              : "Key '" + key + "' not found.";
            break;
        }
        case 3:
        {
            std::string key = ReadString("Key: ");
            int oldCapacity = table->GetCapacity();
            if (table->Remove(key))
            {
                message = "Removed first pair with key '" + key + "'." +
                          DescribeRehash(oldCapacity, table->GetCapacity());
            }
            else
            {
                message = "Key '" + key + "' not found.";
            }
            break;
        }
        case 4:
        {
            std::string key = ReadString("Key: ");
            message = "Hash('" + key + "') = " + std::to_string(table->HashFunction(key)) +
                      " | Cell index: " + std::to_string(table->GetIndex(key)) +
                      " (capacity " + std::to_string(table->GetCapacity()) + ").";
            break;
        }
        case 5:
        {
            int capacity = ReadIntInRange("New capacity (1-256): ", 1, 256);
            int oldCapacity = table->GetCapacity();
            message = table->Resize(capacity)
                          ? "Resized." + DescribeRehash(oldCapacity, table->GetCapacity())
                          : "Resize failed.";
            if (oldCapacity == capacity)
            {
                message = "Capacity is already " + std::to_string(capacity) + ".";
            }
            break;
        }
        case 6:
            table->Clear();
            message = "Hash table cleared.";
            break;
        case 7:
        {
            int capacity = ReadIntInRange("Initial capacity (1-256): ", 1, 256);
            table.reset(new HashTable(capacity));
            message = "New empty hash table created, capacity " + std::to_string(capacity) + ".";
            break;
        }
        case 8:
            return;
        }
    }
}
