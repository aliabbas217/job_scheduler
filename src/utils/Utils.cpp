/**
 * @file Utils.cpp
 * @brief Implementation of general utility functions
 * @size ~90 lines
 * @dependencies Utils.h
 * @related Constants.h
 * 
 * PURPOSE: Implements common helper functions
 * SCOPE: Screen operations, time utilities, formatting
 * SIZE LIMIT: 100 lines
 */

#include "Utils.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <chrono>

namespace Utils {

void clearScreen() {
    // ANSI escape code for clearing screen (works on Linux/Unix)
    std::cout << "\033[2J\033[1;1H";
}

void pauseExecution() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore();
    std::cin.get();
}

std::string getCurrentTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);
    
    std::ostringstream oss;
    oss << std::put_time(localTime, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

int generateTimestampId() {
    // Use milliseconds since epoch for unique ID
    auto now = std::chrono::system_clock::now();
    auto duration = now.time_since_epoch();
    auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
    
    // Return last 9 digits to keep it manageable
    return static_cast<int>(millis % 1000000000);
}

std::string formatTime(int seconds) {
    if (seconds < 60) {
        return std::to_string(seconds) + " second" + (seconds != 1 ? "s" : "");
    }
    
    int minutes = seconds / 60;
    int remainingSeconds = seconds % 60;
    
    std::string result = std::to_string(minutes) + " minute" + (minutes != 1 ? "s" : "");
    
    if (remainingSeconds > 0) {
        result += " " + std::to_string(remainingSeconds) + " second" + 
                  (remainingSeconds != 1 ? "s" : "");
    }
    
    return result;
}

std::string trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) {
        return "";
    }
    
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

std::string separator(int width, char ch) {
    return std::string(width, ch);
}

} // namespace Utils
