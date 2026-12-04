#pragma once
#ifndef PHARMACY_REPOSITORY_H
#define PHARMACY_REPOSITORY_H

#include <algorithm>
#include <functional>
#include <memory>
#include <stdexcept>
#include <vector>

namespace Storage {

    // Шаблонный репозиторий для управления коллекцией объектов в памяти
    template <typename T>
    class Repository {
    private:
        std::vector<T> items_;

    public:
        Repository() = default;
        ~Repository() = default;

        void add(const T& item) {
            items_.push_back(item);
        }

        void add(T&& item) {
            items_.push_back(std::move(item));
        }

        size_t removeIf(const std::function<bool(const T&)>& predicate) {
            size_t oldSize = items_.size();
            auto newEnd = std::remove_if(items_.begin(), items_.end(), predicate);
            items_.erase(newEnd, items_.end());
            return oldSize - items_.size();
        }

        T* findFirst(const std::function<bool(const T&)>& predicate) {
            auto it = std::find_if(items_.begin(), items_.end(), predicate);
            if (it != items_.end()) {
                return &(*it);
            }
            return nullptr;
        }

        const T* findFirst(const std::function<bool(const T&)>& predicate) const {
            auto it = std::find_if(items_.begin(), items_.end(), predicate);
            if (it != items_.end()) {
                return &(*it);
            }
            return nullptr;
        }

        std::vector<T> findAll(const std::function<bool(const T&)>& predicate) const {
            std::vector<T> result;
            for (const auto& item : items_) {
                if (predicate(item)) {
                    result.push_back(item);
                }
            }
            return result;
        }

        void sortBy(const std::function<bool(const T&, const T&)>& comparator) {
            std::sort(items_.begin(), items_.end(), comparator);
        }

        inline std::vector<T>& getAll() noexcept { return items_; }
        inline const std::vector<T>& getAll() const noexcept { return items_; }

        inline size_t size() const noexcept { return items_.size(); }
        inline bool empty() const noexcept { return items_.empty(); }
        inline void clear() noexcept { items_.clear(); }

        T& at(size_t index) {
            if (index >= items_.size()) {
                throw std::out_of_range("Индекс выходит за пределы репозитория.");
            }
            return items_[index];
        }

        const T& at(size_t index) const {
            if (index >= items_.size()) {
                throw std::out_of_range("Индекс выходит за пределы репозитория.");
            }
            return items_[index];
        }
    };

} 

#endif 