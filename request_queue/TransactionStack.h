#ifndef TRANSACTION_STACK_H
#define TRANSACTION_STACK_H

#include <string>

// Structure to hold a single transaction
struct Transaction {
    int transactionID;
    int studentID;
    int bookID;
    std::string studentName;
    std::string bookTitle;
    std::string date;
    std::string type;  // "BORROW" or "RETURN"
    
    // Constructor
    Transaction(int tID, int sID, int bID, const std::string& sName, 
                const std::string& bTitle, const std::string& d, const std::string& t)
        : transactionID(tID), studentID(sID), bookID(bID), studentName(sName),
          bookTitle(bTitle), date(d), type(t) {}
    
    Transaction() : transactionID(0), studentID(0), bookID(0), 
                    studentName(""), bookTitle(""), date(""), type("") {}
};

// Transaction History using Array-based implementation
class TransactionStack {
private:
    static const int MAX_TRANSACTIONS = 1000;  // Maximum history size
    Transaction* transactions;  // Dynamic array
    int top;                    // Index of top element
    int capacity;               // Current capacity
    int nextTransactionID;      // Auto-increment ID
    
    // Helper function to resize array if needed
    void resize();
    
public:
    // Constructor
    TransactionStack();
    
    // Destructor
    ~TransactionStack();
    
    // Add a transaction (push)
    int addTransaction(int studentID, int bookID, const std::string& studentName,
                       const std::string& bookTitle, const std::string& type);
    
    // Check if stack is empty
    bool isEmpty() const;
    
    // Get number of transactions
    int getSize() const;
    
    // Display recent N transactions (default 10)
    void displayRecentTransactions(int count = 10) const;
    
    // Display all transactions
    void displayAllTransactions() const;
    
    // Get transactions by student ID
    void displayStudentTransactions(int studentID) const;
    
    // Get transactions by book ID
    void displayBookTransactions(int bookID) const;
    
    // Search transaction by ID
    Transaction* getTransactionByID(int transactionID) const;
    
    // Get the last transaction (peek)
    Transaction* getLastTransaction() const;
    
    // Clear all transactions
    void clear();
    
    // Get statistics
    int getTotalBorrows() const;
    int getTotalReturns() const;
    
    // Save to file
    bool saveToFile(const std::string& filename) const;
    
    // Load from file
    bool loadFromFile(const std::string& filename);
};

#endif // TRANSACTION_STACK_H