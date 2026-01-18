/**
 * @file JobExecutor.cpp
 * @brief Job execution service - runs shell commands using popen()
 * @size ~90 lines
 * @dependencies JobExecutor.h, Constants.h
 */

#include "JobExecutor.h"
#include "../utils/Constants.h"

#include <cstdio>
#include <array>
#include <memory>
#include <iostream>
#include <sys/wait.h>

JobExecutor::JobExecutor() {}

ExecutionResult JobExecutor::execute(Job& job) {
    // Mark job as running
    job.start();
    
    std::cout << "\n[RUNNING] " << job.getName() << std::endl;
    std::cout << "Command: " << job.getCommand() << std::endl;
    std::cout << std::string(40, '-') << std::endl;
    
    // Execute the command
    ExecutionResult result = runCommand(job.getCommand());
    
    // Update job with results
    if (result.success && result.exitCode == 0) {
        job.complete(result.exitCode, result.output);
        std::cout << "[COMPLETED] Exit code: 0" << std::endl;
    } else {
        job.fail(result.exitCode, result.output);
        std::cout << "[FAILED] Exit code: " << result.exitCode << std::endl;
    }
    
    // Show output if any
    if (!result.output.empty()) {
        std::cout << "\nOutput:\n" << result.output;
        if (result.output.back() != '\n') std::cout << std::endl;
    }
    
    return result;
}

ExecutionResult JobExecutor::runCommand(const std::string& command) {
    ExecutionResult result;
    result.exitCode = -1;
    result.success = false;
    result.output = "";
    
    // Redirect stderr to stdout to capture all output
    std::string fullCommand = command + " 2>&1";
    
    // Open pipe to command
    FILE* pipe = popen(fullCommand.c_str(), "r");
    
    if (!pipe) {
        result.output = "Error: Failed to execute command";
        result.exitCode = -1;
        return result;
    }
    
    // Read output
    std::array<char, 256> buffer;
    while (fgets(buffer.data(), buffer.size(), pipe) != nullptr) {
        result.output += buffer.data();
        
        // Limit output size
        if (result.output.size() > static_cast<size_t>(Config::MAX_OUTPUT_LENGTH)) {
            result.output += "\n... (output truncated)";
            break;
        }
    }
    
    // Get exit code
    int status = pclose(pipe);
    if (WIFEXITED(status)) {
        result.exitCode = WEXITSTATUS(status);
    } else {
        result.exitCode = -1;
    }
    result.success = true;
    
    return result;
}
