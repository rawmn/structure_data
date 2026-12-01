#pragma once
#include "Dictionary.h"

//! \brief Печатает состояние словаря и его хеш-таблицы.
void PrintDictionaryState(const Dictionary& dictionary);

//! \brief Меню работы со словарём.
void DictionaryMenu(Dictionary& dictionary);
