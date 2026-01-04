// ============================================================================
// FILE: src/book_management/BookBST.cpp
// DEVELOPER: Talha Khan
// MODULE: Book Management (BST Core)
// DESCRIPTION: Binary Search Tree implementation for book catalog
// ============================================================================

#include "BookBST.h"
#include <iostream>
#include <algorithm>

// ============================================================================
// CONSTRUCTOR & DESTRUCTOR
// ============================================================================

/**
 * Constructor
 * Initializes an empty Binary Search Tree
 */
BookBST::BookBST() : root(nullptr) {
    // Empty tree - root points to nothing
}

/**
 * Destructor
 * Recursively deletes all nodes to prevent memory leaks
 */
BookBST::~BookBST() {
    destroyTree(root);
}

/**
 * Recursively destroy all nodes in the tree
 * Post-order traversal: destroy children first, then parent
 */
void BookBST::destroyTree(BSTNode* node) {
    if (node != nullptr) {
        destroyTree(node->left);   // Destroy left subtree
        destroyTree(node->right);  // Destroy right subtree
        delete node;               // Delete current node
    }
}

// ============================================================================
// UTILITY OPERATIONS
// ============================================================================

/**
 * Check if tree is empty
 */
bool BookBST::isEmpty() const {
    return root == nullptr;
}

/**
 * Get total number of books in BST
 */
int BookBST::size() {
    return countNodes(root);
}

/**
 * Helper: Recursively count nodes in tree
 */
int BookBST::countNodes(BSTNode* node) {
    if (node == nullptr) {
        return 0;
    }
    return 1 + countNodes(node->left) + countNodes(node->right);
}

/**
 * Clear all books from BST
 */
void BookBST::clear() {
    destroyTree(root);
    root = nullptr;
}

// ============================================================================
// INSERT OPERATION
// Time Complexity: O(log n) average, O(n) worst case
// ============================================================================

/**
 * Insert a new book into the catalog
 * Returns false if bookID already exists (no duplicates allowed)
 */
bool BookBST::insert(const Book& book) {
    // Check for duplicate bookID before inserting
    if (search(book.bookID) != nullptr) {
        std::cerr << "Error: Book with ID " << book.bookID 
                  << " already exists in catalog!" << std::endl;
        return false;
    }
    
    // Insert the book
    root = insertHelper(root, book);
    return true;
}

/**
 * Recursive helper for insert operation
 * 
 * Algorithm:
 * 1. If current node is null, create new node here
 * 2. If book.bookID < current node's bookID, go left
 * 3. If book.bookID > current node's bookID, go right
 * 4. Return updated node pointer
 */
BSTNode* BookBST::insertHelper(BSTNode* node, const Book& book) {
    // Base case: found the insertion position
    if (node == nullptr) {
        return new BSTNode(book);
    }
    
    // Recursive case: traverse left or right based on bookID
    if (book.bookID < node->data.bookID) {
        // Book ID is smaller, insert in left subtree
        node->left = insertHelper(node->left, book);
    } 
    else if (book.bookID > node->data.bookID) {
        // Book ID is larger, insert in right subtree
        node->right = insertHelper(node->right, book);
    }
    // Note: Equal case is already handled in insert() function
    
    return node;
}

// ============================================================================
// SEARCH OPERATION
// Time Complexity: O(log n) average, O(n) worst case
// ============================================================================

/**
 * Search for a book by bookID
 * Returns pointer to book if found, nullptr otherwise
 */
Book* BookBST::search(int bookID) {
    BSTNode* result = searchHelper(root, bookID);
    return (result != nullptr) ? &(result->data) : nullptr;
}

/**
 * Recursive helper for search operation
 * 
 * Algorithm:
 * 1. If node is null or bookID matches, return node
 * 2. If bookID < current node's bookID, search left
 * 3. If bookID > current node's bookID, search right
 */
BSTNode* BookBST::searchHelper(BSTNode* node, int bookID) {
    // Base cases
    if (node == nullptr || node->data.bookID == bookID) {
        return node;
    }
    
    // Recursive search in appropriate subtree
    if (bookID < node->data.bookID) {
        return searchHelper(node->left, bookID);
    } else {
        return searchHelper(node->right, bookID);
    }
}

// ============================================================================
// DELETE OPERATION
// Time Complexity: O(log n) average, O(n) worst case
// ============================================================================

/**
 * Remove a book from catalog by bookID
 * Returns false if book doesn't exist
 */
bool BookBST::remove(int bookID) {
    // Check if book exists
    if (search(bookID) == nullptr) {
        std::cerr << "Error: Book with ID " << bookID 
                  << " not found in catalog!" << std::endl;
        return false;
    }
    
    root = deleteHelper(root, bookID);
    return true;
}

/**
 * Recursive helper for delete operation
 * 
 * Handles three cases:
 * Case 1: Node has no children (leaf) - simply remove
 * Case 2: Node has one child - replace with child
 * Case 3: Node has two children - replace with inorder successor
 */
BSTNode* BookBST::deleteHelper(BSTNode* node, int bookID) {
    // Base case: book not found
    if (node == nullptr) {
        return nullptr;
    }
    
    // Traverse to find the node to delete
    if (bookID < node->data.bookID) {
        node->left = deleteHelper(node->left, bookID);
    } 
    else if (bookID > node->data.bookID) {
        node->right = deleteHelper(node->right, bookID);
    } 
    else {
        // Node found! Handle deletion based on number of children
        
        // Case 1: Node with only right child or no child
        if (node->left == nullptr) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        }
        // Case 2: Node with only left child
        else if (node->right == nullptr) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }
        // Case 3: Node with two children
        else {
            // Find inorder successor (smallest node in right subtree)
            BSTNode* successor = findMin(node->right);
            
            // Copy successor's data to current node
            node->data = successor->data;
            
            // Delete the inorder successor
            node->right = deleteHelper(node->right, successor->data.bookID);
        }
    }
    
    return node;
}

/**
 * Find minimum value node in a subtree
 * The minimum is always the leftmost node
 */
BSTNode* BookBST::findMin(BSTNode* node) {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

// ============================================================================
// INORDER TRAVERSAL
// Time Complexity: O(n)
// Returns books sorted by bookID (ascending order)
// ============================================================================

/**
 * Get all books in sorted order
 * Uses inorder traversal: left -> root -> right
 */
std::vector<Book> BookBST::inorderTraversal() {
    std::vector<Book> books;
    inorderHelper(root, books);
    return books;
}

/**
 * Recursive helper for inorder traversal
 * Visits nodes in order: left subtree -> current node -> right subtree
 * This produces sorted output for BST
 */
void BookBST::inorderHelper(BSTNode* node, std::vector<Book>& books) {
    if (node != nullptr) {
        inorderHelper(node->left, books);   // Visit left subtree
        books.push_back(node->data);        // Visit current node
        inorderHelper(node->right, books);  // Visit right subtree
    }
}

/**
 * Display all books in sorted order
 * Prints formatted table of all books
 */
void BookBST::displayAll() {
    if (isEmpty()) {
        std::cout << "No books in catalog." << std::endl;
        return;
    }
    
    std::vector<Book> books = inorderTraversal();
    std::cout << "\n========== BOOK CATALOG (Sorted by ID) ==========" << std::endl;
    for (const auto& book : books) {
        book.display();
    }
    std::cout << "Total books: " << books.size() << std::endl;
    std::cout << "=================================================" << std::endl;
}

// ============================================================================
// BOOK MANAGEMENT OPERATIONS
// ============================================================================

/**
 * Update book quantities
 * Validates:
 * - Book exists
 * - Quantities are non-negative
 * - Available count doesn't exceed total
 */
bool BookBST::updateQuantity(int bookID, int newTotal, int newAvailable) {
    Book* book = search(bookID);
    
    // Check if book exists
    if (book == nullptr) {
        std::cerr << "Error: Book with ID " << bookID 
                  << " not found!" << std::endl;
        return false;
    }
    
    // Validate quantities
    if (newTotal < 0 || newAvailable < 0) {
        std::cerr << "Error: Quantities cannot be negative!" << std::endl;
        return false;
    }
    
    if (newAvailable > newTotal) {
        std::cerr << "Error: Available count cannot exceed total quantity!" 
                  << std::endl;
        return false;
    }
    
    // Update quantities
    book->totalQuantity = newTotal;
    book->availableCount = newAvailable;
    return true;
}

/**
 * Borrow a book (decrease available count)
 * Used when student issues a book
 */
bool BookBST::borrowBook(int bookID) {
    Book* book = search(bookID);
    
    if (book == nullptr) {
        std::cerr << "Error: Book with ID " << bookID 
                  << " not found!" << std::endl;
        return false;
    }
    
    if (!book->borrowBook()) {
        std::cerr << "Error: Book ID " << bookID 
                  << " is not available for borrowing!" << std::endl;
        return false;
    }
    
    return true;
}

/**
 * Return a book (increase available count)
 * Used when student returns a book
 */
bool BookBST::returnBook(int bookID) {
    Book* book = search(bookID);
    
    if (book == nullptr) {
        std::cerr << "Error: Book with ID " << bookID 
                  << " not found!" << std::endl;
        return false;
    }
    
    if (!book->returnBook()) {
        std::cerr << "Error: Cannot return book. All copies already in library!" 
                  << std::endl;
        return false;
    }
    
    return true;
}

// ============================================================================
// ADDITIONAL SEARCH OPERATIONS (Bonus Features)
// ============================================================================

/**
 * Search by title (case-insensitive partial match)
 * Performs linear search through all books
 * Time Complexity: O(n)
 */
std::vector<Book> BookBST::searchByTitle(const std::string& title) {
    std::vector<Book> results;
    std::vector<Book> allBooks = inorderTraversal();
    
    // Convert search term to lowercase
    std::string lowerTitle = title;
    std::transform(lowerTitle.begin(), lowerTitle.end(), 
                   lowerTitle.begin(), ::tolower);
    
    // Search through all books
    for (const auto& book : allBooks) {
        std::string bookTitle = book.title;
        std::transform(bookTitle.begin(), bookTitle.end(), 
                       bookTitle.begin(), ::tolower);
        
        // Check if book title contains search term
        if (bookTitle.find(lowerTitle) != std::string::npos) {
            results.push_back(book);
        }
    }
    
    return results;
}

/**
 * Search by author (case-insensitive partial match)
 * Performs linear search through all books
 * Time Complexity: O(n)
 */
std::vector<Book> BookBST::searchByAuthor(const std::string& author) {
    std::vector<Book> results;
    std::vector<Book> allBooks = inorderTraversal();
    
    // Convert search term to lowercase
    std::string lowerAuthor = author;
    std::transform(lowerAuthor.begin(), lowerAuthor.end(), 
                   lowerAuthor.begin(), ::tolower);
    
    // Search through all books
    for (const auto& book : allBooks) {
        std::string bookAuthor = book.author;
        std::transform(bookAuthor.begin(), bookAuthor.end(), 
                       bookAuthor.begin(), ::tolower);
        
        // Check if author name contains search term
        if (bookAuthor.find(lowerAuthor) != std::string::npos) {
            results.push_back(book);
        }
    }
    
    return results;
}

// ============================================================================
// END OF FILE: BookBST.cpp
// ============================================================================