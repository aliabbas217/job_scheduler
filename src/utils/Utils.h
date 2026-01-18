/**
 * @file Utils.h
 * @brief General utility function declarations
 * @size ~50 lines
 * @dependencies None
 * @related Utils.cpp
 * 
 * PURPOSE: Common helper functions used across the application
 * SCOPE: Screen operations, time utilities, formatting
 * SIZE LIMIT: 60 lines
 */

#pragma once

#include <string>
#include <ctime>

namespace Utils {
    /**
     * @brief Clears the terminal screen
     */
    void clearScreen();

    /**
     * @brief Pauses execution until user presses Enter
     */
    void pauseExecution();

    /**
     * @brief Gets current timestamp as string
     * @return Formatted timestamp string (YYYY-MM-DD HH:MM:SS)
     */
    std::string getCurrentTimestamp();

    /**
     * @brief Generates a unique ID based on current timestamp
     * @return Unique integer ID based on time
     */
    int generateTimestampId();

    /**
     * @brief Formats seconds into readable time string
     * @param seconds Time in seconds
     * @return Formatted string (e.g., "5 seconds", "1 minute 30 seconds")
     */
    std::string formatTime(int seconds);

    /**
     * @brief Trims whitespace from both ends of a string
     * @param str Input string
     * @return Trimmed string
     */
    std::string trim(const std::string& str);

    /**
     * @brief Creates a horizontal separator line
     * @param width Width of the line
     * @param ch Character to use
     * @return Separator string
     */
    std::string separator(int width = 60, char ch = '-');
}
