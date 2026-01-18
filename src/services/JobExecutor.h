/**
 * @file JobExecutor.h
 * @brief Job execution service - runs shell commands
 * @size ~50 lines
 * @dependencies Job.h
 */

#pragma once

#include "../entities/Job.h"
#include <string>

struct ExecutionResult {
    int exitCode;
    std::string output;
    bool success;
};

class JobExecutor {
public:
    JobExecutor();

    /**
     * @brief Executes a job's command and updates job status
     * @param job Reference to job to execute
     * @return ExecutionResult with exit code and output
     */
    ExecutionResult execute(Job& job);

private:
    /**
     * @brief Runs a shell command and captures output
     * @param command Command to run
     * @return ExecutionResult
     */
    ExecutionResult runCommand(const std::string& command);
};
