/**
 * @file Display.cpp
 * @brief Display/formatting utility implementation
 * @size ~100 lines
 * @dependencies Display.h, Utils.h, Constants.h
 */

#include "Display.h"
#include "../utils/Utils.h"
#include "../utils/Constants.h"

#include <iostream>
#include <iomanip>

void Display::showJob(const Job& job) {
    std::cout << "  ID: " << job.getId() << std::endl;
    std::cout << "  Name: " << job.getName() << std::endl;
    std::cout << "  Command: " << job.getCommand() << std::endl;
    std::cout << "  Status: " << job.getStatusString() << std::endl;
    if (job.getExitCode() >= 0) {
        std::cout << "  Exit Code: " << job.getExitCode() << std::endl;
    }
}

void Display::showQueue(const std::vector<Job>& jobs) {
    if (jobs.empty()) {
        showMessage("Queue is empty. No jobs to display.");
        return;
    }

    showHeader("Job Queue");
    
    std::cout << std::left 
              << std::setw(12) << "ID"
              << std::setw(20) << "Name"
              << std::setw(28) << "Command"
              << std::setw(10) << "Status"
              << std::endl;
    showSeparator();

    for (const Job& job : jobs) {
        std::string cmdDisplay = job.getCommand().substr(0, 25);
        if (job.getCommand().length() > 25) cmdDisplay += "...";
        
        std::string nameDisplay = job.getName().substr(0, 17);
        if (job.getName().length() > 17) nameDisplay += "...";
        
        std::cout << std::left
                  << std::setw(12) << job.getId()
                  << std::setw(20) << nameDisplay
                  << std::setw(28) << cmdDisplay
                  << std::setw(10) << job.getStatusString()
                  << std::endl;
    }

    showSeparator();
    std::cout << "Total jobs in queue: " << jobs.size() << std::endl;
}

void Display::showJobStatus(const Job& job) {
    std::cout << "[Job #" << job.getId() << "] "
              << job.getName() << " - "
              << job.getStatusString();
    if (job.getExitCode() >= 0) {
        std::cout << " (exit: " << job.getExitCode() << ")";
    }
    std::cout << std::endl;
}

void Display::showMessage(const std::string& message) {
    std::cout << "\n" << message << std::endl;
}

void Display::showError(const std::string& error) {
    std::cout << "\n[ERROR] " << error << std::endl;
}

void Display::showSuccess(const std::string& message) {
    std::cout << "\n[SUCCESS] " << message << std::endl;
}

void Display::showHeader(const std::string& title) {
    std::cout << "\n";
    showSeparator();
    int padding = (Config::DISPLAY_WIDTH - static_cast<int>(title.length())) / 2;
    if (padding > 0) std::cout << std::string(padding, ' ');
    std::cout << title << std::endl;
    showSeparator();
}

void Display::showSeparator() {
    std::cout << Utils::separator(Config::DISPLAY_WIDTH, '-') << std::endl;
}
