#pragma once

#include <string>
#include <chrono>

class MotorcycleSpec
{
public:
    enum class Type { ANY, SPORT, CRUISER, TOURING, OFFROAD };

    static constexpr std::string_view Type_str[]{
        "Any", "Sport", "Cruiser", "Touring", "Offroad"
    };

    MotorcycleSpec() = default;
    MotorcycleSpec(std::string model, unsigned short year, Type type);

    std::string_view get_type_str() const { return Type_str[(size_t)_type]; }
    unsigned short get_model_year() const { return _year; }
    Type get_type() const { return _type; }
    std::string get_model() const { return _model; }

private:
    std::string _model{};
    unsigned short _year{};
    Type _type{ Type::ANY };
};

class Motorcycle
{
public:
    Motorcycle() = default;

    Motorcycle(int code, const MotorcycleSpec& spec, double price,
        std::chrono::year_month_day release_date, bool sold);

    int get_code() const { return _code; }
    const MotorcycleSpec& get_spec() const { return _spec; }
    double get_price() const { return _price; }
    std::chrono::year_month_day get_release_date() const { return _release_date; }
    bool get_sold() const { return _sold; }

private:
    int _code{};
    MotorcycleSpec _spec;
    double _price{};
    std::chrono::year_month_day _release_date{};
    bool _sold{};
};