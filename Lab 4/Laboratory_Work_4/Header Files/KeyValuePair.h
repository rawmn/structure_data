#pragma once
#include <string>

//! \brief Пара "ключ-значение" (одновременно узел цепочки в хеш-таблице).
struct KeyValuePair
{
private:
    //! \brief Ключ.
    std::string _key;
    //! \brief Значение.
    std::string _value;
    //! \brief Следующая пара в цепочке (nullptr, если последняя).
    KeyValuePair* _next;

public:
    //! \brief Создает пару "ключ-значение".
    //! \param key Ключ.
    //! \param value Значение.
    KeyValuePair(const std::string& key, const std::string& value);

    //! \brief Возвращает ключ.
    const std::string& GetKey() const;

    //! \brief Возвращает значение.
    const std::string& GetValue() const;

    //! \brief Устанавливает значение.
    void SetValue(const std::string& value);

    //! \brief Возвращает следующую пару в цепочке.
    KeyValuePair* GetNext() const;

    //! \brief Устанавливает следующую пару в цепочке.
    void SetNext(KeyValuePair* next);
};
