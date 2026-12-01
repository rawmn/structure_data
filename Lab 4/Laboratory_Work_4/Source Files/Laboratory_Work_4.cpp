#include <memory>
#include "Dictionary.h"
#include "HashTable.h"
#include "IODictionary.h"
#include "IOHashTable.h"
#include "IODemo.h"
#include "IOUtils.h"

int main()
{
    Dictionary dictionary;
    std::unique_ptr<HashTable> table(new HashTable());
    std::string message;

    while (true)
    {
        ClearScreen();
        std::cout << "Dictionary: " << dictionary.GetSize() << " entries (table "
                  << dictionary.GetHashTable()->GetSize() << "/" << dictionary.GetHashTable()->GetCapacity()
                  << ") | Hash Table: " << table->GetSize() << "/" << table->GetCapacity() << "\n";
        std::cout << "\n=== Main Menu ===\n"
                  << "1. Dictionary\n2. Hash Table\n3. Demonstration scenarios\n4. Exit\n\n";
        PrintMessage(message);
        switch (ReadChoice(1, 4, message))
        {
        case 1:
            DictionaryMenu(dictionary);
            break;
        case 2:
            HashTableMenu(table);
            break;
        case 3:
            DemoMenu(dictionary, *table);
            break;
        case 4:
            return 0;
        }
    }
}
