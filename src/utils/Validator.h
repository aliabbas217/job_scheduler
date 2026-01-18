/**
 * @file Validator.h
 * @brief Input validation function declarations
 * @size ~45 lines
 * @dependencies Constants.h
 * @related Validator.cpp
 */

#pragma once

#include <string>

namespace Validator {
    /**
     * @brief Validates job name
     * @param name Job name to validate
     * @return true if valid, false otherwise
     */
    bool isValidJobName(const std::string& name);

    /**
     * @brief Validates shell command
     * @param command Command string to validate
     * @return true if valid, false otherwise
     */
    bool isValidCommand(const std::string& command);

    /**
     * @brief Validates menu choice
     * @param choice User menu selection
     * @param maxChoice Maximum valid choice number
     * @return true if valid, false otherwise
     */
    bool isValidMenuChoice(int choice, int maxChoice);

    /**
     * @brief Gets error message for invalid job name
     * @return Error message string
     */
    std::string getJobNameError();

    /**
     * @brief Gets error message for invalid command
     * @return Error message string
     */
    std::string getCommandError();
}
