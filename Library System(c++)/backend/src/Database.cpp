#include "database.h"
#include <sqlite3.h>


Database::Database(){
    db = nullptr;
}

Database::~Database(){
    disconnect();
}

bool Database::connect(const string& dbname){
    int result = sqlite3_open(dbname.c_str(), &db);

    if(result != SQLITE_OK){
        std::cerr << "Database connection failed: "
                  << sqlite3_errmsg(db) << '\n';

        disconnect();
        return false;
    }

    cout << "Database connected successfully" << endl;
    return true;
}

void Database::disconnect(){
    if(db!=nullptr){
        sqlite3_close(db);

        cout << "Databse disconnected successfully" << endl;
    }
}

bool Database::innitializeTables(){
    if(db==nullptr){
        cerr <<"Database is disconnected, failed to initialize" <<endl;
        return false;
    }

    const char* sql = R"(
    CREATE TABLE IF NOT EXISTS Books(
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    title TEXT NOT NULL,
    author TEXT NOT NULL,
    category TEXT NOT NULL,
    semester TEXT NOT NULL,
    
    total INTERGER NOT NULL DEFAULT 0,
    borrowed INTERGER NOT NULL DEFAULT 0,
    available INTEGER NOT NULL DEFAULT 0,
    status TEXT NOT NULL DEFAULT 'available'
    
    CHECK(total >= 0),
    CHECK(total = available + borrowed)
        );
    )";

    char* errmsg= nullptr;

    int result = sqlite3_exec(db,sql,nullptr,nullptr,&errmsg);

    if(result != SQLITE_OK){
        cerr << "Table creation failed: "
                  << errmsg << '\n';

        sqlite3_free(errmsg);

        return false;
    }

    cout << "Books table innitialized successfully"<<endl;
    return true;
}

bool Database::addBook(Book &book){
    if(db==nullptr){
        cerr <<"Database is not connected"<<endl;
        return false;
    }

    const char* sql = R"(INSERT INTO Books (title,
    author,
    category,
    semester,
    total,
    borrowed,
    available,
    status
    )
    VALUES (?,?,?,?,?,0,?,?);
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    if(result!=SQLITE_OK){
        cerr << "SQL preparation failed: "
                  << sqlite3_errmsg(db) << '\n';

        return false;
    }

    sqlite3_bind_text(stmt, 1, book.title.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, book.author.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, book.category.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, book.semester.c_str(), -1, SQLITE_TRANSIENT);

    sqlite3_bind_int(stmt, 5, book.total);
    sqlite3_bind_int(stmt, 6, book.total);
    const char* status= book.total > 0 ? "available" : "unavailable";
    sqlite3_bind_text(stmt, 7, status, -1, SQLITE_TRANSIENT);

    result = sqlite3_step(stmt);

    if (result != SQLITE_DONE) {

        cerr << "Book insertion failed: "
            << sqlite3_errmsg(db) << '\n';

        sqlite3_finalize(stmt);

        return false;
    }

    sqlite3_finalize(stmt);

    cout << "Book added successfully"<<endl;
    return true;
}

vector<Book> Database::getAllBooks() {

    vector<Book> books;

    if (db == nullptr) {
        std::cerr << "Database is not connected!\n";
        return books;
    }

    const char* sql = "SELECT * FROM Books;";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &stmt,
        nullptr
    );

    if (result != SQLITE_OK) {
        std::cerr << "Query preparation failed: "
                  << sqlite3_errmsg(db) << '\n';
        return books;
    }

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW) {

        Book book;

        book.id = sqlite3_column_int(stmt, 0);

        book.title = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 1)
        );

        book.author = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 2)
        );

        book.category = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 3)
        );

        book.semester = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 4)
        );

        book.total = sqlite3_column_int(stmt, 5);
        book.borrowed = sqlite3_column_int(stmt, 6);
        book.available = sqlite3_column_int(stmt, 7);

        book.status = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 8)
        );

        books.push_back(book);
    }

    if (result != SQLITE_DONE) {
        std::cerr << "Error retrieving books: "
                  << sqlite3_errmsg(db) << '\n';
    }

    sqlite3_finalize(stmt);

    return books;
}

bool Database::getBookById(int id, Book& book) {

    if (db == nullptr) {
        std::cerr << "Database is not connected!\n";
        return false;
    }

    const char* sql = "SELECT * FROM Books WHERE id = ?;";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        std::cerr << "Query preparation failed: "
                  << sqlite3_errmsg(db) << '\n';
        return false;
    }

    sqlite3_bind_int(stmt, 1, id);

    result = sqlite3_step(stmt);

    if (result == SQLITE_ROW) {

        book.id = sqlite3_column_int(stmt, 0);

        book.title = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 1)
        );

        book.author = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 2)
        );

        book.category = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 3)
        );

        book.semester = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 4)
        );

        book.total = sqlite3_column_int(stmt, 5);
        book.borrowed = sqlite3_column_int(stmt, 6);
        book.available = sqlite3_column_int(stmt, 7);

        book.status = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 8)
        );

        sqlite3_finalize(stmt);
        return true;
    }

    if (result != SQLITE_DONE) {
        std::cerr << "Query failed: "
                  << sqlite3_errmsg(db) << '\n';
    }

    sqlite3_finalize(stmt);
    return false;
}