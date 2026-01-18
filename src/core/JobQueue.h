/**
 * @file JobQueue.h
 * @brief Job queue data structure declaration
 * @size ~90 lines
 * @dependencies Job.h
 * @related Scheduler.h, QueueManager.h
 * 
 * PURPOSE: Manages the queue of jobs using FIFO ordering
 * SCOPE: Data structure operations only
 * SIZE LIMIT: 100 lines
 */

#pragma once

#include "../entities/Job.h"

#include <queue>
#include <vector>
#include <string>

/**
 * @class JobQueue
 * @brief FIFO queue for managing jobs
 * 
 * Wraps STL queue with job-specific operations and provides
 * methods for queue inspection and persistence.
 */
class JobQueue {
public:
    JobQueue();

    // === Queue Operations ===
    
    /**
     * @brief Adds a job to the back of the queue
     * @param job Job to add
     */
    void enqueue(const Job& job);

    /**
     * @brief Removes and returns the job at front
     * @return Job at the front of queue
     */
    Job dequeue();

    /**
     * @brief Returns reference to job at front (without removing)
     * @return Reference to front job
     */
    Job& front();

    /**
     * @brief Returns const reference to job at front
     * @return Const reference to front job
     */
    const Job& front() const;

    // === Queue State ===
    
    /**
     * @brief Checks if queue is empty
     * @return true if no jobs in queue
     */
    bool isEmpty() const;

    /**
     * @brief Returns number of jobs in queue
     * @return Queue size
     */
    size_t size() const;

    /**
     * @brief Removes all jobs from queue
     */
    void clear();

    // === Queue Inspection ===
    
    /**
     * @brief Gets all jobs as a vector for display
     * @return Vector of all jobs in queue order
     */
    std::vector<Job> getAllJobs() const;

    // === Persistence ===
    
    /**
     * @brief Saves queue to file
     * @param filename Path to save file
     * @return true if save successful
     */
    bool saveToFile(const std::string& filename) const;

    /**
     * @brief Loads queue from file
     * @param filename Path to load file
     * @return true if load successful
     */
    bool loadFromFile(const std::string& filename);

private:
    std::queue<Job> m_queue;
};
