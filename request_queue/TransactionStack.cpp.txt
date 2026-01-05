#include "TransactionStack.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <ctime>

// Helper function to get current date and time
std::string getCurrentDateTime() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    std::stringstream ss;
    ss << std::setfill('0') 
       << std::setw(2) << ltm->tm_mday << "/"
       << std::setw(2) << (1 + ltm->tm_mon) << "/"
       << (1900 + ltm->tm_year) << " "
       << std::setw(2) << ltm->tm_hour << ":"
       << std::setw(2) << ltm->tm_min;
    return ss.str();
}

// Constructor
TransactionStack::TransactionStack() 
    : top(-1), capacity(100), nextTransactionID(1) {
    transactions = new Transaction[capacity];
}

// Destructor
TransactionStack::~TransactionStack() {
    delete[] transactions;
}

// Resize array when capacity is reached
void TransactionStack::resize() {
    int newCapacity = capacity * 2;
    Transaction* newArray = new Transaction[newCapacity];
    
    // Copy existing transactions
    for (int i = 0; i <= top; i++) {
        newArray[i] = transactions[i];
    }
    
    delete[] transactions;
    transactions = newArray;
    capacity = newCapacity;
    
    std::cout << "Transaction history resized to " << capacity << " entries.\n";
}

// Add a transaction
int TransactionStack::addTransaction(int studentID, int bookID, 
                                     const std::string& studentName,
                                     const std::string& bookTitle, 
                                     const std::string& type) {
    // Check if resize is needed
    if (top >= capacity - 1) {
        resize();
    }
    
    // Create new transaction
    std::string date = getCurrentDateTime();
    Transaction newTransaction(nextTransactionID, studentID, bookID, 
                              studentName, bookTitle, date, type);
    
    // Push to stack
    top++;
    transactions[top] = newTransaction;
    
    int currentID = nextTransactionID;
    nextTransactionID++;
    
    return currentID;
}

// Check if stack is empty
bool TransactionStack::isEmpty() const {
    return top == -1;
}

// Get size
int TransactionStack::getSize() const {
    return top + 1;
}

// Display recent N transactions
void TransactionStack::displayRecentTransactions(int count) const {
    if (isEmpty()) {
        std::cout << "No transactions recorded.\n";
        return;
    }
    
    int displayCount = (count > getSize()) ? getSize() : count;
    
    std::cout << "\n=== Recent " << displayCount << " Transactions ===\n";
    std::cout << std::left 
              << std::setw(8) << "Txn ID"
              << std::setw(12) << "Student ID" 
              << std::setw(20) << "Student Name"
              << std::setw(10) << "Book ID"
              << std::setw(25) << "Book Title"
              << std::setw(18) << "Date & Time"
              << std::setw(10) << "Type" << "\n";
    std::cout << std::string(103, '-') << "\n";
    
    // Display from top (most recent) downwards
    for (int i = top; i > top - displayCount; i--) {
        const Transaction& t = transactions[i];
        std::cout << std::left 
                  << std::setw(8) << t.transactionID
                  << std::setw(12) << t.studentID
                  << std::setw(20) << t.studentName
                  << std::setw(10) << t.bookID
                  << std::setw(25) << t.bookTitle
                  << std::setw(18) << t.date
                  << std::setw(10) << t.type << "\n";
    }
    std::cout << "\n";
}

// Display all transactions
void TransactionStack::displayAllTransactions() const {
    if (isEmpty()) {
        std::cout << "No transactions recorded.\n";
        return;
    }
    
    std::cout << "\n=== All Transactions (Total: " << getSize() << ") ===\n";
    std::cout << std::left 
              << std::setw(8) << "Txn ID"
              << std::setw(12) << "Student ID" 
              << std::setw(20) << "Student Name"
              << std::setw(10) << "Book ID"
              << std::setw(25) << "Book Title"
              << std::setw(18) << "Date & Time"
              << std::setw(10) << "Type" << "\n";
    std::cout << std::string(103, '-') << "\n";
    
    // Display from top to bottom (newest to oldest)
    for (int i = top; i >= 0; i--) {
        const Transaction& t = transactions[i];
        std::cout << std::left 
                  << std::setw(8) << t.transactionID
                  << std::setw(12) << t.studentID
                  << std::setw(20) << t.studentName
                  << std::setw(10) << t.bookID
                  << std::setw(25) << t.bookTitle
                  << std::setw(18) << t.date
                  << std::setw(10) << t.type << "\n";
    }
    std::cout << "\n";
}

// Display transactions by student
void TransactionStack::displayStudentTransactions(int studentID) const {
    if (isEmpty()) {
        std::cout << "No transactions recorded.\n";
        return;
    }
    
    std::cout << "\n=== Transactions for Student ID: " << studentID << " ===\n";
    std::cout << std::left 
              << std::setw(8) << "Txn ID"
              << std::setw(10) << "Book ID"
              << std::setw(25) << "Book Title"
              << std::setw(18) << "Date & Time"
              << std::setw(10) << "Type" << "\n";
    std::cout << std::string(71, '-') << "\n";
    
    bool found = false;
    for (int i = top; i >= 0; i--) {
        if (transactions[i].studentID == studentID) {
            const Transaction& t = transactions[i];
            std::cout << std::left 
                      << std::setw(8) << t.transactionID
                      << std::setw(10) << t.bookID
                      << std::setw(25) << t.bookTitle
                      << std::setw(18) << t.date
                      << std::setw(10) << t.type << "\n";
            found = true;
        }
    }
    
    if (!found) {
        std::cout << "No transactions found for this student.\n";
    }
    std::cout << "\n";
}

// Display transactions by book
void TransactionStack::displayBookTransactions(int bookID) const {
    if (isEmpty()) {
        std::cout << "No transactions recorded.\n";
        return;
    }
    
    std::cout << "\n=== Transactions for Book ID: " << bookID << " ===\n";
    std::cout << std::left 
              << std::setw(8) << "Txn ID"
              << std::setw(12) << "Student ID"
              << std::setw(20) << "Student Name"
              << std::setw(18) << "Date & Time"
              << std::setw(10) << "Type" << "\n";
    std::cout << std::string(68, '-') << "\n";
    
    bool found = false;
    for (int i = top; i >= 0; i--) {
        if (transactions[i].bookID == bookID) {
            const Transaction& t = transactions[i];
            std::cout << std::left 
                      << std::setw(8) << t.transactionID
                      << std::setw(12) << t.studentID
                      << std::setw(20) << t.studentName
                      << std::setw(18) << t.date
                      << std::setw(10) << t.type << "\n";
            found = true;
        }
    }
    
    if (!found) {
        std::cout << "No transactions found for this book.\n";
    }
    std::cout << "\n";
}

// Search transaction by ID
Transaction* TransactionStack::getTransactionByID(int transactionID) const {
    for (int i = 0; i <= top; i++) {
        if (transactions[i].transactionID == transactionID) {
            return &transactions[i];
        }
    }
    return nullptr;
}

// Get last transaction (peek)
Transaction* TransactionStack::getLastTransaction() const {
    if (isEmpty()) {
        return nullptr;
    }
    return &transactions[top];
}

// Clear all transactions
void TransactionStack::clear() {
    top = -1;
    nextTransactionID = 1;
}

// Get statistics
int TransactionStack::getTotalBorrows() const {
    int count = 0;
    for (int i = 0; i <= top; i++) {
        if (transactions[i].type == "BORROW") {
            count++;
        }
    }
    return count;
}

int TransactionStack::getTotalReturns() const {
    int count = 0;
    for (int i = 0; i <= top; i++) {
        if (transactions[i].type == "RETURN") {
            count++;
        }
    }
    return count;
}

// Save to file
bool TransactionStack::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file for writing: " << filename << "\n";
        return false;
    }
    
    // Write header
    file << "TransactionID,StudentID,BookID,StudentName,BookTitle,DateTime,Type\n";
    
    // Write all transactions (from oldest to newest for proper loading)
    for (int i = 0; i <= top; i++) {
        const Transaction& t = transactions[i];
        file << t.transactionID << ","
             << t.studentID << ","
             << t.bookID << ","
             << t.studentName << ","
             << t.bookTitle << ","
             << t.date << ","
             << t.type << "\n";
    }
    
    file.close();
    std::cout << "Transactions saved successfully to " << filename << "\n";
    return true;
}

// Load from file
bool TransactionStack::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Warning: Cannot open file for reading: " << filename << "\n";
        return false;
    }
    
    clear();  // Clear existing transactions
    
    std::string line;
    std::getline(file, line);  // Skip header
    
    int maxID = 0;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string item;
        Transaction t;
        
        std::getline(ss, item, ',');
        t.transactionID = std::stoi(item);
        
        std::getline(ss, item, ',');
        t.studentID = std::stoi(item);
        
        std::getline(ss, item, ',');
        t.bookID = std::stoi(item);
        
        std::getline(ss, t.studentName, ',');
        std::getline(ss, t.bookTitle, ',');
        std::getline(ss, t.date, ',');
        std::getline(ss, t.type);
        
        // Add to stack
        top++;
        if (top >= capacity) {
            resize();
        }
        transactions[top] = t;
        
        // Track max ID
        if (t.transactionID > maxID) {
            maxID = t.transactionID;
        }
    }
    
    nextTransactionID = maxID + 1;
    
    file.close();
    std::cout << "Loaded " << getSize() << " transactions from " << filename << "\n";
    return true;
}