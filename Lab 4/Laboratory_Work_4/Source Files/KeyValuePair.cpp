#include "KeyValuePair.h"

KeyValuePair::KeyValuePair(const std::string& key, const std::string& value)
    : _key(key), _value(value), _next(nullptr)
{
}

const std::string& KeyValuePair::GetKey() const { return _key; }

const std::string& KeyValuePair::GetValue() const { return _value; }

void KeyValuePair::SetValue(const std::string& value) { _value = value; }

KeyValuePair* KeyValuePair::GetNext() const { return _next; }

void KeyValuePair::SetNext(KeyValuePair* next) { _next = next; }
