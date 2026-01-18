/**
 * @file Display.h
 * @brief Display/formatting utility declarations
 * @size ~60 lines
 * @dependencies Job.h, Constants.h
 * @related Menu.h, QueueManager.h
 * 
 * PURPOSE: Handles all console output formatting
 * SCOPE: UI presentation only, no logic
 * SIZE LIMIT: 70 lines
 */

#pragma once

#include "../entities/Job.h"
#include "../utils/Constants.h"

#include <vector>
#include <string>

/**
 * @class Display
 * @brief Static utility class for console output formatting
 * 
 * Provides consistent formatting for:
 * - Job display
 * - Queue visualization
 * - Messages and errors
 * - Headers and separators
 */
class Display {
public:
    // === Job Display ===
    
    /**
     * @brief Displays a single job's details
     * @param job Job to display
     */
    static void showJob(const Job& job);

    /**
     * @brief Displays all jobs in a formatted table
     * @param jobs Vector of jobs to display
     */
    static void showQueue(const std::vector<Job>& jobs);

    /**
     * @brief Displays job status update
     * @param job Job with updated status
     */
    static void showJobStatus(const Job& job);

    // === Messages ===
    
    /**
     * @brief Displays an informational message
     * @param message Message text
     */
    static void showMessage(const std::string& message);

    /**
     * @brief Displays an error message
     * @param error Error text
     */
    static void showError(const std::string& error);

    /**
     * @brief Displays a success message
     * @param message Success text
     */
    static void showSuccess(const std::string& message);

    // === Formatting ===
    
    /**
     * @brief Displays a header with title
     * @param title Header text
     */
    static void showHeader(const std::string& title);

    /**
     * @brief Displays a horizontal separator
     */
    static void showSeparator();
};
