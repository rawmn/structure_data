#include "HashTable.h"
#include <new>

static unsigned char PearsonTable(unsigned int i)
{
    return static_cast<unsigned char>((167u * (i & 255u) + 13u) & 255u);
}

HashTable::HashTable()
    : _buckets(nullptr), _capacity(0), _minCapacity(DefaultCapacity), _size(0)
{
    Initialize(DefaultCapacity);
}

HashTable::HashTable(int initialCapacity)
    : _buckets(nullptr), _capacity(0), _minCapacity(initialCapacity > 0 ? initialCapacity : DefaultCapacity), _size(0)
{
    Initialize(_minCapacity);
}

HashTable::~HashTable()
{
    Destroy();
}

int HashTable::GetSize() const { return _size; }

int HashTable::GetCapacity() const { return _capacity; }

double HashTable::GetLoadFactor() const
{
    return _capacity == 0 ? 0.0 : static_cast<double>(_size) / _capacity;
}

KeyValuePair* HashTable::GetBucket(int index) const
{
    if (index < 0 || index >= _capacity)
    {
        return nullptr;
    }
    return _buckets[index];
}

int HashTable::HashFunction(const std::string& key) const
{
    unsigned int result = 0;
    // 4 прохода Пирсона с разным начальным байтом дают 32-битный хеш.
    for (unsigned int j = 0; j < 4; ++j)
    {
        unsigned char h;
        if (key.empty())
        {
            h = PearsonTable(j);
        }
        else
        {
            h = PearsonTable(static_cast<unsigned char>(key[0]) + j);
            for (std::size_t i = 1; i < key.size(); ++i)
            {
                h = PearsonTable(h ^ static_cast<unsigned char>(key[i]));
            }
        }
        result = (result << 8) | h;
    }
    return static_cast<int>(result & 0x7FFFFFFFu);
}

int HashTable::GetIndex(const std::string& key) const
{
    return HashFunction(key) % _capacity;
}

bool HashTable::Initialize(int capacity)
{
    if (capacity <= 0)
    {
        return false;
    }
    KeyValuePair** buckets = new (std::nothrow) KeyValuePair*[capacity];
    if (buckets == nullptr)
    {
        return false;
    }
    for (int i = 0; i < capacity; ++i)
    {
        buckets[i] = nullptr;
    }
    _buckets = buckets;
    _capacity = capacity;
    _size = 0;
    return true;
}

void HashTable::Destroy()
{
    if (_buckets != nullptr)
    {
        for (int i = 0; i < _capacity; ++i)
        {
            KeyValuePair* node = _buckets[i];
            while (node != nullptr)
            {
                KeyValuePair* next = node->GetNext();
                delete node;
                node = next;
            }
        }
        delete[] _buckets;
        _buckets = nullptr;
    }
    _capacity = 0;
    _size = 0;
}

bool HashTable::Insert(const std::string& key, const std::string& value)
{
    int index = GetIndex(key);
    KeyValuePair* last = nullptr;
    for (KeyValuePair* node = _buckets[index]; node != nullptr; node = node->GetNext())
    {
        if (node->GetKey() == key && node->GetValue() == value)
        {
            return false;
        }
        last = node;
    }

    KeyValuePair* pair = new (std::nothrow) KeyValuePair(key, value);
    if (pair == nullptr)
    {
        return false;
    }
    if (last == nullptr)
    {
        _buckets[index] = pair;
    }
    else
    {
        last->SetNext(pair);
    }
    ++_size;

    if (GetLoadFactor() > MaxLoadFactor)
    {
        Resize(_capacity * 2);
    }
    return true;
}

bool HashTable::Find(const std::string& key, std::string& value) const
{
    for (KeyValuePair* node = _buckets[GetIndex(key)]; node != nullptr; node = node->GetNext())
    {
        if (node->GetKey() == key)
        {
            value = node->GetValue();
            return true;
        }
    }
    return false;
}

bool HashTable::Remove(const std::string& key)
{
    int index = GetIndex(key);
    KeyValuePair* prev = nullptr;
    for (KeyValuePair* node = _buckets[index]; node != nullptr; prev = node, node = node->GetNext())
    {
        if (node->GetKey() == key)
        {
            if (prev == nullptr)
            {
                _buckets[index] = node->GetNext();
            }
            else
            {
                prev->SetNext(node->GetNext());
            }
            delete node;
            --_size;

            if (_capacity / 2 >= _minCapacity && GetLoadFactor() < MinLoadFactor)
            {
                Resize(_capacity / 2);
            }
            return true;
        }
    }
    return false;
}

void HashTable::Clear()
{
    Destroy();
    Initialize(_minCapacity);
}

bool HashTable::Resize(int capacity)
{
    if (capacity <= 0)
    {
        return false;
    }
    KeyValuePair** newBuckets = new (std::nothrow) KeyValuePair*[capacity];
    if (newBuckets == nullptr)
    {
        return false;
    }
    for (int i = 0; i < capacity; ++i)
    {
        newBuckets[i] = nullptr;
    }

    KeyValuePair** oldBuckets = _buckets;
    int oldCapacity = _capacity;

    _buckets = newBuckets;
    _capacity = capacity;

    for (int i = 0; i < oldCapacity; ++i)
    {
        KeyValuePair* node = oldBuckets[i];
        while (node != nullptr)
        {
            KeyValuePair* next = node->GetNext();
            node->SetNext(nullptr);

            int index = GetIndex(node->GetKey());
            if (_buckets[index] == nullptr)
            {
                _buckets[index] = node;
            }
            else
            {
                KeyValuePair* tail = _buckets[index];
                while (tail->GetNext() != nullptr)
                {
                    tail = tail->GetNext();
                }
                tail->SetNext(node);
            }
            node = next;
        }
    }
    delete[] oldBuckets;
    return true;
}
