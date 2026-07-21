
#include "util.h"

using namespace pe;


int pe::generateRandomNumber(int min, int max) {

    /*
        The random deviceand rng can be reused, which speeds up the
        function.
    */
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_int_distribution<int> distribution(min, max);
    return distribution(gen);
}


real pe::generateRandomNumber(real min, real max) {

    /*
        The random deviceand rng can be reused, which speeds up the
        function.
    */
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_real_distribution<real> distribution(min, max);
    return distribution(gen);
}


std::ofstream pe::createLogFile(std::string& folder){
    namespace fs = std::filesystem;

    // Create Logs directory
    fs::create_directories(folder);

    // Current time
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);

    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &time);
#else
    localtime_r(&time, &tm);
#endif

    // Format filename
    std::stringstream filename;
    filename << folder << "/engine_"
             << std::put_time(&tm, "%Y-%m-%d_%H-%M-%S")
             << ".log";

    return std::ofstream(filename.str());
}