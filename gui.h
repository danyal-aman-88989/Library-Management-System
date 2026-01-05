#pragma once
#include "imgui.h"

// Modules available in the application
enum class AppState {
    Dashboard,
    Books,
    Students,
    IssueReturn,
    Queue
};

class LibraryGUI {
public:
    LibraryGUI();
    void Render();

private:
    // Layout helpers
    void RenderSidebar();
    void RenderContent();

    // Specific Module Views
    void RenderDashboard();
    void RenderBooks();
    void RenderStudents();
    void RenderIssueReturn();
    void RenderQueue();

    // State
    AppState currentState;
};
