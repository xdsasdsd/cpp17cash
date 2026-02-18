#include "../include/cache.h"
#include <stdexcept>


namespace cpp17database {
    LRUCache::LRUCache(std::size_t capacity) : capacity_{capacity} {
        if (capacity_ == 0) {
            throw std::invalid_argument("lru кэш должен быть хотя бы 1");

        }
        if (capacity_ > kMaxCapacity) {
            throw std::invalid_argument{"превышен объём кэша"};
        }
        // throw конструкция, потому что создаваемые order и index надо чистить вручную
        index_.reserve(capacity_); // резерв мапа для итератора

        // созданные поля, не отображенные здесь - order, capacity, index (сам объект кэша и хеш-таблица)
    } // конструктор для созданя кеша

    std::optional<std::string> LRUCache::get(int key) {
            if (index_.count(key) && index_.find(key) != index_.end()) {
                IndexIterator  it = index_.find(key); // сначала выполняется проверка на существование ключа, если он существует, то проверка на его валидность
                touch(it->second); // тоуч определена ниже, перемещение элемента в начало очереди
                return it->second->second;
            }
            else {
                return std::nullopt; // в противном случае возврат void значения
            }
    } // реализация функции для получения значения по ключу из кеша // корявое использование count, я забыл что contains только на 20 версии

    bool LRUCache::put(int key, const std::string& value) {
        IndexIterator it = index_.find(key);
        if (it != index_.end()) {  // проверка на существование ключа и его валидность
             // первый сценарий - ключ найден и существует
            it->second->second = value; // простая замена значения по ключу
            touch(it->second); // актуализация
            return true; // операция успешна = true
        }
        else {
            // сценариц 2: ключа не существует
            if (order_.size() == capacity_) { // проверка на переполненность буфера, переполнен = сброс элемента
                erase(order_.back().first); // очистка последнего элемента в случае переполнения
            }
            order_.emplace_front(key, value); // добавление элемента в начало кеша
            index_[key] = order_.begin(); // копирование ключа элемента в хеш таблицу и добавление к ней итератора
            return true;
        }
        return false; // операция не удалась по тем или иным причин ам
    }
    // реализация функции для помещения значения в кеш

    std::size_t LRUCache::size() const noexcept {
        return order_.size();
    } // реализация функции получения размера кеша

    void LRUCache::clear() noexcept {
        order_.clear();
        index_.clear();
    } // реализация очистки кеша

    void LRUCache::touch(ListIterator it) {
        order_.splice(order_.begin(), order_, it);
    } // реализация перемещения позиции в начало

    bool LRUCache::erase(int key) {
        IndexIterator it = index_.find(key);
        if (it == index_.end()) {
            return false;
        }
        order_.erase(it->second);   // удаляем узел из списка
        index_.erase(it);           // удаляем запись из хэш-таблицы
        return true;
    } // реализация функции удаления
}
