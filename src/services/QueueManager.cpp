/**
 * @file QueueManager.cpp
 * @brief High-level queue management service implementation
 * @size ~120 lines
 * @dependencies QueueManager.h, Utils.h, Constants.h
 */

#include "QueueManager.h"
#include "../utils/Utils.h"
#include "../utils/Constants.h"

#include <fstream>
#include <iostream>

QueueManager::QueueManager()
    : m_queue()
    , m_scheduler(m_queue)
    , m_executor() {
    if (hasSaveFile()) {
        loadQueue();
    }
}

QueueManager::~QueueManager() {
    if (!m_queue.isEmpty()) {
        saveQueue();
    }
}

int QueueManager::addJob(const std::string& name, const std::string& command) {
    int jobId = generateJobId();
    Job newJob(jobId, name, command);
    m_queue.enqueue(newJob);
    saveQueue();
    return jobId;
}

bool QueueManager::executeNextJob() {
    if (!m_scheduler.hasNextJob()) {
        return false;
    }
    
    Job& job = m_scheduler.getNextJob();
    
    std::cout << "\n" << Utils::separator(Config::DISPLAY_WIDTH, '=') << std::endl;
    std::cout << "Job #" << job.getId() << ": " << job.getName() << std::endl;
    std::cout << Utils::separator(Config::DISPLAY_WIDTH, '=') << std::endl;
    
    m_executor.execute(job);
    m_scheduler.markJobCompleted();
    saveQueue();
    
    return true;
}

int QueueManager::executeAllJobs() {
    int executedCount = 0;
    int successCount = 0;
    int failCount = 0;
    
    size_t totalJobs = m_queue.size();
    
    std::cout << "\n=== Executing All Jobs ===" << std::endl;
    std::cout << "Jobs in queue: " << totalJobs << std::endl;
    
    while (m_scheduler.hasNextJob()) {
        Job& job = m_scheduler.getNextJob();
        
        std::cout << "\n" << Utils::separator(Config::DISPLAY_WIDTH, '=') << std::endl;
        std::cout << "[" << (executedCount + 1) << "/" << totalJobs 
                  << "] Job #" << job.getId() << ": " << job.getName() << std::endl;
        std::cout << Utils::separator(Config::DISPLAY_WIDTH, '=') << std::endl;
        
        ExecutionResult result = m_executor.execute(job);
        
        if (result.exitCode == 0) {
            successCount++;
        } else {
            failCount++;
        }
        
        m_scheduler.markJobCompleted();
        executedCount++;
    }
    
    saveQueue();
    
    std::cout << "\n" << Utils::separator(Config::DISPLAY_WIDTH, '=') << std::endl;
    std::cout << "=== Execution Summary ===" << std::endl;
    std::cout << "Total: " << executedCount << " | Success: " << successCount 
              << " | Failed: " << failCount << std::endl;
    std::cout << Utils::separator(Config::DISPLAY_WIDTH, '=') << std::endl;
    
    return executedCount;
}

bool QueueManager::isEmpty() const { return m_queue.isEmpty(); }
size_t QueueManager::getQueueSize() const { return m_queue.size(); }
std::vector<Job> QueueManager::getAllJobs() const { return m_queue.getAllJobs(); }

bool QueueManager::saveQueue() { return m_queue.saveToFile(Config::DATA_FILE); }
bool QueueManager::loadQueue() { return m_queue.loadFromFile(Config::DATA_FILE); }

bool QueueManager::hasSaveFile() const {
    std::ifstream file(Config::DATA_FILE);
    return file.good();
}

int QueueManager::generateJobId() {
    return Utils::generateTimestampId();
}
