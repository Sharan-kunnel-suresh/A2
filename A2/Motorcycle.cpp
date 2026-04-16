#include "Motorcycle.hpp"

MotorcycleSpec::MotorcycleSpec(std::string model, unsigned short year, Type type)
    : _model{ model }
    , _year{ year }
    , _type{ type }
{
}

Motorcycle::Motorcycle(int code, const MotorcycleSpec& spec, double price,
    std::chrono::year_month_day release_date, bool sold)
    : _code{ code }
    , _spec{ spec }
    , _price{ price }
    , _release_date{ release_date }
    , _sold{ sold }
{
}