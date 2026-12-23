#include "database.h"
#include <sqlite3.h>

//need to add due books and file separately
//member id and data id
//Database functions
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

    sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);

    cout << "Database connected successfully" << endl;
    return true;
}

void Database::disconnect(){
    if(db != nullptr){
        sqlite3_close(db);
        db = nullptr;
        cout << "Database disconnected successfully" << endl;
    }
}

bool Database::innitializeTables(){
    if(db==nullptr){
        cerr <<"Database is disconnected, failed to initialize" <<endl;
        return false;
    }

    const char* sql = R"(

    CREATE TABLE IF NOT EXISTS Books (
        id INTEGER PRIMARY KEY AUTOINCREMENT,

        title TEXT NOT NULL,
        author TEXT NOT NULL,
        category TEXT NOT NULL,
        semester TEXT NOT NULL,

        total INTEGER NOT NULL DEFAULT 0,
        borrowed INTEGER NOT NULL DEFAULT 0,
        available INTEGER NOT NULL DEFAULT 0,

        status TEXT NOT NULL DEFAULT 'available',

        CHECK (total >= 0),
        CHECK (borrowed >= 0),
        CHECK (available >= 0),

        CHECK (
            total = borrowed + available
        )
    );
    
    CREATE TABLE IF NOT EXISTS Members(
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        memId INTEGER NOT NULL UNIQUE,
        name TEXT NOT NULL,
        department TEXT NOT NULL,
        semester TEXT NOT NULL,
        borrowed INTEGER NOT NULL DEFAULT 0,
        due INTEGER NOT NULL DEFAULT 0,
        status TEXT NOT NULL DEFAULT 'new'
    );

    CREATE TABLE IF NOT EXISTS Loans (
    id INTEGER PRIMARY KEY AUTOINCREMENT,

    user_id INTEGER NOT NULL,
    book_id INTEGER NOT NULL,

    borrow_date TEXT NOT NULL,
    due_date TEXT NOT NULL,
    return_date TEXT,

    status TEXT NOT NULL DEFAULT 'borrowed'
        CHECK (status IN ('borrowed', 'returned')),

    FOREIGN KEY (user_id) REFERENCES Members(memId),
    FOREIGN KEY (book_id) REFERENCES Books(id)
);
)";

    char* errmsg= nullptr;

    int result = sqlite3_exec(db,sql,nullptr,nullptr,&errmsg);

    if(result != SQLITE_OK){
        cerr << "Book table creation failed: "
                  << errmsg << '\n';

        sqlite3_free(errmsg);

        return false;
    }

    cout << "Tables innitialized successfully" << endl;
    return true;
}

//CRUD Books
bool Database::addBook(const Book &book){
    lock_guard<mutex> lock(dbMutex);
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
//read
vector<Book> Database::getAllBooks() {
    lock_guard<mutex> lock(dbMutex);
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
    lock_guard<mutex> lock(dbMutex);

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
//Update Book
bool Database::updateBook(const Book& book){
    lock_guard<mutex> lock(dbMutex);

    if(db==nullptr){
        cerr <<"Database is not connected"<<endl;
        return false;
    }

    const char* sql =  R"(
        UPDATE Books
        SET title = ?,
            author = ?,
            category = ?,
            semester = ?,
            total = ?,
            available = ? - borrowed,
            status = CASE
                WHEN ?5 > borrowed THEN 'available'
                ELSE 'unavailable'
            END
        WHERE id = ?;
    )";

    sqlite3_stmt* stmt = nullptr;
    int result = sqlite3_prepare_v2(db,sql,-1,&stmt,nullptr);

    if (result != SQLITE_OK) {
        std::cerr << "Query preparation failed: "
                  << sqlite3_errmsg(db) << '\n';
        return false;
    }

    sqlite3_bind_text(stmt, 1, book.title.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, book.author.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, book.category.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, book.semester.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 5, book.total);
    sqlite3_bind_int(stmt, 6, book.total);
    sqlite3_bind_int(stmt, 7, book.id);

    result = sqlite3_step(stmt);

    bool updated = result == SQLITE_DONE && sqlite3_changes(db) > 0; // important to check if the change actually happened or not

    sqlite3_finalize(stmt);

    if (!updated) {
        cerr << "Book update failed or book not found!\n";
        return false;
    }

    cout << "Book updated successfully!\n";
    return true;


}

bool Database::deleteBook(int id) {
    lock_guard<mutex> lock(dbMutex);

    if (db == nullptr) {
        std::cerr << "Database is not connected!\n";
        return false;
    }

    const char* sql = "DELETE FROM Books WHERE id = ?;";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    if (result != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        return false;
    }

    sqlite3_bind_int(stmt, 1, id);

    result = sqlite3_step(stmt);

    bool deleted = result == SQLITE_DONE && sqlite3_changes(db) > 0;

    sqlite3_finalize(stmt);

    if (!deleted) {
        std::cerr << "Book deletion failed or book not found!\n";
        return false;
    }

    std::cout << "Book deleted successfully!\n";
    return true;
}
//defination for members

bool Database::addMember(Member& mem){
    lock_guard<mutex> lock(dbMutex);

    if(db==nullptr){
        cerr <<"Database is not connected" << endl;
        return false;
    }

    const char* sql = R"(
    INSERT INTO Members(
    memId,
    name,
    department,
    semester,
    borrowed,
    due,
    status
    )
    VALUES(?,?,?,?,0,0,?);
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr );

    if(result!=SQLITE_OK){
        cerr << "Preparation failed: "<< sqlite3_errmsg(db);
        return false;
    }

    sqlite3_bind_int(stmt,1,mem.id);
    sqlite3_bind_text(stmt,2,mem.name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt,3,mem.dept.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt,4,mem.sem.c_str(), -1, SQLITE_TRANSIENT);
    mem.status = "new";
    sqlite3_bind_text(stmt,5,mem.status.c_str(), -1, SQLITE_TRANSIENT);

    result = sqlite3_step(stmt);

    if(result!= SQLITE_DONE){
        if ((result & 0xFF) == SQLITE_CONSTRAINT) {
            cerr << "Member ID card number " << mem.id
                 << " already exists" << endl;
        } else {
            cerr << "Member insertion failed: "
                 << sqlite3_errmsg(db) << endl;
        }
        sqlite3_finalize(stmt);
        return false;
    }

    sqlite3_finalize(stmt);
    cout << "Member added successfully"<<endl;
    return true;
}

vector<Member> Database::getAllMembers(){
    lock_guard<mutex> lock(dbMutex);

    vector<Member> members;
    if(db==nullptr){
        cerr <<"Database is not connected"<< endl;
        return members;
    }

    const char* sql = "SELECT * FROM Members;";
    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if(result != SQLITE_OK){
        cerr << "Query preparion failed" <<
        sqlite3_errmsg(db) << endl;
        return members;
    }

    while((result = sqlite3_step(stmt)) == SQLITE_ROW){
        Member member;
        member.id = sqlite3_column_int(stmt, 1);
        member.name =  reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 2)
        );
        member.dept =  reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 3)
        );
        member.sem =  reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 4)
        );
        member.booksKept = sqlite3_column_int(stmt, 5);
        member.due = sqlite3_column_int(stmt, 6);
        member.status =  reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 7)
        );
        
        members.push_back(member);
    }

    if(result != SQLITE_DONE){
        cerr << "Quary failed" << sqlite3_errmsg(db) <<endl;
    }

    sqlite3_finalize(stmt);
    return members;
}


bool Database::getMemberById(int id, Member& mem){
    lock_guard<mutex> lock(dbMutex);

    if(db==nullptr){
        cerr <<"Database is not connected"<< endl;
        return false;
    }

    const char* sql = "SELECT * FROM Members WHERE memId = ?;";
    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if(result != SQLITE_OK){
        cerr << "Query preparion failed" << sqlite3_errmsg(db) <<endl;
        return false;
    }
    
    sqlite3_bind_int(stmt, 1, id);

    result = sqlite3_step(stmt);
    if(result == SQLITE_ROW){
    mem.id = sqlite3_column_int(stmt, 1);
    mem.name =  reinterpret_cast<const char*>(
        sqlite3_column_text(stmt, 2)
        );
    mem.dept =  reinterpret_cast<const char*>(
        sqlite3_column_text(stmt, 3)
        );
    mem.sem =  reinterpret_cast<const char*>(
        sqlite3_column_text(stmt, 4)
        );
    mem.booksKept = sqlite3_column_int(stmt, 5);
    mem.due = sqlite3_column_int(stmt, 6);
    mem.status =  reinterpret_cast<const char*>(
       sqlite3_column_text(stmt, 7)
        );

        sqlite3_finalize(stmt);
        return true;
    }

    if(result != SQLITE_DONE){
        cerr << "Quary failed" << sqlite3_errmsg(db) <<endl;
    }

    sqlite3_finalize(stmt);
        return false;

}

bool Database::updateMember(int id, const Member& member){
    lock_guard<mutex> lock(dbMutex);

    if(db==nullptr){
        cerr <<"Database is not connected"<<endl;
        return false;
    }

    const char* sql =  R"(
        UPDATE Members
        SET memId = ?,
            name = ?,
            department = ?,
            semester = ?,
            due = ?,
            status = CASE
                WHEN ?5 > 0 THEN 'due pending'
                WHEN borrowed > 0 THEN 'Borrowing'
                ELSE 'Clear'
            END
        WHERE memId = ?;
    )";

    sqlite3_stmt* stmt = nullptr;
    int result = sqlite3_prepare_v2(db,sql,-1,&stmt,nullptr);

    if (result != SQLITE_OK) {
        std::cerr << "Query preparation failed: "
                  << sqlite3_errmsg(db) << '\n';
        return false;
    }
    sqlite3_bind_int(stmt, 1, member.id);
    sqlite3_bind_text(stmt, 2, member.name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, member.dept.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, member.sem.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 5, member.due);
    sqlite3_bind_int(stmt, 6, id);

    result = sqlite3_step(stmt);

    bool updated = result == SQLITE_DONE && sqlite3_changes(db) > 0; // important to check if the change actually happened or not

    sqlite3_finalize(stmt);

    if (!updated) {
        cerr << "Member update failed or Members not found!\n";
        return false;
    }

    cout << "Member updated successfully!\n";
    return true;


}

bool Database::deleteMember(int id) {
    lock_guard<mutex> lock(dbMutex);

    if (db == nullptr) {
        std::cerr << "Database is not connected!\n";
        return false;
    }

    const char* sql = "DELETE FROM Members WHERE memId = ?;";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    if (result != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        return false;
    }

    sqlite3_bind_int(stmt, 1, id);

    result = sqlite3_step(stmt);

    bool deleted = result == SQLITE_DONE && sqlite3_changes(db) > 0;

    sqlite3_finalize(stmt);

    if (!deleted) {
        std::cerr << "Member deletion failed or Member not found!\n";
        return false;
    }

    std::cout << "Member deleted successfully!\n";
    return true;
}



bool Database::borrowBook(

    int userId,
    int bookId
) {
    lock_guard<mutex> lock(dbMutex);
    if (db == nullptr) return false;

    if (sqlite3_exec(db, "BEGIN IMMEDIATE;", nullptr, nullptr, nullptr)
        != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        return false;
    }

    const char* updateBookSQL = R"(
        UPDATE Books
        SET borrowed = borrowed + 1,
            available = available - 1,
            status = CASE
                WHEN available - 1 > 0 THEN 'available'
                ELSE 'unavailable'
            END
        WHERE id = ? AND available > 0;
    )";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, updateBookSQL, -1, &stmt, nullptr)
        != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    sqlite3_bind_int(stmt, 1, bookId);

    int result = sqlite3_step(stmt);
    bool bookUpdated =
        result == SQLITE_DONE && sqlite3_changes(db) > 0;

    sqlite3_finalize(stmt);

    if (!bookUpdated) {
        std::cerr << "Book not found or no available copies!\n";
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }


    const char* updateMemSQL = R"(
        UPDATE Members
        SET borrowed = borrowed + 1,
            status = CASE
                WHEN due = 0 THEN 'Borrowing'
                ELSE status
            END
        WHERE memId = ?;
    )";

     stmt = nullptr;

    if (sqlite3_prepare_v2(db, updateMemSQL, -1, &stmt, nullptr)
        != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    sqlite3_bind_int(stmt, 1, userId);

    result = sqlite3_step(stmt);
    bool memUpdated =
        result == SQLITE_DONE && sqlite3_changes(db) > 0;

    sqlite3_finalize(stmt);

    if (!memUpdated) {
        std::cerr << "Member not found\n";
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    const char* insertLoanSQL = R"(
        INSERT INTO Loans (
            user_id, book_id, borrow_date, due_date
        )
        VALUES (?, ?, date('now'), date('now', '+15 days'));
    )";

    if (sqlite3_prepare_v2(db, insertLoanSQL, -1, &stmt, nullptr)
        != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    sqlite3_bind_int(stmt, 1, userId);
    sqlite3_bind_int(stmt, 2, bookId);

    result = sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE) {
        std::cerr << "Loan creation failed: "
                  << sqlite3_errmsg(db) << '\n';
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    if (sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr)
        != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    std::cout << "Book borrowed successfully!\n";
    return true;
}


bool Database::returnBook(int loanId){
    lock_guard<std::mutex> lock(dbMutex);

     if (db == nullptr) {
        std::cerr << "Database is not connected!\n";
        return false;
    }
    char* errorMessage = nullptr;

    int result = sqlite3_exec(
        db,
        "BEGIN TRANSACTION;",
        nullptr,
        nullptr,
        &errorMessage
    );

     if (result != SQLITE_OK) {
        std::cerr << "Transaction failed: "
                  << errorMessage << '\n';
        sqlite3_free(errorMessage);
        return false;
    }

    // 2. Find the book associated with this loan
    const char* selectSQL =
        "SELECT book_id, user_id FROM Loans "
        "WHERE id = ? AND status = 'borrowed';";

    sqlite3_stmt* stmt = nullptr;

    result = sqlite3_prepare_v2(
        db, selectSQL, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    sqlite3_bind_int(stmt, 1, loanId);

    result = sqlite3_step(stmt);

    if (result != SQLITE_ROW) {
        std::cerr << "Loan not found or already returned!\n";

        sqlite3_finalize(stmt);
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    int bookId = sqlite3_column_int(stmt, 0);
    int userId = sqlite3_column_int(stmt, 1);
    sqlite3_finalize(stmt);

    // 3. Update loan record
    const char* updateLoanSQL = R"(
        UPDATE Loans
        SET return_date = date('now'),
            status = 'returned'
        WHERE id = ? AND status = 'borrowed';
    )";

    result = sqlite3_prepare_v2(
        db, updateLoanSQL, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    
    sqlite3_bind_int(stmt, 1, loanId);

    result = sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE || sqlite3_changes(db) != 1) {
        std::cerr << "Loan update failed!\n";
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    // 4. Update book availability
    const char* updateBookSQL = R"(
        UPDATE Books
        SET borrowed = borrowed - 1,
            available = available + 1,
            status = CASE
                WHEN available + 1 > 0 THEN 'available'
                ELSE 'unavailable'
            END
        WHERE id = ? AND borrowed > 0;
    )";

    result = sqlite3_prepare_v2(
        db, updateBookSQL, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    sqlite3_bind_int(stmt, 1, bookId);

    result = sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE || sqlite3_changes(db) != 1) {
        std::cerr << "Book availability update failed!\n";
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }


    const char* updateUserSQL = R"(
        UPDATE Members
        SET borrowed = borrowed - 1,
            status = CASE
                WHEN  due > 0 THEN 'due pending'
                WHEN borrowed > 1 THEN 'borrowing'
                ELSE 'clear'
            END
        WHERE memId = ? AND borrowed > 0;
    )";

    result = sqlite3_prepare_v2(
        db, updateUserSQL, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    sqlite3_bind_int(stmt, 1, userId);

    result = sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE || sqlite3_changes(db) != 1) {
        std::cerr << "Member availability update failed!\n";
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    // 5. Commit transaction
    result = sqlite3_exec(
        db,
        "COMMIT;",
        nullptr,
        nullptr,
        &errorMessage
    );

    if (result != SQLITE_OK) {
        std::cerr << "Commit failed: "
                  << errorMessage << '\n';

        sqlite3_free(errorMessage);
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    std::cout << "Book returned successfully!\n";
    return true;
}

vector<Loan> Database::getAllLoans() {
    lock_guard<mutex> lock(dbMutex);

    vector<Loan> loans;

    if (db == nullptr) return loans;

    const char*  sql = "SELECT * FROM Loans ORDER BY id DESC;";

    sqlite3_stmt* stmt = nullptr;

    if(sqlite3_prepare_v2(db,sql,-1, &stmt, nullptr) != SQLITE_OK) {
        cerr << sqlite3_errmsg(db) << '\n';
        return loans;
    }

    int result;

    while((result = sqlite3_step(stmt)) == SQLITE_ROW){
        Loan loan;

        loan.id = sqlite3_column_int(stmt,0);
        loan.userId = sqlite3_column_int(stmt,1);
        loan.bookId = sqlite3_column_int(stmt,2);
        loan.borrowDate = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 3));

        loan.dueDate = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 4));

        const unsigned char* returnText = sqlite3_column_text(stmt, 5);

        loan.returnDate = returnText
            ? reinterpret_cast<const char*>(returnText)
            : "";

        loan.status = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 6));

        loans.push_back(loan);
    }

    if (result != SQLITE_DONE) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        
    }
    sqlite3_finalize(stmt);

    return loans;
}

std::vector<Loan> Database::getLoansByUserId(int userId) {
    lock_guard<mutex> lock(dbMutex);

    std::vector<Loan> loans;

    if (db == nullptr) return loans;

    const char* sql = R"(
        SELECT * FROM Loans
        WHERE user_id = ?
        ORDER BY id DESC;
    )";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return loans;
    }

    sqlite3_bind_int(stmt, 1, userId);

    int result;

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW) {
        Loan loan;

        loan.id = sqlite3_column_int(stmt, 0);
        loan.userId = sqlite3_column_int(stmt, 1);
        loan.bookId = sqlite3_column_int(stmt, 2);

        loan.borrowDate = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 3));

        loan.dueDate = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 4));

        const unsigned char* returnText = sqlite3_column_text(stmt, 5);

        loan.returnDate = returnText
            ? reinterpret_cast<const char*>(returnText)
            : "";

        loan.status = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 6));

        loans.push_back(loan);
    }

    sqlite3_finalize(stmt);

    return loans;
}

bool Database::getLoanById(int id, Loan &loan){

    lock_guard<mutex> lock(dbMutex);

    if(db==nullptr){
        cerr <<"Database is not connected"<< endl;
        return false;
    }

    const char* sql = "SELECT * FROM Loans WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if(result != SQLITE_OK){
        cerr << "Query preparion failed" << sqlite3_errmsg(db) <<endl;
        return false;
    }
    
    sqlite3_bind_int(stmt, 1, id);

    result = sqlite3_step(stmt);
    if(result == SQLITE_ROW){
    loan.userId = sqlite3_column_int(stmt, 1);
    loan.bookId = sqlite3_column_int(stmt, 2);
    loan.borrowDate =  reinterpret_cast<const char*>(
        sqlite3_column_text(stmt, 3)
        );
    loan.dueDate=  reinterpret_cast<const char*>(
        sqlite3_column_text(stmt, 4)
        );
    const unsigned char* returnText = sqlite3_column_text(stmt, 5);

        loan.returnDate = returnText
            ? reinterpret_cast<const char*>(returnText)
            : "";



    loan.status =  reinterpret_cast<const char*>(
       sqlite3_column_text(stmt, 6)
        );

        sqlite3_finalize(stmt);
        return true;
    }

    if(result != SQLITE_DONE){
        cerr << "Quary failed" << sqlite3_errmsg(db) <<endl;
    }

    sqlite3_finalize(stmt);
        return false;

}
