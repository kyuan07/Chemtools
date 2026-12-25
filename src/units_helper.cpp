#include <cctype>
#include <format>
#include <stdexcept>
#include <string>
#include "units_helper.hpp"
#include <cctype>

double si_units(const std::string& value, const std::string& expected_unit) {
    size_t pos = 0;
    double number = std::stod(value, &pos);
    std::string rest = value.substr(pos);
    if (rest.empty()) return number;
    if (!rest.ends_with(expected_unit)) throw std::runtime_error(std::format("{} is not a valid unit, expected {}", rest.back(), expected_unit));

    std::string prefix = rest.substr(0, rest.size()-expected_unit.size());
    if (prefix.empty()) return number;
    if (prefix.size() != 1) throw std::runtime_error(std::format("{} is not a valid prefix", prefix));

    switch (prefix[0]) {
        case 'n': return number * 1e-9;
        case 'u': return number * 1e-6;
        case 'm': return number * 1e-3;
        case 'k': return number * 1e3;
        case 'M': return number * 1e6;
        case 'G': return number * 1e9;
        case 'T': return number * 1e12;
        default: throw std::runtime_error(std::format("{} is not a valid prefix (nano to tera)", prefix));
    }    
}

std::string add_default_unit(const std::string& value, const std::string& unit) {
    for (char c : value){
        if (std::isalpha(static_cast<unsigned char>(c))){
            return value;
        }
    }
    return value + unit;
}