// ============================================================================
// FILE: src/book_management/Book.h
// DEVELOPER: Talha Khan
// MODULE: Book Management (BST Core)
// DESCRIPTION: Book structure definition for Library Management System
// ============================================================================

#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>

/**
 * Book Structure
 * 
 * This is the core data structure that represents a book in the library.
 * It contains all necessary information as per project requirements.
 * 
 * Fields:
 * - bookID: Unique identifier (used as BST key)
 * - title: Book title
 * - author: Author name
 * - isbn: ISBN number
 * - totalQuantity: Total copies owned by library
 * - availableCount: Copies currently available for borrowing
 * 
 * This structure will be used by:
 * - Javeria Afridi (file handling - CSV format)
 * - Zalan Khan (GUI integration - display in tables)
 * - Farwa Eman (student system - borrowing records)
 */
struct Book {
    // Core book information
    int bookID;              // Primary key for BST ordering
    std::string title;       // Book title
    std::string author;      // Author name
    std::string isbn;        // ISBN number (format: 978-XXXXXXXXXX)
    int totalQuantity;       // Total copies owned by library
    int availableCount;      // Copies currently available for borrowing
    
    // ========================================================================
    // CONSTRUCTORS
    // ========================================================================
    
    /**
     * Default Constructor
     * Initializes all fields to default values
     */
    Book() 
        : bookID(0), 
          title(""), 
          author(""), 
          isbn(""), 
          totalQuantity(0), 
          availableCount(0) 
    {}
    
    /**
     * Parameterized Constructor
     * Creates a book with specified values
     * 
     * @param id Book ID (unique identifier)
     * @param t Book title
     * @param a Author name
     * @param i ISBN number
     * @param total Total quantity of books
     * @param available Available count (must be <= total)
     */
    Book(int id, 
         const std::string& t, 
         const std::string& a, 
         const std::string& i, 
         int total, 
         int available)
        : bookID(id), 
          title(t), 
          author(a), 
          isbn(i), 
          totalQuantity(total), 
          availableCount(available) 
    {}
    
    // ========================================================================
    // DISPLAY METHODS
    // ========================================================================
    
    /**
     * Display book information
     * Prints all book details in a formatted manner
     * Useful for testing and debugging
     */
    void display() const {
        std::cout << "ID: " << bookID 
                  << " | Title: " << title 
                  << " | Author: " << author 
                  << " | ISBN: " << isbn
                  << " | Total: " << totalQuantity 
                  << " | Available: " << availableCount 
                  << std::endl;
    }
    
    // ========================================================================
    // UTILITY METHODS
    // ========================================================================
    
    /**
     * Check if book is available for borrowing
     * 
     * @return true if at least one copy is available, false otherwise
     */
    bool isAvailable() const {
        return availableCount > 0;
    }
    
    /**
     * Borrow a book (decrease available count)
     * Used by borrowing system when a student issues a book
     * 
     * @return true if successfully borrowed, false if no copies available
     */
    bool borrowBook() {
        if (availableCount > 0) {
            availableCount--;
            return true;
        }
        return false;  // No copies available
    }
    
    /**
     * Return a book (increase available count)
     * Used by borrowing system when a student returns a book
     * 
     * @return true if successfully returned, false if all copies already returned
     */
    bool returnBook() {
        if (availableCount < totalQuantity) {
            availableCount++;
            return true;
        }
        return false;  // Cannot return more than total quantity
    }
};

#endif // BOOK_H

// ============================================================================
// END OF FILE: Book.h
// ============================================================================