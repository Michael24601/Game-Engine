
#ifndef UTIL_H
#define UTIL_H

#include "precision.h"
#include <random>
#include <filesystem>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <sstream>

namespace pe {

    int generateRandomNumber(int min, int max);

    real generateRandomNumber(real min, real max);

    std::ofstream createLogFile(std::string& folder);
}

#endif
