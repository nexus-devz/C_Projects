//general functions and declarations
#ifndef DATABASE_h
#define DATABASE_h
#include <string>
#include <vector>
#include <iostream>
#include <sqlite3.h>
#include <mutex>

#include "book.h"
#include "member.h"
#include "loan.h"
using namespace std;


class Database {
    sqlite3* db;
    mutex dbMutex; // object will be shared by API handlers. Drogon can process multiple requests concurrently, so we need to protect access to the shared SQLite connection.

    public:
    Database();
    ~Database();

    bool connect(const string& dbnmae);
    void disconnect();
    bool innitializeTables();
    
    bool addBook(const Book& book);
    vector<Book> getAllBooks();
    bool getBookById(int id, Book& book);
    bool updateBook(const Book& book);
    bool deleteBook(int id);

    bool addMember(Member& mem);
    vector<Member> getAllMembers();
    bool getMemberById(int id, Member& mem);
    bool updateMember(const Member& member);
    bool deleteMember(int id);

    // Loan operations
    bool borrowBook(int userId, int bookId,
                    const std::string& borrowDate,
                    const std::string& dueDate);

    bool returnBook(int loanId, const std::string& returnDate);

    std::vector<Loan> getAllLoans();
    bool getLoanById(int id, Loan& loan);
    std::vector<Loan> getLoansByUserId(int userId);


};
#endif