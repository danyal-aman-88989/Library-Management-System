<<<<<<< HEAD
# 📚 Book Management Module (BST Core)

**Developer:** Talha Khan  
**Module:** Book Catalog Management using Binary Search Tree  
**Status:** ✅ Complete and Ready for Integration

---

## 📋 Overview

This module implements the **Book Catalog** for our Library Management System using a **Binary Search Tree (BST)**. It provides fast O(log n) search operations and maintains books in sorted order by Book ID.

### Features Implemented
✅ Insert new books  
✅ Search books by ID (O(log n))  
✅ Delete books from catalog  
✅ Update book quantities  
✅ Borrow/Return operations  
✅ Display all books in sorted order  
✅ Search by title and author (bonus)  

---

## 🏗️ File Structure

```
book_management/
├── Book.h              # Book structure definition
├── BookBST.h           # BST class interface
├── BookBST.cpp         # BST implementation
├── BookTest.cpp        # Test suite (optional)
├── Makefile            # For Linux/Mac
├── build_and_run.bat   # For Windows
└── README.md           # This file
```

---

## 🚀 How to Build and Test

### For Windows Users:
```powershell
# Navigate to book_management folder
cd LibraryManagementSystem\src\book_management

# Option 1: Use batch script (easiest)
.\build_and_run.bat

# Option 2: Compile manually
g++ -std=c++11 -Wall -o booktest.exe BookBST.cpp BookTest.cpp
.\booktest.exe
```

### For Linux/Mac Users:
```bash
# Navigate to book_management folder
cd LibraryManagementSystem/src/book_management

# Option 1: Use Makefile
make run

# Option 2: Compile manually
g++ -std=c++11 -Wall -o booktest BookBST.cpp BookTest.cpp
./booktest
```

---

## 🔌 Integration Guide for Team Members

### For **Javeria Afridi** (File Handling Module)

**Files you need:**
- `Book.h` - Book structure definition
- `BookBST.h` - BST interface

**How to use:**

```cpp
#include "../book_management/Book.h"
#include "../book_management/BookBST.h"

// To save books to file
void saveToFile(BookBST& catalog, const string& filename) {
    ofstream file(filename);
    vector<Book> books = catalog.inorderTraversal();
    
    // Write header
    file << "BookID,Title,Author,ISBN,TotalQuantity,AvailableCount\n";
    
    // Write each book
    for (const auto& book : books) {
        file << book.bookID << ","
             << book.title << ","
             << book.author << ","
             << book.isbn << ","
             << book.totalQuantity << ","
             << book.availableCount << "\n";
    }
    file.close();
}

// To load books from file
void loadFromFile(BookBST& catalog, const string& filename) {
    ifstream file(filename);
    string line;
    getline(file, line); // Skip header
    
    while (getline(file, line)) {
        // Parse CSV line and create Book object
        // Then: catalog.insert(book);
    }
    file.close();
}
```

**CSV Format:**
```csv
BookID,Title,Author,ISBN,TotalQuantity,AvailableCount
101,Introduction to Algorithms,Cormen,978-0262033848,6,6
102,Clean Code,Robert Martin,978-0132350884,3,3
```

---

### For **Zalan Khan** (GUI Integration Module)

**Files you need:**
- `Book.h` - Book structure definition
- `BookBST.h` - BST interface

**How to use:**

```cpp
#include "../book_management/Book.h"
#include "../book_management/BookBST.h"

// Global or class member
BookBST catalog;

// Add book from GUI form
void onAddBookButtonClicked() {
    int id = getBookIDFromForm();
    string title = getTitleFromForm();
    string author = getAuthorFromForm();
    string isbn = getISBNFromForm();
    int total = getTotalQuantityFromForm();
    
    Book newBook(id, title, author, isbn, total, total);
    
    if (catalog.insert(newBook)) {
        showMessage("Book added successfully!");
        refreshBookTable();
    } else {
        showError("Book ID already exists!");
    }
}

// Search book for display
void onSearchButtonClicked() {
    int searchID = getSearchIDFromForm();
    Book* book = catalog.search(searchID);
    
    if (book != nullptr) {
        displayBookDetails(*book);
    } else {
        showError("Book not found!");
    }
}

// Get all books for table
void refreshBookTable() {
    clearTable();
    vector<Book> allBooks = catalog.inorderTraversal();
    
    for (const auto& book : allBooks) {
        addRowToTable(book.bookID, book.title, book.author, 
                      book.availableCount, book.totalQuantity);
    }
}

// Issue book operation
void onIssueBookButtonClicked() {
    int bookID = getBookIDFromForm();
    
    if (catalog.borrowBook(bookID)) {
        showMessage("Book issued successfully!");
        refreshBookTable();
    } else {
        showError("Book not available!");
    }
}

// Return book operation
void onReturnBookButtonClicked() {
    int bookID = getBookIDFromForm();
    
    if (catalog.returnBook(bookID)) {
        showMessage("Book returned successfully!");
        refreshBookTable();
    } else {
        showError("Error returning book!");
    }
}
```

---

### For **Farwa Eman** (Student & Borrowing System)

**Files you need:**
- `Book.h` - Book structure definition
- `BookBST.h` - BST interface

**How to use:**

```cpp
#include "../book_management/Book.h"
#include "../book_management/BookBST.h"

// When student borrows a book
bool issueBookToStudent(BookBST& catalog, int studentID, int bookID) {
    // First check if book exists and is available
    Book* book = catalog.search(bookID);
    
    if (book == nullptr) {
        cout << "Book not found!" << endl;
        return false;
    }
    
    if (!book->isAvailable()) {
        cout << "Book not available!" << endl;
        return false;
    }
    
    // Borrow the book (decreases available count)
    if (catalog.borrowBook(bookID)) {
        // Add to student's borrowed books list
        // (Your student management code here)
        return true;
    }
    
    return false;
}

// When student returns a book
bool returnBookFromStudent(BookBST& catalog, int studentID, int bookID) {
    // Return the book (increases available count)
    if (catalog.returnBook(bookID)) {
        // Remove from student's borrowed books list
        // (Your student management code here)
        return true;
    }
    
    return false;
}
```

---

## 📚 API Reference - Quick Guide

### Core Operations

```cpp
BookBST catalog;  // Create catalog

// Insert a book
Book book(101, "Title", "Author", "ISBN", 5, 5);
catalog.insert(book);  // Returns true if successful

// Search by ID
Book* found = catalog.search(101);  // Returns pointer or nullptr

// Delete a book
catalog.remove(101);  // Returns true if successful

// Get all books sorted by ID
vector<Book> allBooks = catalog.inorderTraversal();

// Check if available
Book* book = catalog.search(101);
if (book && book->isAvailable()) {
    // Book has copies available
}
```

### Book Management

```cpp
// Borrow a book (decrease available count)
catalog.borrowBook(101);

// Return a book (increase available count)
catalog.returnBook(101);

// Update quantities
catalog.updateQuantity(101, newTotal, newAvailable);
```

### Utility Functions

```cpp
// Check if empty
if (catalog.isEmpty()) { ... }

// Get size
int totalBooks = catalog.size();

// Display all
catalog.displayAll();  // Prints all books

// Search by title (bonus)
vector<Book> results = catalog.searchByTitle("algorithm");

// Search by author (bonus)
vector<Book> results = catalog.searchByAuthor("martin");
```

---

## 📊 Book Structure

```cpp
struct Book {
    int bookID;              // Primary key (unique)
    string title;            // Book title
    string author;           // Author name
    string isbn;             // ISBN number
    int totalQuantity;       // Total copies owned
    int availableCount;      // Currently available
};
```

---

## ⚠️ Important Notes

### Validation Rules:
- ❌ Cannot insert duplicate Book IDs
- ❌ Available count cannot be negative
- ❌ Available count cannot exceed total quantity
- ❌ Cannot borrow if availableCount is 0

### Thread Safety:
- ⚠️ This BST is **NOT thread-safe**
- If using multiple threads, add mutex locks

### Memory Management:
- ✅ Destructor properly cleans up all nodes
- ✅ No memory leaks

---

## 🧪 Testing

Run the test suite to verify everything works:

```bash
# Compile and run tests
g++ -std=c++11 -Wall -o booktest BookBST.cpp BookTest.cpp
./booktest
```

All 9 tests should pass:
1. Insert Operation (12 books)
2. Inorder Traversal (sorted output)
3. Search by ID
4. Update Quantity
5. Borrow/Return Operations
6. Delete Operation
7. Search by Title
8. Search by Author
9. Edge Cases

---

## 📞 Contact

**Module Owner:** Talha Khan  
**Status:** Ready for Integration  

For questions or issues:
1. Check this README first
2. Review the code comments in .h and .cpp files
3. Contact me on team WhatsApp group

---

## 🎯 Quick Start Checklist for Team

- [ ] Read this README
- [ ] Include Book.h and BookBST.h in your code
- [ ] Test with sample books
- [ ] Verify integration works
- [ ] Ask questions if stuck

---

## 📝 Version History

**Version 1.0** (Day 3 Complete)
- ✅ All BST operations implemented
- ✅ Borrow/Return functionality
- ✅ Search by title/author
- ✅ Comprehensive testing
- ✅ Full documentation

---

*Last Updated: [Current Date]*  
*Module: Book Management (BST Core)*  
*Developer: Talha Khan*  
*Status: Production Ready* ✅
=======
# Library-Managment-System
Data Structures Final lab Project 
>>>>>>> 38d37cf35255d9cf3441d88c19e993736c6a4a6d
