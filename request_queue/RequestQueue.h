#ifndef REQUEST_QUEUE_H
#define REQUEST_QUEUE_H

#include <string>
#include <ctime>

// Structure to hold a single book request
struct BookRequest {
    int studentID;
    int bookID;
    std::string studentName;
    std::string requestDate;
    
    BookRequest* next;  // For linked list implementation
    
    // Constructor
    BookRequest(int sID, int bID, const std::string& sName, const std::string& date)
        : studentID(sID), bookID(bID), studentName(sName), requestDate(date), next(nullptr) {}
};

// Request Queue Class (FIFO - First In First Out)
class RequestQueue {
private:
    BookRequest* front;  // Points to first request in queue
    BookRequest* rear;   // Points to last request in queue
    int size;            // Number of requests in queue
    
public:
    // Constructor
    RequestQueue();
    
    // Destructor
    ~RequestQueue();
    
    // Add a student request to the queue (enqueue)
    bool addRequest(int studentID, int bookID, const std::string& studentName);
    
    // Process the first request in queue (dequeue)
    BookRequest* processRequest();
    
    // Remove specific request (if student cancels)
    bool cancelRequest(int studentID, int bookID);
    
    // Check if queue is empty
    bool isEmpty() const;
    
    // Get queue size
    int getSize() const;
    
    // Display all pending requests for a specific book
    void displayRequestsForBook(int bookID) const;
    
    // Display all requests in the queue
    void displayAllRequests() const;
    
    // Get front request without removing it
    BookRequest* getFront() const;
    
    // Check if a student already has a request for this book
    bool hasRequest(int studentID, int bookID) const;
    
    // Clear all requests
    void clear();
};

#endif // REQUEST_QUEUE_H