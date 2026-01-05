#include "RequestQueue.h"
#include "TransactionStack.h"
#include <iostream>

void testRequestQueue() {
    std::cout << "\n========== TESTING REQUEST QUEUE ==========\n\n";
    
    RequestQueue queue;
    
    // Test 1: Add requests
    std::cout << "Test 1: Adding requests\n";
    queue.addRequest(101, 501, "Ali Ahmed");
    queue.addRequest(102, 501, "Sara Khan");
    queue.addRequest(103, 502, "Ahmed Raza");
    queue.addRequest(104, 501, "Fatima Ali");
    
    // Test 2: Display all requests
    std::cout << "\nTest 2: Display all requests\n";
    queue.displayAllRequests();
    
    // Test 3: Display requests for specific book
    std::cout << "\nTest 3: Display requests for Book ID 501\n";
    queue.displayRequestsForBook(501);
    
    // Test 4: Check duplicate request
    std::cout << "\nTest 4: Try to add duplicate request\n";
    queue.addRequest(101, 501, "Ali Ahmed");
    
    // Test 5: Process request
    std::cout << "\nTest 5: Process first request\n";
    BookRequest* processed = queue.processRequest();
    if (processed) {
        std::cout << "Processed request for Student: " << processed->studentName 
                  << " (ID: " << processed->studentID << ")\n";
        delete processed;  // Clean up
    }
    queue.displayAllRequests();
    
    // Test 6: Cancel a request
    std::cout << "\nTest 6: Cancel request for Student 103, Book 502\n";
    queue.cancelRequest(103, 502);
    queue.displayAllRequests();
    
    // Test 7: Check queue size
    std::cout << "\nTest 7: Queue size = " << queue.getSize() << "\n";
    
    std::cout << "\n========== REQUEST QUEUE TEST COMPLETE ==========\n";
}

void testTransactionStack() {
    std::cout << "\n\n========== TESTING TRANSACTION STACK ==========\n\n";
    
    TransactionStack history;
    
    // Test 1: Add transactions
    std::cout << "Test 1: Adding transactions\n";
    int txn1 = history.addTransaction(101, 501, "Ali Ahmed", "Data Structures", "BORROW");
    std::cout << "Transaction ID: " << txn1 << " created\n";
    
    int txn2 = history.addTransaction(102, 502, "Sara Khan", "Algorithms", "BORROW");
    std::cout << "Transaction ID: " << txn2 << " created\n";
    
    int txn3 = history.addTransaction(103, 503, "Ahmed Raza", "C++ Programming", "BORROW");
    std::cout << "Transaction ID: " << txn3 << " created\n";
    
    int txn4 = history.addTransaction(101, 501, "Ali Ahmed", "Data Structures", "RETURN");
    std::cout << "Transaction ID: " << txn4 << " created\n";
    
    int txn5 = history.addTransaction(104, 504, "Fatima Ali", "Database Systems", "BORROW");
    std::cout << "Transaction ID: " << txn5 << " created\n";
    
    // Test 2: Display recent transactions
    std::cout << "\nTest 2: Display recent 3 transactions\n";
    history.displayRecentTransactions(3);
    
    // Test 3: Display all transactions
    std::cout << "\nTest 3: Display all transactions\n";
    history.displayAllTransactions();
    
    // Test 4: Display student transactions
    std::cout << "\nTest 4: Display transactions for Student 101\n";
    history.displayStudentTransactions(101);
    
    // Test 5: Display book transactions
    std::cout << "\nTest 5: Display transactions for Book 501\n";
    history.displayBookTransactions(501);
    
    // Test 6: Get statistics
    std::cout << "\nTest 6: Statistics\n";
    std::cout << "Total Borrows: " << history.getTotalBorrows() << "\n";
    std::cout << "Total Returns: " << history.getTotalReturns() << "\n";
    std::cout << "Total Transactions: " << history.getSize() << "\n";
    
    // Test 7: Save to file
    std::cout << "\nTest 7: Save to file\n";
    history.saveToFile("../data/transactions.txt");
    
    // Test 8: Load from file
    std::cout << "\nTest 8: Load from file\n";
    TransactionStack newHistory;
    newHistory.loadFromFile("../data/transactions.txt");
    newHistory.displayRecentTransactions(3);
    
    std::cout << "\n========== TRANSACTION STACK TEST COMPLETE ==========\n";
}

int main() {
    std::cout << "==============================================\n";
    std::cout << "  REQUEST QUEUE & TRANSACTION HISTORY TEST  \n";
    std::cout << "  Ibrahim Khan - Module Implementation      \n";
    std::cout << "==============================================\n";
    
    testRequestQueue();
    testTransactionStack();
    
    std::cout << "\n\n==============================================\n";
    std::cout << "       ALL TESTS COMPLETED SUCCESSFULLY      \n";
    std::cout << "==============================================\n\n";
    
    return 0;
}