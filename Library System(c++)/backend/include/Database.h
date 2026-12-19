//general functions and declarations
#ifndef DATABASE_h
#define DATABASE_h
#include<string>
#include<bits/stdc++.h>
#include "book.h"
#include "user.h"
using namespace std;

#include "database.h"
#include <sqlite3.h>


class Database {
    sqlite3* db;

    public:
    Database();
    ~Database();

    bool connect(const string& dbnmae);
    void disconnect();
    bool innitializeTables();
    bool addBook(Book& book);

    vector<Book> getAllBooks();
    bool getBookById(int id, Book& book);

};
#endif