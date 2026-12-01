#pragma once
#include <string>
#include "HashTable.h"

//! \brief Словарь (ключи уникальны) на основе хеш-таблицы.
struct Dictionary
{
private:
    //! \brief Хеш-таблица, в которой хранятся пары.
    HashTable* _hashTable;

public:
    //! \brief Создает пустой словарь.
    Dictionary();

    //! \brief Освобождает память.
    ~Dictionary();

    Dictionary(const Dictionary&) = delete;
    Dictionary& operator=(const Dictionary&) = delete;

    //! \brief Добавляет пару "ключ-значение".
    //! \return false, если ключ уже есть в словаре (ошибка добавления).
    bool SetValue(const std::string& key, const std::string& value);

    //! \brief Возвращает значение по ключу.
    //! \throws std::out_of_range, если ключа нет.
    std::string GetValue(const std::string& key) const;

    //! \brief Удаляет пару по ключу.
    //! \return true, если пара была удалена.
    bool RemoveKeyValue(const std::string& key);

    //! \brief Проверяет наличие ключа.
    bool HasKey(const std::string& key) const;

    //! \brief Количество пар в словаре.
    int GetSize() const;

    //! \brief Удаляет все пары.
    void Clear();

    //! \brief Доступ к хеш-таблице (только для чтения, для вывода состояния).
    const HashTable* GetHashTable() const;
};
