/**
 * @file Constants.h
 * @brief Defines enums, constants and configuration values for the Job Queue System
 * @size ~60 lines
 * @dependencies None
 * @related All modules use these constants
 */

#pragma once

#include <string>

namespace JobConstants {
    enum class JobStatus {
        WAITING,    // Job is in queue, waiting to be executed
        RUNNING,    // Job is currently being executed
        COMPLETED,  // Job finished successfully
        FAILED      // Job execution failed
    };

    inline std::string getStatusString(JobStatus status) {
        switch (status) {
            case JobStatus::WAITING:   return "Waiting";
            case JobStatus::RUNNING:   return "Running";
            case JobStatus::COMPLETED: return "Completed";
            case JobStatus::FAILED:    return "Failed";
            default:                   return "Unknown";
        }
    }
}

namespace Config {
    const int MAX_QUEUE_SIZE = 100;
    const int MIN_COMMAND_LENGTH = 1;
    const int MAX_COMMAND_LENGTH = 500;
    const int MAX_OUTPUT_LENGTH = 4096;
    const std::string DATA_FILE = "queue_data.txt";
    const int DISPLAY_WIDTH = 70;
}
