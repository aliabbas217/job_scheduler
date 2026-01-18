/**
 * @file QueueManager.h
 * @brief High-level queue management service declaration
 * @size ~70 lines
 * @dependencies JobQueue.h, Scheduler.h, JobExecutor.h
 */

#pragma once

#include "../core/JobQueue.h"
#include "../core/Scheduler.h"
#include "JobExecutor.h"

#include <string>
#include <vector>

class QueueManager {
public:
    QueueManager();
    ~QueueManager();

    /**
     * @brief Adds a new job to the queue
     * @param name Job name/description
     * @param command Shell command to execute
     * @return ID of the created job
     */
    int addJob(const std::string& name, const std::string& command);

    bool executeNextJob();
    int executeAllJobs();

    bool isEmpty() const;
    size_t getQueueSize() const;
    std::vector<Job> getAllJobs() const;

    bool saveQueue();
    bool loadQueue();
    bool hasSaveFile() const;

private:
    JobQueue m_queue;
    Scheduler m_scheduler;
    JobExecutor m_executor;
    
    int generateJobId();
};
