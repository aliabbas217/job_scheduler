/**
 * @file Scheduler.h
 * @brief FCFS Scheduler class declaration
 * @size ~60 lines
 * @dependencies JobQueue.h, Job.h
 * @related QueueManager.h, JobExecutor.h
 * 
 * PURPOSE: Implements First Come First Serve scheduling algorithm
 * SCOPE: Job scheduling logic only
 * SIZE LIMIT: 80 lines
 */

#pragma once

#include "JobQueue.h"
#include "../entities/Job.h"

/**
 * @class Scheduler
 * @brief Implements FCFS (First Come First Serve) scheduling
 * 
 * The scheduler determines which job should be executed next
 * based on the FCFS algorithm - jobs are executed in the order
 * they were submitted.
 */
class Scheduler {
public:
    /**
     * @brief Constructs scheduler with a reference to the job queue
     * @param queue Reference to the job queue to schedule from
     */
    explicit Scheduler(JobQueue& queue);

    /**
     * @brief Checks if there are jobs available to schedule
     * @return true if there are jobs waiting
     */
    bool hasNextJob() const;

    /**
     * @brief Gets the next job to be executed (FCFS: front of queue)
     * @return Reference to the next job
     */
    Job& getNextJob();

    /**
     * @brief Removes the completed job from the queue
     */
    void markJobCompleted();

    /**
     * @brief Gets the number of jobs waiting to be scheduled
     * @return Number of pending jobs
     */
    size_t getPendingJobCount() const;

private:
    JobQueue& m_queue;
};
