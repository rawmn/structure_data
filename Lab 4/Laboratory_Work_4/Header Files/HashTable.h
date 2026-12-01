#pragma once
#include <string>
#include "KeyValuePair.h"

//! \brief Хеш-таблица с разрешением коллизий методом цепочек.
//! Хеш-функция - прямой метод Пирсона.
//! Одинаковые ключи с разными значениями допускаются (лежат в одной цепочке),
//! полностью одинаковые пары "ключ-значение" не добавляются.
struct HashTable
{
private:
    //! \brief Начальная вместимость по умолчанию.
    static const int DefaultCapacity = 8;
    //! \brief Порог коэффициента заполнения, при превышении которого таблица увеличивается.
    static constexpr double MaxLoadFactor = 0.75;
    //! \brief Порог коэффициента заполнения, ниже которого таблица уменьшается.
    static constexpr double MinLoadFactor = 0.25;

    //! \brief Массив голов цепочек.
    KeyValuePair** _buckets;
    //! \brief Вместимость (число ячеек).
    int _capacity;
    //! \brief Минимальная вместимость (до неё таблица не сжимается).
    int _minCapacity;
    //! \brief Количество пар "ключ-значение".
    int _size;

public:
    //! \brief Таблица с вместимостью по умолчанию.
    HashTable();

    //! \brief Таблица с заданной начальной вместимостью (> 0).
    HashTable(int initialCapacity);

    //! \brief Освобождает память.
    ~HashTable();

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    //! \brief Количество пар в таблице.
    int GetSize() const;

    //! \brief Вместимость таблицы.
    int GetCapacity() const;

    //! \brief Коэффициент заполнения (size / capacity).
    double GetLoadFactor() const;

    //! \brief Голова цепочки ячейки index (nullptr, если ячейка пуста).
    KeyValuePair* GetBucket(int index) const;

    //! \brief Вставляет пару. При необходимости выполняет перехеширование.
    //! \return false, если такая же пара (key и value) уже есть или не хватило памяти.
    bool Insert(const std::string& key, const std::string& value);

    //! \brief Ищет значение по ключу (первое в цепочке).
    //! \return true, если ключ найден.
    bool Find(const std::string& key, std::string& value) const;

    //! \brief Удаляет первую пару с данным ключом. При необходимости уменьшает таблицу.
    //! \return true, если пара была найдена и удалена.
    bool Remove(const std::string& key);

    //! \brief Удаляет все пары и возвращает минимальную вместимость.
    void Clear();

    //! \brief Перехеширование: создает таблицу новой вместимости и переносит в неё пары.
    //! \param capacity Новая вместимость (> 0).
    //! \return false при нехватке памяти или неверной вместимости.
    bool Resize(int capacity);

    //! \brief Хеш строки (прямой метод Пирсона, 4 байта).
    int HashFunction(const std::string& key) const;

    //! \brief Индекс ячейки для ключа при текущей вместимости.
    int GetIndex(const std::string& key) const;

private:
    //! \brief Создает пустой массив ячеек.
    bool Initialize(int capacity);

    //! \brief Удаляет все пары и массив ячеек.
    void Destroy();
};
