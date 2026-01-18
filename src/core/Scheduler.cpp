/**
 * @file Scheduler.cpp
 * @brief FCFS Scheduler class implementation
 * @size ~60 lines
 * @dependencies Scheduler.h, JobQueue.h
 * @related QueueManager.cpp
 * 
 * PURPOSE: Implements FCFS scheduling logic
 * SCOPE: Job scheduling decisions
 * SIZE LIMIT: 80 lines
 */

#include "Scheduler.h"

// === Constructor ===

Scheduler::Scheduler(JobQueue& queue)
    : m_queue(queue) {
}

// === Scheduling Operations ===

bool Scheduler::hasNextJob() const {
    return !m_queue.isEmpty();
}

Job& Scheduler::getNextJob() {
    // FCFS: Always return the front of the queue
    return m_queue.front();
}

void Scheduler::markJobCompleted() {
    // Remove the front job (which was just completed)
    if (!m_queue.isEmpty()) {
        m_queue.dequeue();
    }
}

size_t Scheduler::getPendingJobCount() const {
    return m_queue.size();
}
