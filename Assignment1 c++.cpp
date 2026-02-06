LibraryManagement/
¦
+-- Book.h
+-- User.h
+-- Library.h
+-- main.cpp        // test cases
+-- README.md
#ifndef BOOK_H
#define BOOK_H

#include <string>
using namespace std;

class Book {
private:
    int id;
    string title;
    string author;
    bool isAvailable;

public:
    Book(int id, string title, string author)
        : id(id), title(title), author(author), isAvailable(true) {}

    int getId() const { return id; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    bool available() const { return isAvailable; }

    void borrowBook() { isAvailable = false; }
    void returnBook() { isAvailable = true; }
};

#endif
#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
using namespace std;

class User {
private:
    int userId;
    string name;
    vector<int> borrowedBooks;

public:
    User(int id, string name) : userId(id), name(name) {}

    int getUserId() const { return userId; }
    string getName() const { return name; }

    void borrowBook(int bookId) {
        borrowedBooks.push_back(bookId);
    }

    void returnBook(int bookId) {
        for (auto it = borrowedBooks.begin(); it != borrowedBooks.end(); it++) {
            if (*it == bookId) {
                borrowedBooks.erase(it);
                break;
            }
        }
    }

    vector<int> getBorrowedBooks() const {
        return borrowedBooks;
    }
};

#endif
#ifndef LIBRARY_H
#define LIBRARY_H

#include <vector>
#include <iostream>
#include "Book.h"
#include "User.h"
using namespace std;

class Library {
private:
    vector<Book> books;
    vector<User> users;

public:
    void addBook(const Book& book) {
        books.push_back(book);
    }

    void addUser(const User& user) {
        users.push_back(user);
    }

    Book* findBook(int bookId) {
        for (auto& book : books) {
            if (book.getId() == bookId)
                return &book;
        }
        return nullptr;
    }

    User* findUser(int userId) {
        for (auto& user : users) {
            if (user.getUserId() == userId)
                return &user;
        }
        return nullptr;
    }

    bool borrowBook(int userId, int bookId) {
        Book* book = findBook(bookId);
        User* user = findUser(userId);

        if (book && user && book->available()) {
            book->borrowBook();
            user->borrowBook(bookId);
            return true;
        }
        return false;
    }

    bool returnBook(int userId, int bookId) {
        Book* book = findBook(bookId);
        User* user = findUser(userId);

        if (book && user) {
            book->returnBook();
            user->returnBook(bookId);
            return true;
        }
        return false;
    }

    void searchByTitle(const string& title) {
        for (const auto& book : books) {
            if (book.getTitle() == title) {
                cout << "Found: " << book.getTitle()
                     << " by " << book.getAuthor() << endl;
            }
        }
    }
};

#endif
#include <iostream>
#include "Library.h"
using namespace std;

int main() {
    Library library;

    // Add books
    library.addBook(Book(1, "C++ Programming", "Bjarne Stroustrup"));
    library.addBook(Book(2, "Clean Code", "Robert C. Martin"));

    // Add users
    library.addUser(User(101, "Alice"));
    library.addUser(User(102, "Bob"));

    // Test borrowing
    cout << "Borrowing book 1 by user 101: ";
    cout << (library.borrowBook(101, 1) ? "Success" : "Failed") << endl;

    // Negative test: borrow same book again
    cout << "Borrowing book 1 again by user 102: ";
    cout << (library.borrowBook(102, 1) ? "Success" : "Failed") << endl;

    // Return book
    cout << "Returning book 1 by user 101: ";
    cout << (library.returnBook(101, 1) ? "Success" : "Failed") << endl;

    // Search test
    cout << "\nSearching for 'Clean Code':" << endl;
    library.searchByTitle("Clean Code");

    return 0;
}
# Online Library Management System (C++)

## Features
- Add and manage books
- User registration
- Borrow and return books
- Search books by title
- Includes positive and negative test cases

## How to Run
```bash
g++ main.cpp -o library
./library
