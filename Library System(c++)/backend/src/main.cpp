#include"database.h"
#include<iostream>

void displayBook(const Book& book) {

    std::cout << "\nID: " << book.id;
    std::cout << "\nTitle: " << book.title;
    std::cout << "\nAuthor: " << book.author;
    std::cout << "\nCategory: " << book.category;
    std::cout << "\nSemester: " << book.semester;

    std::cout << "\nTotal copies: " << book.total;
    std::cout << "\nBorrowed copies: " << book.borrowed;
    std::cout << "\nAvailable copies: " << book.available;

    std::cout << "\nStatus: " << book.status << "\n";
}

int main(){
    Database Db;

    if(!Db.connect("database/Library.db")){
        return 1;
    }

    if(!Db.innitializeTables()){
        return 1;
    }

    Book book;
    
    book.title = "ds";
    book.author = "rosen";
    book.category ="cse";
    book.semester = "2nd";
    book.total = 100;

    if(!Db.addBook(book)){
        cout << "Book is not added"<<endl;
    }

    cout << "\n===== ALL BOOKS =====\n";

    vector<Book> books = Db.getAllBooks();

    for (const Book& book : books) {
        displayBook(book);
    }

    // Test 2: Retrieve a particular book

    std::cout << "\n===== SEARCH BY ID =====\n";

    int id;

    cout << "Enter book ID: ";
    cin >> id;

    if (Db.getBookById(id, book)) {
        displayBook(book);
    }
    else {
        std::cout << "Book not found!\n";
    }

    return 0;

}