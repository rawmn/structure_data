#include "Dictionary.h"
#include <stdexcept>

Dictionary::Dictionary() : _hashTable(new HashTable())
{
}

Dictionary::~Dictionary()
{
    delete _hashTable;
}

bool Dictionary::SetValue(const std::string& key, const std::string& value)
{
    if (HasKey(key))
    {
        return false;
    }
    return _hashTable->Insert(key, value);
}

std::string Dictionary::GetValue(const std::string& key) const
{
    std::string value;
    if (!_hashTable->Find(key, value))
    {
        throw std::out_of_range("Key not found: " + key);
    }
    return value;
}

bool Dictionary::RemoveKeyValue(const std::string& key)
{
    return _hashTable->Remove(key);
}

bool Dictionary::HasKey(const std::string& key) const
{
    std::string value;
    return _hashTable->Find(key, value);
}

int Dictionary::GetSize() const
{
    return _hashTable->GetSize();
}

void Dictionary::Clear()
{
    _hashTable->Clear();
}

const HashTable* Dictionary::GetHashTable() const
{
    return _hashTable;
}
