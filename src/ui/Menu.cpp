/**
 * @file Menu.cpp
 * @brief Interactive menu system implementation
 * @size ~160 lines
 * @dependencies Menu.h, Display.h, Validator.h, Utils.h
 */

#include "Menu.h"
#include "Display.h"
#include "../utils/Validator.h"
#include "../utils/Utils.h"
#include "../utils/Constants.h"

#include <iostream>
#include <limits>

Menu::Menu(QueueManager& manager)
    : m_manager(manager)
    , m_running(true) {
}

void Menu::show() {
    displayMenuOptions();
}

void Menu::run() {
    while (m_running) {
        show();
        int choice = getUserChoice();
        handleChoice(choice);
    }
}

void Menu::displayMenuOptions() {
    Display::showHeader("Job Queue System - Shell Command Executor");
    
    std::cout << "\n  1. Add New Job (Shell Command)" << std::endl;
    std::cout << "  2. Display Job Queue" << std::endl;
    std::cout << "  3. Execute Next Job" << std::endl;
    std::cout << "  4. Execute All Jobs" << std::endl;
    std::cout << "  5. Save Queue" << std::endl;
    std::cout << "  6. Load Queue" << std::endl;
    std::cout << "  7. Exit" << std::endl;
    
    Display::showSeparator();
    std::cout << "Queue Status: " << m_manager.getQueueSize() << " job(s) waiting\n" << std::endl;
}

int Menu::getUserChoice() {
    int choice = 0;
    std::cout << "Enter your choice (1-7): ";
    
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return 0;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return choice;
}

void Menu::handleChoice(int choice) {
    switch (choice) {
        case 1: addJobMenu(); break;
        case 2: displayQueueMenu(); break;
        case 3: executeNextMenu(); break;
        case 4: executeAllMenu(); break;
        case 5: saveQueueMenu(); break;
        case 6: loadQueueMenu(); break;
        case 7:
            m_running = false;
            Display::showMessage("Saving queue and exiting... Goodbye!");
            break;
        default:
            Display::showError("Invalid choice. Please enter 1-7.");
    }
    
    if (m_running && choice >= 1 && choice <= 6) {
        Utils::pauseExecution();
    }
}

void Menu::addJobMenu() {
    Display::showHeader("Add New Job");
    
    // Get job name
    std::cout << "Enter job name (description): ";
    std::string jobName;
    std::getline(std::cin, jobName);
    
    if (!Validator::isValidJobName(jobName)) {
        Display::showError(Validator::getJobNameError());
        return;
    }
    
    // Get command
    std::cout << "Enter shell command to execute: ";
    std::string command;
    std::getline(std::cin, command);
    
    if (!Validator::isValidCommand(command)) {
        Display::showError(Validator::getCommandError());
        return;
    }
    
    int jobId = m_manager.addJob(Utils::trim(jobName), Utils::trim(command));
    Display::showSuccess("Job added! ID: " + std::to_string(jobId));
    std::cout << "Command: " << command << std::endl;
}

void Menu::displayQueueMenu() {
    std::vector<Job> jobs = m_manager.getAllJobs();
    Display::showQueue(jobs);
}

void Menu::executeNextMenu() {
    if (m_manager.isEmpty()) {
        Display::showMessage("Queue is empty. No jobs to execute.");
        return;
    }
    m_manager.executeNextJob();
}

void Menu::executeAllMenu() {
    if (m_manager.isEmpty()) {
        Display::showMessage("Queue is empty. No jobs to execute.");
        return;
    }
    m_manager.executeAllJobs();
}

void Menu::saveQueueMenu() {
    if (m_manager.saveQueue()) {
        Display::showSuccess("Queue saved successfully!");
    } else {
        Display::showError("Failed to save queue.");
    }
}

void Menu::loadQueueMenu() {
    if (m_manager.loadQueue()) {
        Display::showSuccess("Queue loaded! " + 
                            std::to_string(m_manager.getQueueSize()) + " job(s) restored.");
    } else {
        Display::showError("Failed to load queue. File may not exist.");
    }
}
