/**
 * @file Validator.cpp
 * @brief Implementation of input validation functions
 * @size ~70 lines
 * @dependencies Validator.h, Constants.h
 */

#include "Validator.h"
#include "Constants.h"
#include "Utils.h"

#include <sstream>

namespace Validator {

bool isValidJobName(const std::string& name) {
    std::string trimmedName = Utils::trim(name);
    
    if (trimmedName.length() < static_cast<size_t>(Config::MIN_COMMAND_LENGTH)) {
        return false;
    }
    
    if (trimmedName.length() > static_cast<size_t>(Config::MAX_COMMAND_LENGTH)) {
        return false;
    }
    
    return true;
}

bool isValidCommand(const std::string& command) {
    std::string trimmedCmd = Utils::trim(command);
    
    if (trimmedCmd.length() < static_cast<size_t>(Config::MIN_COMMAND_LENGTH)) {
        return false;
    }
    
    if (trimmedCmd.length() > static_cast<size_t>(Config::MAX_COMMAND_LENGTH)) {
        return false;
    }
    
    // Basic safety check
    if (trimmedCmd.find("rm -rf /") != std::string::npos) {
        return false;
    }
    
    return true;
}

bool isValidMenuChoice(int choice, int maxChoice) {
    return choice >= 1 && choice <= maxChoice;
}

std::string getJobNameError() {
    std::ostringstream oss;
    oss << "Job name must be between " << Config::MIN_COMMAND_LENGTH 
        << " and " << Config::MAX_COMMAND_LENGTH << " characters.";
    return oss.str();
}

std::string getCommandError() {
    std::ostringstream oss;
    oss << "Command must be between " << Config::MIN_COMMAND_LENGTH 
        << " and " << Config::MAX_COMMAND_LENGTH << " characters.";
    return oss.str();
}

} // namespace Validator
