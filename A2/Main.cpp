#include "Motorcycle.hpp"
#include "Selection.hpp"
#include <format>
#include <cassert>

#ifdef __cpp_lib_print
#include <print>
#else
#include <iostream>
#endif

void show(const Motorcycle& item)
{
    auto info{ std::format("{} '{}' {} {} {:.2f} {} {}",
        item.get_code(),
        item.get_spec().get_model(),
        item.get_spec().get_model_year(),
        item.get_spec().get_type_str(),
        item.get_price(),
        item.get_release_date().ok()
            ? std::format("{:%F}", item.get_release_date())
            : "0000-00-00",
        item.get_sold()
    ) };

#ifdef __cpp_lib_print
    std::println("= {}", info);
#else
    std::cout << "= " << info << std::endl;
#endif
}

Motorcycle max_price(const Selection& sel)
{
    if (sel.get_count() == 0) return Motorcycle{};

    Motorcycle max = sel.get(0);

    for (size_t i = 1; i < sel.get_count(); ++i)
    {
        auto item = sel.get(i);
        if (item.get_price() > max.get_price())
            max = item;
    }

    return max;
}

double avg_price(const Selection& sel)
{
    if (sel.get_count() == 0) return 0.0;

    double sum = 0.0;

    for (size_t i = 0; i < sel.get_count(); ++i)
        sum += sel.get(i).get_price();

    return sum / sel.get_count();
}

int main()
{
    Selection sel;

    MotorcycleSpec spec1("Yamaha R1", 2025, MotorcycleSpec::Type::SPORT);
    MotorcycleSpec spec2("Harley", 2026, MotorcycleSpec::Type::CRUISER);

    sel.add(1, spec1, 15000,
        std::chrono::year{ 2025 } / 8 / 18, true);

    sel.add(2, spec2, 12000,
        std::chrono::year{ 2026 } / 1 / 8, false);

    assert(sel.get_count() == 2);

    // duplicate test
    sel.add(1, spec1, 15000,
        std::chrono::year{ 2025 } / 8 / 18, true);

    assert(sel.get_count() == 2);

    // search
    Motorcycle qry{
        2,
        MotorcycleSpec("", 0, MotorcycleSpec::Type::ANY),
        0.0,
        std::chrono::year_month_day{},
        false
    };

    auto result = sel.search(qry);
    assert(result.get_code() == 2);
    show(result);

    // spec s
    auto specResult = sel.search(
        MotorcycleSpec("Harley", 2026, MotorcycleSpec::Type::CRUISER)
    );

    show(specResult);

    assert(max_price(sel).get_price() >= 12000);
    assert(avg_price(sel) > 0);

    show(max_price(sel));

    return 0;
}