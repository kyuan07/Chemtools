#pragma once
#include <string>

double si_units(const std::string& unit, const std::string& expected_unit);
std::string add_default_unit(const std::string& value, const std::string& unit);