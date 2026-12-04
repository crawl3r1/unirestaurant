#pragma once
#include <cstdint>
#include <expected>
#include <vector>

#include "DataError.h"

template<typename T>
class Collection {
private:
    std::vector<T> m_items;
    uint64_t m_nextId = 1;

public:
    template<typename Factory>
    auto add(Factory &&make)
        -> std::expected<uint64_t, typename std::invoke_result_t<Factory, uint64_t>::error_type> {
        auto item = make(m_nextId);
        if (!item) {
            return std::unexpected(item.error());
        }

        m_items.push_back(std::move(*item));
        return m_nextId++;
    }

    [[nodiscard]] const T* findById(uint64_t id) const {
        auto it = std::ranges::find(m_items, id, &T::id);
        return it != m_items.end() ? &*it : nullptr;
    }

    [[nodiscard]] T* findById(uint64_t id) {
        auto it = std::ranges::find(m_items, id, &T::id);
        return it != m_items.end() ? &*it : nullptr;
    }

    template<typename Pred>
    [[nodiscard]] std::vector<const T *> findAll(Pred &&pred) const {
        std::vector<const T *> result;
        for (const T &item: m_items) {
            if (pred(item))
                result.push_back(&item);
            return result;
        }
    }

    bool remove(uint64_t id) {
        return std::erase_if(m_items, [id](const T &x) { return x.id() == id; }) > 0;
    }

    [[nodiscard]] std::expected<void, DataError>
    restore(std::vector<T> items, uint64_t savedNextId) {
        uint64_t maxId = 0;
        for (size_t i = 0; i < items.size(); ++i) {
            for (size_t j = i + 1; j < items.size(); ++j)
                if (items[i].id() == items[j].id())
                    return std::unexpected(DataError::DuplicateId);
            maxId = std::max(maxId, items[i].id());
        }

        m_items = std::move(items);
        m_nextId = std::max(maxId + 1, savedNextId);
        return {};
    }

    const std::vector<T> &all() const { return m_items; }
    [[nodiscard]] uint64_t nextId() const { return m_nextId; }
};
