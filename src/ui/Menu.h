/**
 * @file Menu.h
 * @brief Interactive menu system declaration
 * @size ~50 lines
 * @dependencies QueueManager.h
 * @related Display.h, main.cpp
 * 
 * PURPOSE: Handles user interaction and menu navigation
 * SCOPE: Menu display and input handling
 * SIZE LIMIT: 60 lines
 */

#pragma once

#include "../services/QueueManager.h"

/**
 * @class Menu
 * @brief Interactive console menu for the Job Queue System
 * 
 * Provides the main user interface with options to:
 * - Add new jobs
 * - Display queue
 * - Execute jobs
 * - Save/Load queue
 * - Exit
 */
class Menu {
public:
    /**
     * @brief Constructs menu with reference to queue manager
     * @param manager Reference to QueueManager
     */
    explicit Menu(QueueManager& manager);

    /**
     * @brief Displays the main menu and handles input
     */
    void show();

    /**
     * @brief Main application loop
     */
    void run();

private:
    QueueManager& m_manager;
    bool m_running;

    /**
     * @brief Displays menu options
     */
    void displayMenuOptions();

    /**
     * @brief Gets user menu choice
     * @return Selected menu option (1-7)
     */
    int getUserChoice();

    /**
     * @brief Handles the selected menu option
     * @param choice Menu selection
     */
    void handleChoice(int choice);

    // === Menu Actions ===
    void addJobMenu();
    void displayQueueMenu();
    void executeNextMenu();
    void executeAllMenu();
    void saveQueueMenu();
    void loadQueueMenu();
};
