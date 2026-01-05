# Ibrahim Khan - Request Queue & Transaction History Implementation

## 📁 Your Files Location
```
/LibraryManagementSystem/src/request_queue/
├── RequestQueue.h          ✅ Header for Queue
├── RequestQueue.cpp        ✅ Implementation
├── TransactionStack.h      ✅ Header for History
├── TransactionStack.cpp    ✅ Implementation
└── TestRequestQueue.cpp    ✅ Test file
```

---

## 🎯 What You've Built

### 1. **Request Queue (FIFO)**
When a book is unavailable, students join a waiting queue. First person to request gets the book first when it's returned.

**Key Functions:**
- `addRequest()` - Add student to waiting list
- `processRequest()` - Give book to first person in line
- `cancelRequest()` - Student cancels their request
- `displayRequestsForBook()` - Show who's waiting for a specific book

### 2. **Transaction Stack (History)**
Records every borrow and return operation for tracking and reports.

**Key Functions:**
- `addTransaction()` - Record a new borrow/return
- `displayRecentTransactions()` - Show last 10 transactions
- `displayStudentTransactions()` - Show one student's history
- `getTotalBorrows()` / `getTotalReturns()` - Get statistics
- `saveToFile()` / `loadFromFile()` - Persist data

---

## 🔧 How to Compile & Test

### Step 1: Navigate to your directory
```bash
cd /LibraryManagementSystem/src/request_queue
```

### Step 2: Compile the test file
```bash
g++ -std=c++11 TestRequestQueue.cpp RequestQueue.cpp TransactionStack.cpp -o test_queue
```

### Step 3: Run the test
```bash
./test_queue
```

### Expected Output:
You should see:
- ✅ Requests being added to queue
- ✅ Queue displaying in FIFO order
- ✅ Transactions being recorded
- ✅ Statistics showing borrow/return counts
- ✅ File save/load working

---

## 🔗 Integration Points

### **What You RECEIVE from Farwa Eman (Student System):**
When a book is returned, Farwa's code will notify you:

```cpp
// Farwa calls this when book is returned
if (book_returned_successfully) {
    // Process next person in queue
    BookRequest* nextStudent = requestQueue.processRequest();
    if (nextStudent != nullptr) {
        // Notify that book is available for this student
        // ... issue book to them
        delete nextStudent;
    }
}
```

### **What You GIVE to Zalan Khan (GUI Integration):**
Zalan needs these functions for the GUI:

```cpp
// For "Request Queue" tab
requestQueue.displayAllRequests();           // Show all waiting students
requestQueue.displayRequestsForBook(bookID); // Show queue for one book
requestQueue.addRequest(sID, bID, name);     // When user clicks "Request Book"

// For "History" tab
transactionHistory.displayRecentTransactions(10);  // Show recent activity
transactionHistory.displayStudentTransactions(sID); // Student's history
transactionHistory.getTotalBorrows();              // Statistics
transactionHistory.getTotalReturns();              // Statistics
```

---

## 📊 Example Usage Workflow

### Scenario: Book is unavailable
1. Student 101 tries to borrow Book 501 (unavailable)
2. GUI shows "Book not available. Would you like to request?"
3. Student clicks "Yes"
4. Your code: `requestQueue.addRequest(101, 501, "Ali Ahmed")`
5. Your code: `transactionHistory.addTransaction(101, 501, "Ali Ahmed", "Data Structures", "REQUEST")`

### Scenario: Book is returned
1. Student 102 returns Book 501
2. Farwa's code updates book count
3. Farwa's code checks: `if (!requestQueue.isEmpty())`
4. Your code: `BookRequest* next = requestQueue.processRequest()`
5. System automatically issues book to next student
6. Your code records: `transactionHistory.addTransaction(..., "BORROW")`

---

## 🧪 Testing Checklist

Before pushing to GitHub, verify:

- [ ] **Queue Test**: Add 5 requests, process 2, cancel 1, display remaining
- [ ] **FIFO Test**: Verify first person added gets processed first
- [ ] **Duplicate Test**: Try adding same student+book twice (should reject)
- [ ] **Empty Queue Test**: Try processing when queue is empty (should handle gracefully)
- [ ] **Transaction Test**: Add 10 transactions, display recent 5
- [ ] **File I/O Test**: Save transactions, clear memory, load back (should match)
- [ ] **Statistics Test**: Add 3 borrows, 2 returns, verify counts (3, 2)
- [ ] **Search Test**: Find transactions by student ID and book ID

---

## 📤 GitHub Workflow

### Before First Commit
```bash
cd /LibraryManagementSystem
git pull origin main  # Get latest changes
git checkout -b ibrahim-request-queue  # Create your branch
```

### Daily Commits
```bash
# After completing work
git add src/request_queue/*
git status  # Verify correct files

git commit -m "Ibrahim: Implemented RequestQueue with FIFO logic"
# or
git commit -m "Ibrahim: Added TransactionStack with file I/O"
# or
git commit -m "Ibrahim: Fixed queue processing bug, added tests"

git push origin ibrahim-request-queue
```

### When Complete
```bash
# Final commit
git add src/request_queue/*
git commit -m "Ibrahim: Request queue and transaction history complete - ready for integration"
git push origin ibrahim-request-queue

# Then notify team leader to review and merge
```

### Commit Message Examples (Copy These):
```
✅ "Ibrahim: Initial RequestQueue structure with basic operations"
✅ "Ibrahim: Implemented FIFO queue with linked list"
✅ "Ibrahim: Added transaction history with array-based stack"
✅ "Ibrahim: Implemented file save/load for persistence"
✅ "Ibrahim: Added comprehensive test suite"
✅ "Ibrahim: Fixed memory leak in queue destructor"
✅ "Ibrahim: Request queue and transaction history complete"
```

---

## 🚫 Common Mistakes to Avoid

### ❌ DON'T:
1. **Modify student or book data directly** - Only read them, never change
2. **Break FIFO order** - Queue must be strictly first-in-first-out
3. **Forget to delete processed requests** - Memory leak!
4. **Skip testing edge cases** - Empty queue, full stack, etc.
5. **Push untested code** - Always run tests before commit

### ✅ DO:
1. **Test incrementally** - After each function, test it
2. **Use meaningful commit messages** - Others need to understand
3. **Coordinate with Farwa** - Your queue connects to her returns
4. **Document your code** - Add comments explaining logic
5. **Ask when stuck** - Team is there to help

---

## 🤝 Daily Coordination

### What to Share in Team Meeting:
**Day 1:** "Queue and Stack structures designed. Prototypes ready."
**Day 2:** "Queue implemented with add, process, cancel. FIFO tested."
**Day 3:** "Transaction history complete. File I/O working. Ready for integration."

### Questions to Ask:
- **To Farwa:** "When a book is returned, can you call my processRequest() function?"
- **To Zalan:** "What format do you need for displaying queue in GUI?"
- **To Talha:** "Can I get book title from your BST for transaction records?"

---

## 🎓 Key Concepts Explained

### Why FIFO for Requests?
**Fair system** - Person who requested first should get book first. Like a line at a store.

### Why Stack for History?
**Recent first** - Most recent transactions are most relevant. Stack naturally shows newest on top.

### Why Linked List for Queue?
**Dynamic size** - Don't know how many requests. Linked list grows/shrinks easily.

### Why Array for Stack?
**Fast access** - Need to search by transaction ID. Array gives O(1) access by index.

---

## 📝 Integration Example

```cpp
// This is how your code will be used in the main system

// When book is unavailable
if (book->availableCount == 0) {
    char choice;
    cout << "Book unavailable. Request it? (y/n): ";
    cin >> choice;
    
    if (choice == 'y') {
        requestQueue.addRequest(studentID, bookID, studentName);
    }
}

// When book is returned
void returnBook(int studentID, int bookID) {
    // ... Farwa's code to update book count ...
    
    // Record transaction
    transactionHistory.addTransaction(studentID, bookID, 
                                     studentName, bookTitle, "RETURN");
    
    // Check if anyone is waiting
    BookRequest* nextRequest = requestQueue.processRequest();
    if (nextRequest != nullptr) {
        cout << "Book auto-issued to: " << nextRequest->studentName << endl;
        
        // Issue to next person
        // ... code to borrow book ...
        
        transactionHistory.addTransaction(nextRequest->studentID, 
                                         nextRequest->bookID,
                                         nextRequest->studentName,
                                         bookTitle, "BORROW");
        delete nextRequest;
    }
}
```

---

## 🎯 Success Criteria

You're done when:
1. ✅ All 4 files compile without errors
2. ✅ Test file runs and all tests pass
3. ✅ Queue maintains FIFO order correctly
4. ✅ Transactions save and load from file
5. ✅ No memory leaks (run valgrind if available)
6. ✅ Code is pushed to GitHub with clear commits
7. ✅ Farwa and Zalan can integrate your functions
8. ✅ You can explain the logic in your own words

---

## 🆘 If You Get Stuck

### Compilation Error?
1. Check `#include` statements - correct filenames?
2. Check matching brackets `{}` and semicolons `;`
3. Share exact error with team

### Logical Error?
1. Add `cout` statements to trace execution
2. Test with simple data first (2-3 items)
3. Draw the queue/stack on paper

### Integration Issue?
1. Check function signatures match what others expect
2. Verify you're returning correct data types
3. Coordinate with Farwa and Zalan

---

## 🎉 You've Got This!

Your module is critical - without requests and history, the library system is incomplete. The queue ensures fairness, and the history provides accountability.

**Remember:** Start simple, test often, commit regularly, and communicate with your team!

**Good Luck! 🚀**