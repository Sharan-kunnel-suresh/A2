#include "Selection.hpp"
#include <cmath>

void Selection::add(int code, const MotorcycleSpec& spec, double price,
    std::chrono::year_month_day release_date, bool sold)
{
    if (get_count() < _max_count)
    {
        Motorcycle new_item{ code, spec, price, release_date, sold };

        Motorcycle found = search(new_item);

        if (found.get_code() == 0)
        {
            _items.push_back(new_item);
        }
    }
}
Motorcycle Selection::search(const Motorcycle& query) const
{
    for (const auto& item : _items)
    {
        if (0 != query.get_code()
            && query.get_code() != item.get_code())
            continue;

        if (!query.get_spec().get_model().empty()
            && query.get_spec().get_model() != item.get_spec().get_model())
            continue;

        if (0 != query.get_spec().get_model_year()
            && query.get_spec().get_model_year() != item.get_spec().get_model_year())
            continue;

        if (query.get_spec().get_type() != MotorcycleSpec::Type::ANY
            && query.get_spec().get_type() != item.get_spec().get_type())
            continue;

        constexpr double eps{ 0.005 };
        if (0.0 != query.get_price()
            && eps < std::abs(query.get_price() - item.get_price()))
            continue;

        if (query.get_release_date().ok()
            && item.get_release_date().ok()
            && query.get_release_date() != item.get_release_date())
            continue;

        if (query.get_sold() != item.get_sold())
            continue;

        return item;
    }

    return Motorcycle{};
}

Motorcycle Selection::search(const MotorcycleSpec& spec) const
{
    for (size_t i = 0; i < _items.size(); ++i)
    {
        const auto& current = _items[i];

        bool ok = true;

        if (!spec.get_model().empty())
        {
            if (spec.get_model() != current.get_spec().get_model())
                ok = false;
        }

        if (spec.get_model_year() != 0)
        {
            if (spec.get_model_year() != current.get_spec().get_model_year())
                ok = false;
        }

        if (spec.get_type() != MotorcycleSpec::Type::ANY)
        {
            if (spec.get_type() != current.get_spec().get_type())
                ok = false;
        }

        if (ok)
            return current;
    }

    return Motorcycle{};
}