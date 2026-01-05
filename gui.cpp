#include "gui.h"
#include <string>

LibraryGUI::LibraryGUI() : currentState(AppState::Dashboard) {}

void LibraryGUI::Render() {
    // Enable Docking
    ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());

    RenderSidebar();

    ImGui::Begin("Main Content");
    RenderContent();
    ImGui::End();
}

void LibraryGUI::RenderSidebar() {
    ImGui::Begin("Navigation");

    if (ImGui::Button("Dashboard", ImVec2(-1, 40))) currentState = AppState::Dashboard;
    if (ImGui::Button("Books", ImVec2(-1, 40))) currentState = AppState::Books;
    if (ImGui::Button("Students", ImVec2(-1, 40))) currentState = AppState::Students;
    if (ImGui::Button("Issue / Return", ImVec2(-1, 40))) currentState = AppState::IssueReturn;
    if (ImGui::Button("Queue", ImVec2(-1, 40))) currentState = AppState::Queue;

    ImGui::End();
}

void LibraryGUI::RenderContent() {
    switch (currentState) {
        case AppState::Dashboard: RenderDashboard(); break;
        case AppState::Books: RenderBooks(); break;
        case AppState::Students: RenderStudents(); break;
        case AppState::IssueReturn: RenderIssueReturn(); break;
        case AppState::Queue: RenderQueue(); break;
    }
}

void LibraryGUI::RenderDashboard() {
    ImGui::Text("Dashboard View - Stats and History will go here.");
}

void LibraryGUI::RenderBooks() {
    ImGui::Text("Book Management - Table and search will go here.");
}

void LibraryGUI::RenderStudents() {
    ImGui::Text("Student Management - Table and search will go here.");
}

void LibraryGUI::RenderIssueReturn() {
    ImGui::Text("Issue and Return - Split panel view.");
}

void LibraryGUI::RenderQueue() {
    ImGui::Text("Queue Management - Waitlists.");
}
