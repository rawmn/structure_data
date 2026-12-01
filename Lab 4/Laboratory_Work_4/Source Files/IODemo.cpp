#include "IODemo.h"
#include "IODictionary.h"
#include "IOHashTable.h"
#include "IOUtils.h"

static const char* SampleKeys[] = { "city", "age", "name", "address" };
static const char* SampleValues[] = { "New York", "25", "John", "My Street" };
static const int SampleCount = 4;

static int Capacity(const Dictionary& dictionary)
{
    return dictionary.GetHashTable()->GetCapacity();
}

static std::string DemoLoadSample(Dictionary& dictionary)
{
    int added = 0;
    int rejected = 0;
    int oldCapacity = Capacity(dictionary);
    for (int i = 0; i < SampleCount; ++i)
    {
        dictionary.SetValue(SampleKeys[i], SampleValues[i]) ? ++added : ++rejected;
    }
    return "Sample data: added " + std::to_string(added) + ", rejected (key exists) " +
           std::to_string(rejected) + "." + DescribeRehash(oldCapacity, Capacity(dictionary));
}

static std::string DemoRemoveSample(Dictionary& dictionary)
{
    int removed = 0;
    int missing = 0;
    int oldCapacity = Capacity(dictionary);
    for (const char* key : { "age", "city" })
    {
        dictionary.RemoveKeyValue(key) ? ++removed : ++missing;
    }
    return "Removed keys 'age' and 'city': removed " + std::to_string(removed) + ", not found " +
           std::to_string(missing) + "." + DescribeRehash(oldCapacity, Capacity(dictionary));
}

static std::string DemoFindSample(const Dictionary& dictionary)
{
    return dictionary.HasKey("name") ? "Search for key 'name': found value '" + dictionary.GetValue("name") + "'."
                                     : "Search for key 'name': not found (run scenario 1 first).";
}

static std::string DemoDuplicateKeysInTable(HashTable& table)
{
    const char* values[] = { "New York", "Boston", "Chicago" };
    int inserted = 0;
    for (const char* value : values)
    {
        if (table.Insert("city", value))
        {
            ++inserted;
        }
    }
    return "Hash table: pairs with key 'city' inserted: " + std::to_string(inserted) +
           " of 3. Same key with different values goes to one chain (see the cell of 'city' in the Hash Table Menu).";
}

static std::string DemoDuplicateKeyInDictionary(Dictionary& dictionary)
{
    std::string result;
    if (!dictionary.HasKey("city"))
    {
        dictionary.SetValue("city", "New York");
        result = "Added [city]: New York.\n   ";
    }
    bool ok = dictionary.SetValue("city", "Boston");
    return result + (ok ? "Unexpected: duplicate key was added."
                        : "Error: key 'city' already exists, pair was not added.");
}

static std::string DemoDuplicatePairInTable(HashTable& table)
{
    bool first = table.Insert("name", "John");
    bool second = table.Insert("name", "John");
    return std::string("Hash table: insert {name:John} -> ") + (first ? "ok" : "rejected (already exists)") +
           "; insert {name:John} again -> " + (second ? "ok" : "rejected (identical pair).");
}

static std::string DemoGrow(Dictionary& dictionary)
{
    int startCapacity = Capacity(dictionary);
    int added = 0;
    for (int i = 1; i <= 1000 && Capacity(dictionary) == startCapacity; ++i)
    {
        std::string key = "key" + std::to_string(i);
        if (dictionary.SetValue(key, "value" + std::to_string(i)))
        {
            ++added;
        }
    }
    return "Added " + std::to_string(added) + " pairs (key1, key2, ...)." +
           (Capacity(dictionary) == startCapacity ? " Capacity did not change."
                                                  : DescribeRehash(startCapacity, Capacity(dictionary)));
}

static std::string DemoShrink(Dictionary& dictionary)
{
    int startCapacity = Capacity(dictionary);
    int removed = 0;
    for (int i = 1000; i >= 1 && Capacity(dictionary) == startCapacity; --i)
    {
        if (dictionary.RemoveKeyValue("key" + std::to_string(i)))
        {
            ++removed;
        }
    }
    if (removed == 0)
    {
        return "No 'keyN' pairs found. Run the grow scenario first.";
    }
    return "Removed " + std::to_string(removed) + " pairs (key..., from the last)." +
           (Capacity(dictionary) == startCapacity ? " Capacity did not change (load factor is not low enough)."
                                                  : DescribeRehash(startCapacity, Capacity(dictionary)));
}

void DemoMenu(Dictionary& dictionary, HashTable& table)
{
    std::string message;
    while (true)
    {
        ClearScreen();
        PrintDictionaryState(dictionary);
        std::cout << "\n";
        PrintHashTableState(table);
        std::cout << "\n=== Demonstration Scenarios ===\n"
                  << "1. Add sample key-value pairs to Dictionary\n"
                  << "2. Remove keys 'age', 'city' from Dictionary\n"
                  << "3. Find value by key 'name' in Dictionary\n"
                  << "4. Duplicate keys in Hash Table (collision chain)\n"
                  << "5. Duplicate key in Dictionary (error)\n"
                  << "6. Duplicate key-value pair in Hash Table\n"
                  << "7. Grow Dictionary until rehash\n"
                  << "8. Shrink Dictionary until rehash\n"
                  << "9. Back to Main Menu\n\n";
        PrintMessage(message);
        switch (ReadChoice(1, 9, message))
        {
        case 1: message = DemoLoadSample(dictionary); break;
        case 2: message = DemoRemoveSample(dictionary); break;
        case 3: message = DemoFindSample(dictionary); break;
        case 4: message = DemoDuplicateKeysInTable(table); break;
        case 5: message = DemoDuplicateKeyInDictionary(dictionary); break;
        case 6: message = DemoDuplicatePairInTable(table); break;
        case 7: message = DemoGrow(dictionary); break;
        case 8: message = DemoShrink(dictionary); break;
        case 9: return;
        }
    }
}
