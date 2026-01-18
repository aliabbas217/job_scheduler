/**
 * @file JobQueue.cpp
 * @brief Job queue data structure implementation
 * @size ~150 lines
 * @dependencies JobQueue.h, Job.h
 * @related Scheduler.cpp
 * 
 * PURPOSE: Implements queue operations and persistence
 * SCOPE: FIFO queue management for jobs
 * SIZE LIMIT: 180 lines
 */

#include "JobQueue.h"

#include <fstream>
#include <iostream>

// === Constructor ===

JobQueue::JobQueue() {
    // Queue is empty by default
}

// === Queue Operations ===

void JobQueue::enqueue(const Job& job) {
    m_queue.push(job);
}

Job JobQueue::dequeue() {
    if (m_queue.empty()) {
        // Return empty job if queue is empty
        return Job();
    }
    
    Job frontJob = m_queue.front();
    m_queue.pop();
    return frontJob;
}

Job& JobQueue::front() {
    return m_queue.front();
}

const Job& JobQueue::front() const {
    return m_queue.front();
}

// === Queue State ===

bool JobQueue::isEmpty() const {
    return m_queue.empty();
}

size_t JobQueue::size() const {
    return m_queue.size();
}

void JobQueue::clear() {
    while (!m_queue.empty()) {
        m_queue.pop();
    }
}

// === Queue Inspection ===

std::vector<Job> JobQueue::getAllJobs() const {
    std::vector<Job> jobs;
    
    // Create a copy to iterate through
    std::queue<Job> tempQueue = m_queue;
    
    while (!tempQueue.empty()) {
        jobs.push_back(tempQueue.front());
        tempQueue.pop();
    }
    
    return jobs;
}

// === Persistence ===

bool JobQueue::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    
    if (!file.is_open()) {
        return false;
    }
    
    // Create a copy to iterate through
    std::queue<Job> tempQueue = m_queue;
    
    // Write number of jobs first
    file << tempQueue.size() << "\n";
    
    // Write each job
    while (!tempQueue.empty()) {
        file << tempQueue.front().serialize() << "\n";
        tempQueue.pop();
    }
    
    file.close();
    return true;
}

bool JobQueue::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        return false;
    }
    
    // Clear existing queue
    clear();
    
    std::string line;
    
    // Read number of jobs
    if (!std::getline(file, line)) {
        file.close();
        return false;
    }
    
    int jobCount = 0;
    try {
        jobCount = std::stoi(line);
    } catch (...) {
        file.close();
        return false;
    }
    
    // Read each job
    for (int i = 0; i < jobCount; ++i) {
        if (std::getline(file, line)) {
            try {
                Job job = Job::deserialize(line);
                // Only load jobs that are still waiting
                if (job.getStatus() == JobConstants::JobStatus::WAITING) {
                    m_queue.push(job);
                }
            } catch (...) {
                // Skip malformed lines
                continue;
            }
        }
    }
    
    file.close();
    return true;
}
