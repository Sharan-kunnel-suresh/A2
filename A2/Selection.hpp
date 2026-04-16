#pragma once

#include "Motorcycle.hpp"
#include <vector>

class Selection
{
public:
    Selection(size_t max_count = 5)
        : _max_count(max_count) {
    }

    size_t get_count() const { return _items.size(); }

    Motorcycle get(size_t i) const
    {
        return (i < get_count()) ? _items[i] : Motorcycle{};
    }

    void add(int code, const MotorcycleSpec& spec, double price,
        std::chrono::year_month_day release_date, bool sold);

    Motorcycle search(const Motorcycle& query) const;

    Motorcycle search(const MotorcycleSpec& spec) const;

private:
    std::vector<Motorcycle> _items;
    size_t _max_count{};
};