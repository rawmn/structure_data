#pragma once
#include <memory>
#include <string>
#include "HashTable.h"

//! \brief Печатает состояние хеш-таблицы (включая пустые ячейки).
void PrintHashTableState(const HashTable& table);

//! \brief Возвращает текст о перехешировании или пустую строку, если ёмкость не менялась.
std::string DescribeRehash(int oldCapacity, int newCapacity);

//! \brief Меню работы с хеш-таблицей. Указатель передаётся по ссылке,
//! так как таблицу можно пересоздать с другой начальной вместимостью.
void HashTableMenu(std::unique_ptr<HashTable>& table);
