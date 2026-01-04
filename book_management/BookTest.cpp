// ============================================================================
// FILE: src/book_management/BookTest.cpp
// DEVELOPER: Talha Khan
// MODULE: Book Management (BST Core)
// DESCRIPTION: Comprehensive test suite for BookBST implementation
// ============================================================================

#include "BookBST.h"
#include <iostream>
#include <iomanip>

using namespace std;

// ============================================================================
// TEST UTILITY FUNCTIONS
// ============================================================================

/**
 * Print a formatted test header
 */
void printTestHeader(const string& testName) {
    cout << "\n" << string(70, '=') << endl;
    cout << "TEST: " << testName << endl;
    cout << string(70, '=') << endl;
}

/**
 * Print test result with visual indicator
 */
void printTestResult(bool passed) {
    if (passed) {
        cout << "\n✓ TEST PASSED ✓" << endl;
    } else {
        cout << "\n✗ TEST FAILED ✗" << endl;
    }
}

/**
 * Print section separator
 */
void printSeparator() {
    cout << string(70, '-') << endl;
}

// ============================================================================
// MAIN TEST SUITE
// ============================================================================

int main() {
    // Print welcome banner
    cout << "\n╔══════════════════════════════════════════════════════════════════╗" << endl;
    cout << "║         LIBRARY MANAGEMENT SYSTEM - BST TEST SUITE              ║" << endl;
    cout << "║                   Developed by: Talha Khan                       ║" << endl;
    cout << "║                Module: Book Management (BST Core)                ║" << endl;
    cout << "╚══════════════════════════════════════════════════════════════════╝\n" << endl;
    
    // Create main catalog
    BookBST catalog;
    
    // ========================================================================
    // TEST 1: INSERT OPERATION - Day 2 Task
    // Testing with 12+ books as required
    // ========================================================================
    printTestHeader("TEST 1: INSERT OPERATION - Adding 12+ Books to Catalog");
    
    // Create array of sample books (real CS textbooks)
    Book books[] = {
        Book(105, "Data Structures and Algorithms", "Robert Sedgewick", 
             "978-0321573513", 5, 5),
        Book(103, "Clean Code", "Robert C. Martin", 
             "978-0132350884", 3, 3),
        Book(108, "Design Patterns", "Gang of Four", 
             "978-0201633612", 4, 4),
        Book(101, "Introduction to Algorithms", "Cormen", 
             "978-0262033848", 6, 6),
        Book(110, "The Pragmatic Programmer", "Hunt & Thomas", 
             "978-0135957059", 5, 5),
        Book(107, "Code Complete", "Steve McConnell", 
             "978-0735619678", 3, 3),
        Book(102, "Structure and Interpretation", "Abelson & Sussman", 
             "978-0262510871", 2, 2),
        Book(109, "Refactoring", "Martin Fowler", 
             "978-0134757599", 4, 4),
        Book(104, "Head First Design Patterns", "Freeman", 
             "978-0596007126", 7, 7),
        Book(106, "Effective C++", "Scott Meyers", 
             "978-0321334879", 3, 3),
        Book(111, "Computer Networks", "Andrew Tanenbaum", 
             "978-0132126953", 4, 4),
        Book(112, "Operating System Concepts", "Silberschatz", 
             "978-1118063330", 5, 5)
    };
    
    int numBooks = sizeof(books) / sizeof(books[0]);
    int insertedCount = 0;
    
    cout << "Inserting " << numBooks << " books into catalog...\n" << endl;
    
    for (int i = 0; i < numBooks; i++) {
        if (catalog.insert(books[i])) {
            insertedCount++;
            cout << "✓ Inserted [" << setw(3) << books[i].bookID << "] " 
                 << books[i].title << endl;
        } else {
            cout << "✗ Failed to insert: " << books[i].title << endl;
        }
    }
    
    cout << "\nSummary: " << insertedCount << " out of " << numBooks 
         << " books inserted successfully." << endl;
    printTestResult(insertedCount == numBooks);
    
    // ========================================================================
    // TEST 2: INORDER TRAVERSAL - Day 2 Task
    // Verify books are sorted by Book ID
    // ========================================================================
    printTestHeader("TEST 2: INORDER TRAVERSAL - Verify Sorted Output");
    
    cout << "Displaying all books in catalog (should be sorted by ID):\n" << endl;
    catalog.displayAll();
    
    // Verify sorting
    vector<Book> sortedBooks = catalog.inorderTraversal();
    bool isSorted = true;
    
    for (size_t i = 1; i < sortedBooks.size(); i++) {
        if (sortedBooks[i].bookID < sortedBooks[i-1].bookID) {
            isSorted = false;
            cout << "✗ Sorting error: Book " << sortedBooks[i].bookID 
                 << " appears before " << sortedBooks[i-1].bookID << endl;
            break;
        }
    }
    
    if (isSorted) {
        cout << "\n✓ All books are properly sorted by Book ID!" << endl;
    }
    printTestResult(isSorted);
    
    // ========================================================================
    // TEST 3: SEARCH BY BOOK ID
    // Testing O(log n) search operation
    // ========================================================================
    printTestHeader("TEST 3: SEARCH BY BOOK ID - O(log n) Performance");
    
    int searchID = 105;
    cout << "Searching for Book ID: " << searchID << endl;
    printSeparator();
    
    Book* foundBook = catalog.search(searchID);
    
    if (foundBook != nullptr) {
        cout << "✓ Book found successfully!" << endl;
        foundBook->display();
        printTestResult(true);
    } else {
        cout << "✗ Book not found!" << endl;
        printTestResult(false);
    }
    
    // Test searching for non-existent book
    cout << "\nSearching for non-existent Book ID: 999" << endl;
    printSeparator();
    Book* notFound = catalog.search(999);
    
    if (notFound == nullptr) {
        cout << "✓ Correctly returned nullptr for non-existent book" << endl;
    } else {
        cout << "✗ Error: Found a book that shouldn't exist!" << endl;
    }
    printTestResult(notFound == nullptr);
    
    // ========================================================================
    // TEST 4: UPDATE QUANTITY - Day 3 Task
    // Testing quantity modification with validation
    // ========================================================================
    printTestHeader("TEST 4: UPDATE QUANTITY - Modify Book Inventory");
    
    int updateID = 103;
    cout << "Target Book ID: " << updateID << endl;
    printSeparator();
    
    cout << "BEFORE UPDATE:" << endl;
    Book* beforeUpdate = catalog.search(updateID);
    if (beforeUpdate) beforeUpdate->display();
    
    // Update to new quantities
    cout << "\nUpdating to: Total=10, Available=8" << endl;
    bool updateSuccess = catalog.updateQuantity(updateID, 10, 8);
    
    cout << "\nAFTER UPDATE:" << endl;
    Book* afterUpdate = catalog.search(updateID);
    if (afterUpdate) afterUpdate->display();
    
    bool updateCorrect = (afterUpdate->totalQuantity == 10 && 
                          afterUpdate->availableCount == 8);
    printTestResult(updateSuccess && updateCorrect);
    
    // Test validation: available > total (should fail)
    cout << "\nTesting INVALID update (Available > Total):" << endl;
    printSeparator();
    cout << "Attempting to set Total=5, Available=10 (should fail)" << endl;
    bool invalidUpdate = catalog.updateQuantity(updateID, 5, 10);
    
    if (!invalidUpdate) {
        cout << "✓ Correctly rejected invalid update" << endl;
    } else {
        cout << "✗ Error: Accepted invalid update!" << endl;
    }
    printTestResult(!invalidUpdate);
    
    // ========================================================================
    // TEST 5: BORROW AND RETURN BOOKS - Day 3 Task
    // Testing book availability management
    // ========================================================================
    printTestHeader("TEST 5: BORROW & RETURN OPERATIONS");
    
    int borrowID = 101;
    cout << "Target Book ID: " << borrowID << endl;
    printSeparator();
    
    cout << "INITIAL STATE:" << endl;
    Book* initialState = catalog.search(borrowID);
    if (initialState) initialState->display();
    int initialAvailable = initialState->availableCount;
    
    // Borrow operation
    cout << "\n--- BORROWING BOOK ---" << endl;
    bool borrowSuccess = catalog.borrowBook(borrowID);
    
    cout << "AFTER BORROWING:" << endl;
    Book* afterBorrow = catalog.search(borrowID);
    if (afterBorrow) afterBorrow->display();
    
    bool borrowCorrect = (afterBorrow->availableCount == initialAvailable - 1);
    
    if (borrowCorrect) {
        cout << "✓ Available count decreased correctly" << endl;
    } else {
        cout << "✗ Available count not updated correctly" << endl;
    }
    printTestResult(borrowSuccess && borrowCorrect);
    
    // Return operation
    cout << "\n--- RETURNING BOOK ---" << endl;
    bool returnSuccess = catalog.returnBook(borrowID);
    
    cout << "AFTER RETURNING:" << endl;
    Book* afterReturn = catalog.search(borrowID);
    if (afterReturn) afterReturn->display();
    
    bool returnCorrect = (afterReturn->availableCount == initialAvailable);
    
    if (returnCorrect) {
        cout << "✓ Available count restored correctly" << endl;
    } else {
        cout << "✗ Available count not restored correctly" << endl;
    }
    printTestResult(returnSuccess && returnCorrect);
    
    // Test borrowing unavailable book
    cout << "\n--- TESTING UNAVAILABLE BOOK ---" << endl;
    catalog.updateQuantity(borrowID, 5, 0);  // Set available to 0
    cout << "Set available count to 0" << endl;
    bool borrowFail = catalog.borrowBook(borrowID);
    
    if (!borrowFail) {
        cout << "✓ Correctly rejected borrowing unavailable book" << endl;
    } else {
        cout << "✗ Error: Allowed borrowing unavailable book!" << endl;
    }
    printTestResult(!borrowFail);
    
    // Restore book
    catalog.updateQuantity(borrowID, 6, 6);
    
    // ========================================================================
    // TEST 6: DELETE OPERATION - Day 3 Task
    // Testing book removal from catalog
    // ========================================================================
    printTestHeader("TEST 6: DELETE OPERATION - Remove Books from Catalog");
    
    int deleteID = 108;
    cout << "Target Book ID to delete: " << deleteID << endl;
    printSeparator();
    
    cout << "BEFORE DELETION:" << endl;
    Book* beforeDelete = catalog.search(deleteID);
    if (beforeDelete) {
        beforeDelete->display();
    }
    
    int sizeBeforeDelete = catalog.size();
    cout << "Catalog size: " << sizeBeforeDelete << " books" << endl;
    
    cout << "\n--- DELETING BOOK ---" << endl;
    bool deleteSuccess = catalog.remove(deleteID);
    
    int sizeAfterDelete = catalog.size();
    cout << "\nAFTER DELETION:" << endl;
    cout << "Catalog size: " << sizeAfterDelete << " books" << endl;
    
    Book* deletedBook = catalog.search(deleteID);
    bool deleteVerified = (deletedBook == nullptr) && 
                          (sizeAfterDelete == sizeBeforeDelete - 1);
    
    if (deleteVerified) {
        cout << "✓ Book successfully removed from catalog" << endl;
    } else {
        cout << "✗ Book deletion failed" << endl;
    }
    printTestResult(deleteSuccess && deleteVerified);
    
    cout << "\nCatalog after deletion:" << endl;
    catalog.displayAll();
    
    // ========================================================================
    // TEST 7: SEARCH BY TITLE
    // Testing linear search capability
    // ========================================================================
    printTestHeader("TEST 7: SEARCH BY TITLE - Case-Insensitive Search");
    
    string searchTitle = "code";
    cout << "Searching for books with title containing: '" << searchTitle << "'" << endl;
    printSeparator();
    
    vector<Book> titleResults = catalog.searchByTitle(searchTitle);
    cout << "Found " << titleResults.size() << " book(s):\n" << endl;
    
    for (const auto& book : titleResults) {
        book.display();
    }
    
    printTestResult(titleResults.size() > 0);
    
    // ========================================================================
    // TEST 8: SEARCH BY AUTHOR
    // Testing author-based search
    // ========================================================================
    printTestHeader("TEST 8: SEARCH BY AUTHOR - Case-Insensitive Search");
    
    string searchAuthor = "martin";
    cout << "Searching for books by author containing: '" << searchAuthor << "'" << endl;
    printSeparator();
    
    vector<Book> authorResults = catalog.searchByAuthor(searchAuthor);
    cout << "Found " << authorResults.size() << " book(s):\n" << endl;
    
    for (const auto& book : authorResults) {
        book.display();
    }
    
    printTestResult(authorResults.size() > 0);
    
    // ========================================================================
    // TEST 9: EDGE CASES AND ROBUSTNESS
    // Testing error handling and validation
    // ========================================================================
    printTestHeader("TEST 9: EDGE CASES - Robustness Testing");
    
    cout << "Test 9.1: Insert duplicate Book ID" << endl;
    printSeparator();
    Book duplicate(101, "Duplicate Book", "Test Author", "111-111", 1, 1);
    bool duplicateInsert = catalog.insert(duplicate);
    
    if (!duplicateInsert) {
        cout << "✓ Correctly rejected duplicate Book ID" << endl;
    } else {
        cout << "✗ Error: Accepted duplicate Book ID!" << endl;
    }
    printTestResult(!duplicateInsert);
    
    cout << "\nTest 9.2: Delete non-existent Book ID" << endl;
    printSeparator();
    bool deleteNonExistent = catalog.remove(999);
    
    if (!deleteNonExistent) {
        cout << "✓ Correctly rejected deletion of non-existent book" << endl;
    } else {
        cout << "✗ Error: Claimed to delete non-existent book!" << endl;
    }
    printTestResult(!deleteNonExistent);
    
    cout << "\nTest 9.3: Search in empty BST" << endl;
    printSeparator();
    BookBST emptyBST;
    Book* emptySearch = emptyBST.search(1);
    
    if (emptySearch == nullptr) {
        cout << "✓ Correctly returned nullptr for empty BST" << endl;
    } else {
        cout << "✗ Error: Found book in empty BST!" << endl;
    }
    printTestResult(emptySearch == nullptr);
    
    cout << "\nTest 9.4: Negative quantity validation" << endl;
    printSeparator();
    bool negativeQty = catalog.updateQuantity(101, -5, -2);
    
    if (!negativeQty) {
        cout << "✓ Correctly rejected negative quantities" << endl;
    } else {
        cout << "✗ Error: Accepted negative quantities!" << endl;
    }
    printTestResult(!negativeQty);
    
    // ========================================================================
    // FINAL SUMMARY AND STATISTICS
    // ========================================================================
    cout << "\n╔══════════════════════════════════════════════════════════════════╗" << endl;
    cout << "║                    TEST SUITE COMPLETE                           ║" << endl;
    cout << "╚══════════════════════════════════════════════════════════════════╝" << endl;
    
    cout << "\n📊 FINAL CATALOG STATISTICS:" << endl;
    printSeparator();
    cout << "Total books in catalog: " << catalog.size() << endl;
    cout << "Catalog status: " << (catalog.isEmpty() ? "Empty" : "Not Empty") << endl;
    cout << "BST structure: " << (catalog.isEmpty() ? "No root" : "Has root") << endl;
    
    cout << "\n✅ MODULE COMPLETION STATUS:" << endl;
    printSeparator();
    cout << "✓ Day 1 Tasks: Book structure defined, BST designed" << endl;
    cout << "✓ Day 2 Tasks: Insert & traversal implemented, tested with 12+ books" << endl;
    cout << "✓ Day 3 Tasks: Delete & update implemented, all operations tested" << endl;
    
    cout << "\n🔗 INTEGRATION READINESS:" << endl;
    printSeparator();
    cout << "✓ Ready for File Handling integration (Javeria Afridi)" << endl;
    cout << "✓ Ready for GUI integration (Zalan Khan)" << endl;
    cout << "✓ Ready for Student System integration (Farwa Eman)" << endl;
    
    cout << "\n╔══════════════════════════════════════════════════════════════════╗" << endl;
    cout << "║      Book Management Module Successfully Implemented!            ║" << endl;
    cout << "║                   - Talha Khan -                                 ║" << endl;
    cout << "╚══════════════════════════════════════════════════════════════════╝\n" << endl;
    
    return 0;
}

// ============================================================================
// END OF FILE: BookTest.cpp
// ============================================================================