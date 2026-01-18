/**
 * @file main.cpp
 * @brief Application entry point
 * @size ~70 lines
 * @dependencies Menu.h, QueueManager.h, Display.h, Utils.h
 */

#include "services/QueueManager.h"
#include "ui/Menu.h"
#include "ui/Display.h"
#include "utils/Utils.h"

#include <iostream>
#include <csignal>

QueueManager* g_manager = nullptr;

void signalHandler(int signal) {
    if (signal == SIGINT) {
        std::cout << "\n\nInterrupt received. Saving and exiting..." << std::endl;
        if (g_manager != nullptr) {
            g_manager->saveQueue();
        }
        exit(0);
    }
}

void showWelcome() {
    Utils::clearScreen();
    
    std::cout << R"(
    ╔═══════════════════════════════════════════════════════════════╗
    ║                                                               ║
    ║          JOB QUEUE SYSTEM - SHELL COMMAND EXECUTOR            ║
    ║                                                               ║
    ║    Execute shell commands in FCFS (First Come First Serve)   ║
    ║    order. Add commands to queue, then execute them.          ║
    ║                                                               ║
    ╚═══════════════════════════════════════════════════════════════╝
    )" << std::endl;
}

int main() {
    std::signal(SIGINT, signalHandler);
    
    showWelcome();
    
    QueueManager manager;
    g_manager = &manager;
    
    if (!manager.isEmpty()) {
        Display::showSuccess("Restored " + std::to_string(manager.getQueueSize()) + 
                            " job(s) from previous session.");
        Utils::pauseExecution();
    }
    
    Menu menu(manager);
    menu.run();
    
    manager.saveQueue();
    
    return 0;
}
