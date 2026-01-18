/**
 * @file Job.cpp
 * @brief Job entity class implementation
 * @size ~120 lines
 * @dependencies Job.h, Constants.h
 */

#include "Job.h"
#include <sstream>
#include <algorithm>

// === Constructors ===

Job::Job(int id, const std::string& name, const std::string& command)
    : m_jobId(id)
    , m_jobName(name)
    , m_command(command)
    , m_status(JobConstants::JobStatus::WAITING)
    , m_exitCode(-1)
    , m_output("") {
}

Job::Job()
    : m_jobId(0)
    , m_jobName("")
    , m_command("")
    , m_status(JobConstants::JobStatus::WAITING)
    , m_exitCode(-1)
    , m_output("") {
}

// === Getters ===

int Job::getId() const { return m_jobId; }
std::string Job::getName() const { return m_jobName; }
std::string Job::getCommand() const { return m_command; }
JobConstants::JobStatus Job::getStatus() const { return m_status; }
std::string Job::getStatusString() const { return JobConstants::getStatusString(m_status); }
int Job::getExitCode() const { return m_exitCode; }
std::string Job::getOutput() const { return m_output; }

// === Setters ===

void Job::setStatus(JobConstants::JobStatus status) { m_status = status; }
void Job::setExitCode(int code) { m_exitCode = code; }
void Job::setOutput(const std::string& output) { m_output = output; }

// === State Transitions ===

void Job::start() {
    if (m_status == JobConstants::JobStatus::WAITING) {
        m_status = JobConstants::JobStatus::RUNNING;
    }
}

void Job::complete(int exitCode, const std::string& output) {
    m_exitCode = exitCode;
    m_output = output;
    m_status = (exitCode == 0) ? JobConstants::JobStatus::COMPLETED 
                                : JobConstants::JobStatus::FAILED;
}

void Job::fail(int exitCode, const std::string& error) {
    m_exitCode = exitCode;
    m_output = error;
    m_status = JobConstants::JobStatus::FAILED;
}

// === Serialization ===

std::string Job::serialize() const {
    std::ostringstream oss;
    // Replace | in command with placeholder
    std::string safeCommand = m_command;
    std::replace(safeCommand.begin(), safeCommand.end(), '|', '\x1F');
    std::string safeName = m_jobName;
    std::replace(safeName.begin(), safeName.end(), '|', '\x1F');
    
    oss << m_jobId << "|" 
        << safeName << "|" 
        << safeCommand << "|"
        << static_cast<int>(m_status) << "|"
        << m_exitCode;
    return oss.str();
}

Job Job::deserialize(const std::string& data) {
    Job job;
    std::istringstream iss(data);
    std::string token;
    
    if (std::getline(iss, token, '|')) job.m_jobId = std::stoi(token);
    if (std::getline(iss, token, '|')) {
        std::replace(token.begin(), token.end(), '\x1F', '|');
        job.m_jobName = token;
    }
    if (std::getline(iss, token, '|')) {
        std::replace(token.begin(), token.end(), '\x1F', '|');
        job.m_command = token;
    }
    if (std::getline(iss, token, '|')) {
        job.m_status = static_cast<JobConstants::JobStatus>(std::stoi(token));
    }
    if (std::getline(iss, token, '|')) job.m_exitCode = std::stoi(token);
    
    return job;
}
