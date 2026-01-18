/**
 * @file Job.h
 * @brief Job entity class declaration - executes shell commands
 * @size ~80 lines
 * @dependencies Constants.h
 */

#pragma once

#include "../utils/Constants.h"
#include <string>

class Job {
public:
    Job(int id, const std::string& name, const std::string& command);
    Job();

    // Getters
    int getId() const;
    std::string getName() const;
    std::string getCommand() const;
    JobConstants::JobStatus getStatus() const;
    std::string getStatusString() const;
    int getExitCode() const;
    std::string getOutput() const;

    // Setters
    void setStatus(JobConstants::JobStatus status);
    void setExitCode(int code);
    void setOutput(const std::string& output);

    // State Transitions
    void start();
    void complete(int exitCode, const std::string& output);
    void fail(int exitCode, const std::string& error);

    // Serialization
    std::string serialize() const;
    static Job deserialize(const std::string& data);

private:
    int m_jobId;
    std::string m_jobName;
    std::string m_command;
    JobConstants::JobStatus m_status;
    int m_exitCode;
    std::string m_output;
};
