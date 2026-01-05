#include "RequestQueue.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>

// Helper function to get current date as string
std::string getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    std::stringstream ss;
    ss << std::setfill('0') 
       << std::setw(2) << ltm->tm_mday << "/"
       << std::setw(2) << (1 + ltm->tm_mon) << "/"
       << (1900 + ltm->tm_year);
    return ss.str();
}

// Constructor
RequestQueue::RequestQueue() : front(nullptr), rear(nullptr), size(0) {}

// Destructor
RequestQueue::~RequestQueue() {
    clear();
}

// Add a request to the queue
bool RequestQueue::addRequest(int studentID, int bookID, const std::string& studentName) {
    // Check if student already has a request for this book
    if (hasRequest(studentID, bookID)) {
        std::cout << "Student already has a pending request for this book.\n";
        return false;
    }
    
    // Create new request
    std::string date = getCurrentDate();
    BookRequest* newRequest = new BookRequest(studentID, bookID, studentName, date);
    
    // If queue is empty
    if (isEmpty()) {
        front = rear = newRequest;
    } else {
        // Add to rear
        rear->next = newRequest;
        rear = newRequest;
    }
    
    size++;
    std::cout << "Request added successfully. Position in queue: " << size << "\n";
    return true;
}

// Process the first request (dequeue)
BookRequest* RequestQueue::processRequest() {
    if (isEmpty()) {
        std::cout << "Queue is empty. No requests to process.\n";
        return nullptr;
    }
    
    // Remove from front
    BookRequest* processed = front;
    front = front->next;
    
    // If queue becomes empty
    if (front == nullptr) {
        rear = nullptr;
    }
    
    size--;
    
    // Note: Caller is responsible for deleting the returned request
    return processed;
}

// Cancel a specific request
bool RequestQueue::cancelRequest(int studentID, int bookID) {
    if (isEmpty()) {
        std::cout << "Queue is empty.\n";
        return false;
    }
    
    BookRequest* current = front;
    BookRequest* previous = nullptr;
    
    // Search for the request
    while (current != nullptr) {
        if (current->studentID == studentID && current->bookID == bookID) {
            // Found the request
            if (previous == nullptr) {
                // It's the front node
                front = current->next;
                if (front == nullptr) {
                    rear = nullptr;
                }
            } else {
                // It's somewhere in the middle or end
                previous->next = current->next;
                if (current == rear) {
                    rear = previous;
                }
            }
            
            delete current;
            size--;
            std::cout << "Request cancelled successfully.\n";
            return true;
        }
        
        previous = current;
        current = current->next;
    }
    
    std::cout << "Request not found.\n";
    return false;
}

// Check if queue is empty
bool RequestQueue::isEmpty() const {
    return front == nullptr;
}

// Get queue size
int RequestQueue::getSize() const {
    return size;
}

// Display all requests for a specific book
void RequestQueue::displayRequestsForBook(int bookID) const {
    if (isEmpty()) {
        std::cout << "No pending requests.\n";
        return;
    }
    
    std::cout << "\n=== Requests for Book ID: " << bookID << " ===\n";
    std::cout << std::left << std::setw(10) << "Position" 
              << std::setw(15) << "Student ID" 
              << std::setw(25) << "Student Name" 
              << std::setw(15) << "Request Date" << "\n";
    std::cout << std::string(65, '-') << "\n";
    
    BookRequest* current = front;
    int position = 1;
    bool found = false;
    
    while (current != nullptr) {
        if (current->bookID == bookID) {
            std::cout << std::left << std::setw(10) << position
                      << std::setw(15) << current->studentID
                      << std::setw(25) << current->studentName
                      << std::setw(15) << current->requestDate << "\n";
            found = true;
        }
        current = current->next;
        position++;
    }
    
    if (!found) {
        std::cout << "No requests found for this book.\n";
    }
}

// Display all requests
void RequestQueue::displayAllRequests() const {
    if (isEmpty()) {
        std::cout << "No pending requests.\n";
        return;
    }
    
    std::cout << "\n=== All Pending Requests ===\n";
    std::cout << std::left << std::setw(10) << "Position" 
              << std::setw(12) << "Student ID" 
              << std::setw(12) << "Book ID"
              << std::setw(25) << "Student Name" 
              << std::setw(15) << "Request Date" << "\n";
    std::cout << std::string(74, '-') << "\n";
    
    BookRequest* current = front;
    int position = 1;
    
    while (current != nullptr) {
        std::cout << std::left << std::setw(10) << position
                  << std::setw(12) << current->studentID
                  << std::setw(12) << current->bookID
                  << std::setw(25) << current->studentName
                  << std::setw(15) << current->requestDate << "\n";
        current = current->next;
        position++;
    }
    
    std::cout << "\nTotal pending requests: " << size << "\n";
}

// Get front request without removing
BookRequest* RequestQueue::getFront() const {
    return front;
}

// Check if student already has a request for a book
bool RequestQueue::hasRequest(int studentID, int bookID) const {
    BookRequest* current = front;
    
    while (current != nullptr) {
        if (current->studentID == studentID && current->bookID == bookID) {
            return true;
        }
        current = current->next;
    }
    
    return false;
}

// Clear all requests
void RequestQueue::clear() {
    while (!isEmpty()) {
        BookRequest* temp = front;
        front = front->next;
        delete temp;
    }
    rear = nullptr;
    size = 0;
}