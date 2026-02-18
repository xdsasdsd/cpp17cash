#pragma once

#include <cstddef>
#include <list>
#include <optional>
#include <string>
#include <unordered_map>


// least recently used cash
// int - ключ, значение - строка
//  при переполнении вытесняется самый неактуаль ный элемент, макс объём в строчке ниже

namespace cpp17database {
    class LRUCache {
    public:
        static constexpr std::size_t kMaxCapacity = 10000; // максимальный объём кэша
        explicit LRUCache(std::size_t capacity); // задать объём кэша
        std::optional<std::string> get(int key); // получить элемент из кэша по ключу, после получения становится most recently used
        bool put(int key, const std::string& value); // положить элемент в кэш по ключу, если кеш полон - вытесняет leastr recently used элем
        std::size_t size() const noexcept; // текущее количество елементов
        void clear() noexcept; // очситка кеша
        using Entry = std::pair<int, std::string>; // пара ключ-значение для кеша
        using ListType = std::list<Entry>; // сам кэш, представленный в виде листа, сам лист выбран из-за отсутствия инвалидации итераторов и быстрых перемещений узлов
        using ListIterator = ListType::iterator; // итератор для кеша
        using IndexIterator = std::unordered_map<int,ListIterator>::iterator; // псевдоним для итератора
        void touch(ListIterator it); // перемещает узел (элемент) списка из текущей позиции в  начало
        std::size_t capacity_; // беззнаковая переменная для объёма кеша
        ListType order_; // переменная, представляющая кеш
        std::unordered_map<int, ListIterator> index_; // мап для хранения индекса итератора
        bool erase(int key); // функция удаления элемента
    };
}