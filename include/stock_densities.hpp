#pragma once
#include <string>

void set_density_path(const std::string& set_path);
double get_density(const std::string& f, double percentage);
double ask_density(const std::string& f, double percentage);