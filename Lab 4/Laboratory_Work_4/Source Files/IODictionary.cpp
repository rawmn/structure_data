#include "IODictionary.h"
#include "IOHashTable.h"
#include "IOUtils.h"
#include <stdexcept>

void PrintDictionaryState(const Dictionary& dictionary)
{
    const HashTable* table = dictionary.GetHashTable();
    std::cout << "Dictionary | Entries: " << dictionary.GetSize() << "\n";
    if (dictionary.GetSize() == 0)
    {
        std::cout << "-\n";
    }
    bool first = true;
    for (int i = 0; i < table->GetCapacity(); ++i)
    {
        for (KeyValuePair* node = table->GetBucket(i); node != nullptr; node = node->GetNext())
        {
            std::cout << (first ? "" : " | ") << "[" << node->GetKey() << "]: " << node->GetValue();
            first = false;
        }
    }
    if (!first)
    {
        std::cout << "\n";
    }
    std::cout << "\n";
    PrintHashTableState(*table);
}

void DictionaryMenu(Dictionary& dictionary)
{
    std::string message;
    while (true)
    {
        ClearScreen();
        PrintDictionaryState(dictionary);
        std::cout << "\n=== Dictionary Menu ===\n"
                  << "1. Add key-value pair\n2. Remove by key\n3. Find value by key\n"
                  << "4. Check if key exists\n5. Clear\n6. Back to Main Menu\n\n";
        PrintMessage(message);
        switch (ReadChoice(1, 6, message))
        {
        case 1:
        {
            std::string key = ReadString("Key: ");
            std::string value = ReadString("Value: ");
            int oldCapacity = dictionary.GetHashTable()->GetCapacity();
            if (dictionary.SetValue(key, value))
            {
                message = "Added [" + key + "]: " + value + "." +
                          DescribeRehash(oldCapacity, dictionary.GetHashTable()->GetCapacity());
            }
            else
            {
                message = "Error: key '" + key + "' already exists, pair was not added.";
            }
            break;
        }
        case 2:
        {
            std::string key = ReadString("Key: ");
            int oldCapacity = dictionary.GetHashTable()->GetCapacity();
            if (dictionary.RemoveKeyValue(key))
            {
                message = "Removed key '" + key + "'." +
                          DescribeRehash(oldCapacity, dictionary.GetHashTable()->GetCapacity());
            }
            else
            {
                message = "Key '" + key + "' not found.";
            }
            break;
        }
        case 3:
        {
            std::string key = ReadString("Key: ");
            try
            {
                message = "Found: [" + key + "] = " + dictionary.GetValue(key) + ".";
            }
            catch (const std::out_of_range&)
            {
                message = "Key '" + key + "' not found.";
            }
            break;
        }
        case 4:
        {
            std::string key = ReadString("Key: ");
            message = dictionary.HasKey(key) ? "Key '" + key + "' exists."
                                             : "Key '" + key + "' does not exist.";
            break;
        }
        case 5:
            dictionary.Clear();
            message = "Dictionary cleared.";
            break;
        case 6:
            return;
        }
    }
}
