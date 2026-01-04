// ============================================================================
// FILE: src/book_management/BookBST.h
// DEVELOPER: Talha Khan
// MODULE: Book Management (BST Core)
// DESCRIPTION: Binary Search Tree header for book catalog management
// ============================================================================

#ifndef BOOKBST_H
#define BOOKBST_H

#include "Book.h"
#include <vector>

/**
 * BST Node Structure
 * 
 * Each node in the Binary Search Tree contains:
 * - Book data
 * - Pointer to left child (books with smaller IDs)
 * - Pointer to right child (books with larger IDs)
 */
struct BSTNode {
    Book data;           // Book information stored in this node
    BSTNode* left;       // Pointer to left child
    BSTNode* right;      // Pointer to right child
    
    /**
     * Constructor
     * Creates a new BST node with given book data
     * 
     * @param book The book to store in this node
     */
    BSTNode(const Book& book) 
        : data(book), 
          left(nullptr), 
          right(nullptr) 
    {}
};

/**
 * BookBST Class
 * 
 * Binary Search Tree implementation for efficient book catalog management
 * 
 * KEY FEATURES:
 * - O(log n) average time complexity for search, insert, delete
 * - Books are ordered by bookID
 * - Inorder traversal gives sorted list of books
 * - Supports borrowing/returning operations
 * 
 * INTEGRATION POINTS:
 * - Javeria Afridi: Use for file save/load operations
 * - Zalan Khan: Use for GUI book management operations
 * - Farwa Eman: Use for student borrowing operations
 * 
 * PROJECT REQUIREMENTS MET:
 * ✓ Binary Search Tree for book catalog
 * ✓ Book ID as key for fast lookup
 * ✓ Add new book to catalog
 * ✓ Search book by ID (O(log n))
 * ✓ Display all books (inorder traversal - sorted by ID)
 * ✓ Update book quantity
 */
class BookBST {
private:
    BSTNode* root;  // Root node of the BST
    
    // ========================================================================
    // PRIVATE HELPER METHODS (Recursive implementations)
    // ========================================================================
    
    /**
     * Recursive helper for inserting a book
     * 
     * @param node Current node in recursion
     * @param book Book to insert
     * @return Updated node pointer
     */
    BSTNode* insertHelper(BSTNode* node, const Book& book);
    
    /**
     * Recursive helper for deleting a book
     * 
     * @param node Current node in recursion
     * @param bookID ID of book to delete
     * @return Updated node pointer
     */
    BSTNode* deleteHelper(BSTNode* node, int bookID);
    
    /**
     * Find minimum value node in a subtree (leftmost node)
     * Used in delete operation for finding inorder successor
     * 
     * @param node Root of subtree
     * @return Node with minimum value
     */
    BSTNode* findMin(BSTNode* node);
    
    /**
     * Recursive helper for searching a book
     * 
     * @param node Current node in recursion
     * @param bookID ID of book to search
     * @return Pointer to node containing the book, or nullptr if not found
     */
    BSTNode* searchHelper(BSTNode* node, int bookID);
    
    /**
     * Recursive helper for inorder traversal
     * Traverses tree in order: left -> root -> right
     * Results in sorted list of books by bookID
     * 
     * @param node Current node in recursion
     * @param books Vector to store books in sorted order
     */
    void inorderHelper(BSTNode* node, std::vector<Book>& books);
    
    /**
     * Recursively destroy all nodes in the tree
     * Used by destructor to prevent memory leaks
     * 
     * @param node Current node to destroy
     */
    void destroyTree(BSTNode* node);
    
    /**
     * Recursively count total nodes in tree
     * 
     * @param node Current node in recursion
     * @return Number of nodes in subtree
     */
    int countNodes(BSTNode* node);
    
public:
    // ========================================================================
    // CONSTRUCTOR & DESTRUCTOR
    // ========================================================================
    
    /**
     * Constructor
     * Initializes an empty BST
     */
    BookBST();
    
    /**
     * Destructor
     * Cleans up all dynamically allocated nodes
     * Prevents memory leaks
     */
    ~BookBST();
    
    // ========================================================================
    // CORE BST OPERATIONS (Required by Project Specification)
    // ========================================================================
    
    /**
     * Insert a new book into the catalog
     * 
     * Complexity: O(log n) average, O(n) worst case
     * 
     * @param book The book to insert
     * @return true if insertion successful, false if bookID already exists
     */
    bool insert(const Book& book);
    
    /**
     * Remove a book from the catalog by bookID
     * Handles three cases:
     * 1. Node with no children (leaf)
     * 2. Node with one child
     * 3. Node with two children (uses inorder successor)
     * 
     * Complexity: O(log n) average, O(n) worst case
     * 
     * @param bookID The ID of the book to remove
     * @return true if deletion successful, false if book not found
     */
    bool remove(int bookID);
    
    /**
     * Search for a book by bookID
     * 
     * Complexity: O(log n) average, O(n) worst case
     * 
     * @param bookID The ID of the book to search for
     * @return Pointer to the book if found, nullptr otherwise
     */
    Book* search(int bookID);
    
    /**
     * Get all books in sorted order (by bookID)
     * Uses inorder traversal of BST
     * 
     * Complexity: O(n)
     * 
     * @return Vector of books sorted by bookID
     */
    std::vector<Book> inorderTraversal();
    
    // ========================================================================
    // BOOK MANAGEMENT OPERATIONS (For Borrowing System Integration)
    // ========================================================================
    
    /**
     * Update book quantities
     * Validates that availableCount <= totalQuantity
     * Validates that both values are non-negative
     * 
     * @param bookID The book to update
     * @param newTotal New total quantity
     * @param newAvailable New available count
     * @return true if update successful, false if validation fails or book not found
     */
    bool updateQuantity(int bookID, int newTotal, int newAvailable);
    
    /**
     * Borrow a book (decrease available count by 1)
     * Used by student borrowing system
     * 
     * @param bookID The book to borrow
     * @return true if successful, false if book not found or unavailable
     */
    bool borrowBook(int bookID);
    
    /**
     * Return a book (increase available count by 1)
     * Used by student borrowing system
     * 
     * @param bookID The book to return
     * @return true if successful, false if book not found or already at max capacity
     */
    bool returnBook(int bookID);
    
    // ========================================================================
    // UTILITY OPERATIONS (For GUI and File Handling)
    // ========================================================================
    
    /**
     * Check if catalog is empty
     * 
     * @return true if catalog has no books, false otherwise
     */
    bool isEmpty() const;
    
    /**
     * Get total number of books in catalog
     * 
     * @return Number of books in the BST
     */
    int size();
    
    /**
     * Clear all books from catalog
     * Removes all nodes and frees memory
     */
    void clear();
    
    /**
     * Display all books in sorted order
     * Prints formatted output showing all books
     * Useful for testing and debugging
     */
    void displayAll();
    
    // ========================================================================
    // ADDITIONAL SEARCH OPERATIONS (Bonus Features)
    // ========================================================================
    
    /**
     * Search books by title (case-insensitive partial match)
     * Uses linear search through all books
     * 
     * Complexity: O(n)
     * 
     * @param title Title or partial title to search for
     * @return Vector of books matching the search criteria
     */
    std::vector<Book> searchByTitle(const std::string& title);
    
    /**
     * Search books by author (case-insensitive partial match)
     * Uses linear search through all books
     * 
     * Complexity: O(n)
     * 
     * @param author Author name or partial name to search for
     * @return Vector of books matching the search criteria
     */
    std::vector<Book> searchByAuthor(const std::string& author);
};

#endif // BOOKBST_H

// ============================================================================
// END OF FILE: BookBST.h
// ============================================================================