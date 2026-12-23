
#include <drogon/drogon.h>
#include "Database.h"

int main()
{
    Database db;
    if (!db.connect("database/Library.db"))
    {
        std::cerr << "Database connection failed. Server not started.\n";
        return 1;
    }
    if (!db.innitializeTables())
    {
        std::cerr << "Database innitialization failed. Server not started.\n";
        return 1;
    }


    // Register our first API endpoint
    drogon::app().registerHandler(
        "/api/health",

        [](const drogon::HttpRequestPtr &req,
           std::function<void(const drogon::HttpResponsePtr &)> &&callback)
        {
            Json::Value response;
            response["status"] = "ok";
            response["message"] = "Library API is running";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);

            resp->addHeader(
                "Access-Control-Allow-Origin",
                "http://localhost:5500");

            callback(resp);
        },

        {drogon::Get});

    // Get all books
    drogon::app().registerHandler(
        "/api/books",

        [&db](const drogon::HttpRequestPtr &req,
              std::function<void(const drogon::HttpResponsePtr &)> &&callback)
        {
            // Get books from SQLite
            vector<Book> books = db.getAllBooks();

            // Convert books into JSON array
            Json::Value booksJson(Json::arrayValue);

            for (const Book &book : books)
            {
                Json::Value item;

                item["id"] = book.id;
                item["title"] = book.title;
                item["author"] = book.author;
                item["category"] = book.category;
                item["semester"] = book.semester;
                item["total"] = book.total;
                item["borrowed"] = book.borrowed;
                item["available"] = book.available;
                item["status"] = book.status;

                booksJson.append(item);
            }

            // Create final response
            Json::Value response;
            response["books"] = booksJson;

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);

            resp->addHeader(
                "Access-Control-Allow-Origin",
                "http://localhost:5500");

            callback(resp);
        },

        {drogon::Get});

    // get book by id
    drogon::app().registerHandler(
        "/api/books/{1}",

        [&db](const drogon::HttpRequestPtr &req,
              std::function<void(const drogon::HttpResponsePtr &)> &&callback,
              const std::string &idStr)
        {
            // Convert string to integer
            int id;

            try
            {
                id = std::stoi(idStr);
            }
            catch (...)
            {
                Json::Value error;
                error["error"] = "Invalid book ID";

                auto resp = drogon::HttpResponse::newHttpJsonResponse(error);
                resp->setStatusCode(drogon::k400BadRequest);
                resp->addHeader("Access-Control-Allow-Origin",
                                "http://127.0.0.1:5500");

                callback(resp);
                return;
            }

            // Retrieve book from database
            Book book;

            if (!db.getBookById(id, book))
            {
                Json::Value error;
                error["error"] = "Book not found";

                auto resp = drogon::HttpResponse::newHttpJsonResponse(error);
                resp->setStatusCode(drogon::k404NotFound);
                resp->addHeader("Access-Control-Allow-Origin",
                                "http://127.0.0.1:5500");

                callback(resp);
                return;
            }

            // Convert Book object to JSON
            Json::Value response;

            response["id"] = book.id;
            response["title"] = book.title;
            response["author"] = book.author;
            response["category"] = book.category;
            response["semester"] = book.semester;
            response["total"] = book.total;
            response["borrowed"] = book.borrowed;
            response["available"] = book.available;
            response["status"] = book.status;

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);

            

            callback(resp);
        },

        {drogon::Get});

    // get all members
    drogon::app().registerHandler(
        "/api/members",

        [&db](const drogon::HttpRequestPtr &req,
              std::function<void(const drogon::HttpResponsePtr &)> &&callback)
        {
            // Get books from SQLite
            vector<Member> members = db.getAllMembers();

            // Convert books into JSON array
            Json::Value membersJson(Json::arrayValue);

            for (const Member &member : members)
            {
                Json::Value item;

                item["id"] = member.id;
                item["name"] = member.name;
                item["department"] = member.dept;
                item["semester"] = member.sem;
                item["borrowed"] = member.booksKept;
                item["due"] = member.due;
                item["status"] = member.status;

                membersJson.append(item);
            }

            // Create final response
            Json::Value response;
            response["members"] = membersJson;

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);

            resp->addHeader(
                "Access-Control-Allow-Origin",
                "http://localhost:5500");

            callback(resp);
        },

        {drogon::Get});

    // get member by id
    drogon::app().registerHandler(
        "/api/members/{1}",
        [&db](const drogon::HttpRequestPtr &req,
              function<void(const drogon::HttpResponsePtr &)> &&callback, const string &idStr)
        {
            int id;

            try
            {
                id = stoi(idStr);
            }
            catch (...)
            {
                Json::Value error;
                error["error"] = "Invalid member ID";

                auto resp = drogon::HttpResponse::newHttpJsonResponse(error);
                resp->setStatusCode(drogon::k400BadRequest);
                resp->addHeader("Access-Control-Allow-Origin",
                                "http://127.0.0.1:5500");

                callback(resp);
                return;
            }

            Member member;

            if (!db.getMemberById(id, member))
            {
                Json::Value error;
                error["error"] = "Member not found";

                auto resp = drogon::HttpResponse::newHttpJsonResponse(error);
                resp->setStatusCode(drogon::k404NotFound);
                resp->addHeader("Access-Control-Allow-Origin",
                                "http://127.0.0.1:5500");

                callback(resp);
                return;
            }

            Json::Value item;
            item["id"] = member.id;
            item["name"] = member.name;
            item["department"] = member.dept;
            item["semester"] = member.sem;
            item["borrowed"] = member.booksKept;
            item["due"] = member.due;
            item["status"] = member.status;

            auto resp = drogon::HttpResponse::newHttpJsonResponse(item);
            

            callback(resp);
        },

        {drogon::Get});

    // get loan by user id
    drogon::app().registerHandler(
        "/api/loans/members/{1}",
        [&db](const drogon::HttpRequestPtr &req,
              function<void(const drogon::HttpResponsePtr &)> &&callback, const string &idStr)
        {
            int id;

            try
            {
                id = stoi(idStr);
            }
            catch (...)
            {
                Json::Value error;
                error["error"] = "Invalid loan ID";

                auto resp = drogon::HttpResponse::newHttpJsonResponse(error);
                resp->setStatusCode(drogon::k400BadRequest);
                resp->addHeader("Access-Control-Allow-Origin",
                                "http://127.0.0.1:5500");

                callback(resp);
                return;
            }

            vector<Loan> loans;

            loans = db.getLoansByUserId(id);

            Json::Value loansJson(Json::arrayValue);

            for (const Loan &loan : loans)
            {

                Json::Value item;

                item["member id"] = loan.userId;
                item["book id"] = loan.bookId;
                item["borrow date"] = loan.borrowDate;
                // item["borrowed"] = loan.bookskept;
                item["due date"] = loan.dueDate;
                item["status"] = loan.status;

                loansJson.append(item);
            }

            Json::Value response;
            response["loans"] = loansJson;

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            

            callback(resp);
        },

        {drogon::Get});

    // get all loans
    drogon::app().registerHandler(
        "/api/loans",
        [&db](const drogon::HttpRequestPtr &req,
              function<void(const drogon::HttpResponsePtr &)> &&callback)
        {
            vector<Loan> loans;

            Json::Value loansJson(Json::arrayValue);

            loans = db.getAllLoans();

            for (const Loan &loan : loans)
            {
                Json::Value item;
                item["id"] = loan.id;
                item["member id"] = loan.userId;
                item["book id"] = loan.bookId;
                item["borrow date"] = loan.borrowDate;
                item["return date"] = loan.returnDate;
                item["due date"] = loan.dueDate;
                item["status"] = loan.status;

                loansJson.append(item);
            }

            Json::Value response;
            response["loans"] = loansJson;

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            

            callback(resp);
        },

        {drogon::Get});

    // Post methods
        //add book
    drogon::app().registerHandler(
        "/api/books",

        [&db](const drogon::HttpRequestPtr &req,
              std::function<void(const drogon::HttpResponsePtr &)> &&callback)
        {
            auto json = req->getJsonObject();

            // Validate JSON body
            if (!json ||
                !(*json)["title"].isString() ||
                !(*json)["author"].isString() ||
                !(*json)["category"].isString() ||
                !(*json)["semester"].isString() ||
                !(*json)["total"].isInt())
            {

                Json::Value error;
                error["error"] = "Invalid or missing book information";

                auto resp = drogon::HttpResponse::newHttpJsonResponse(error);
                resp->setStatusCode(drogon::k400BadRequest);
                resp->addHeader("Access-Control-Allow-Origin",
                                "http://127.0.0.1:5500");

                callback(resp);
                return;
            }

            Book book;

            book.title = (*json)["title"].asString();
            book.author = (*json)["author"].asString();
            book.category = (*json)["category"].asString();
            book.semester = (*json)["semester"].asString();
            book.total = (*json)["total"].asInt();

            if (book.title.empty() ||
                book.author.empty() ||
                book.category.empty() ||
                book.semester.empty() ||
                book.total <= 0)
            {

                Json::Value error;
                error["error"] = "Invalid book values";

                auto resp = drogon::HttpResponse::newHttpJsonResponse(error);
                resp->setStatusCode(drogon::k400BadRequest);
                resp->addHeader("Access-Control-Allow-Origin",
                                "http://127.0.0.1:5500");

                callback(resp);
                return;
            }

            if (!db.addBook(book))
            {

                Json::Value error;
                error["error"] = "Failed to add book";

                auto resp = drogon::HttpResponse::newHttpJsonResponse(error);
                resp->setStatusCode(drogon::k500InternalServerError);
                resp->addHeader("Access-Control-Allow-Origin",
                                "http://127.0.0.1:5500");

                callback(resp);
                return;
            }

            Json::Value response;
            response["message"] = "Book added successfully";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k201Created);
            

            callback(resp);
        },

        {drogon::Post});

    //add member
    drogon::app().registerHandler(
        "/api/members",
        [&db](const drogon::HttpRequestPtr &req,
              function<void(const drogon::HttpResponsePtr &)> &&callback)
        {
            auto json = req->getJsonObject();

            if(!json || 
            !(*json)["id"].isInt() ||
            !(*json)["name"].isString() ||
            !(*json)["department"].isString() ||
            !(*json)["semester"].isString() ){
                Json::Value error;

                error["error"] = "Invalid or missing member information";
                auto resp = drogon::HttpResponse::newHttpJsonResponse(error);
                resp->setStatusCode(drogon::k400BadRequest);
                resp->addHeader("Access-Control-Allow-Origin",
                                    "http://127.0.0.1:5500");
                callback(resp);
                return;
        }

        Member member;

        member.id = (*json)["id"].asInt();
        member.name = (*json)["name"].asString();
        member.dept = (*json)["department"].asString();
        member.sem = (*json)["semester"].asString();

        if(
            member.id <=0 ||
            member.name.empty() || 
            member.dept.empty()||
            member.sem.empty()
        ){
            Json::Value error;

                error["error"] = "Invalid member values";
                auto resp = drogon::HttpResponse::newHttpJsonResponse(error);
                resp->setStatusCode(drogon::k400BadRequest);
                resp->addHeader("Access-Control-Allow-Origin",
                                    "http://127.0.0.1:5500");
                callback(resp);
                return;
        }
        if(!db.addMember(member)){
            Json::Value error;
            error["error"] = "Failed to add member";
                auto resp = drogon::HttpResponse::newHttpJsonResponse(error);
                resp->setStatusCode(drogon::k500InternalServerError);
                resp->addHeader("Access-Control-Allow-Origin",
                                    "http://127.0.0.1:5500");
                callback(resp);
                return;
        }

        Json::Value response;
            response["message"] = "Member added successfully";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k201Created);
            

            callback(resp);

        },

        {drogon::Post}
    );

    //Borrow book
    drogon::app().registerHandler(
            "/api/books/{1}/borrow",
            [&db](const drogon::HttpRequestPtr& req,
          std::function<void(const drogon::HttpResponsePtr&)>&& callback,
          const std::string& idStr) {
            int id ;

            //id validation
            Json::Value response;
            try {
                id = stoi(idStr);
            if (id <= 0) {
                throw std::invalid_argument("Invalid ID");
            }
        }
        catch (...) {
            response["status"] = "error";
            response["message"] = "Invalid book ID";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k400BadRequest);
            callback(resp);
            return;
        }

        auto json = req->getJsonObject();

        //validate json

        if (!json ||
            !json->isMember("userId") ||
            !(*json)["userId"].isInt()) {

            response["status"] = "error";
            response["message"] = "Invalid or missing information";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k400BadRequest);
            
            callback(resp);
            return;
        }
        int userId = (*json)["userId"].asInt();
        cout << userId << endl;

        if(!db.borrowBook(userId,id)){
            response["status"] = "error";
            response["message"] = "Book cannot be borrowed";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k406NotAcceptable);
            
            callback(resp);
            return;
        }

        response["status"] = "success";
        response["message"] = "Book borrowed successfully";

        auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
        resp->setStatusCode(drogon::k200OK);

        

        callback(resp);
    },
    {drogon::Post}
        );


    
    //update book
    drogon::app().registerHandler(
    "/api/books/{1}",
    [&db](const drogon::HttpRequestPtr& req,
          std::function<void(const drogon::HttpResponsePtr&)>&& callback,
          const std::string& idStr) {

        Json::Value response;

        int id;

        try {
            size_t pos;
            id = std::stoi(idStr, &pos);

            if (pos != idStr.size() || id <= 0) {
                throw std::invalid_argument("Invalid ID");
            }
        }
        catch (...) {
            response["status"] = "error";
            response["message"] = "Invalid book ID";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k400BadRequest);
            
            callback(resp);
            return;
        }

        auto json = req->getJsonObject();

        if (!json ||
            !json->isMember("title") ||
            !json->isMember("author") ||
            !json->isMember("category") ||
            !json->isMember("semester") ||
            !json->isMember("total") ||
            !(*json)["title"].isString() ||
            !(*json)["author"].isString() ||
            !(*json)["category"].isString() ||
            !(*json)["semester"].isString() ||
            !(*json)["total"].isInt()) {

            response["status"] = "error";
            response["message"] = "Invalid or missing book information";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k400BadRequest);
            
            callback(resp);
            return;
        }

        Book book;

        book.id = id;
        book.title = (*json)["title"].asString();
        book.author = (*json)["author"].asString();
        book.category = (*json)["category"].asString();
        book.semester = (*json)["semester"].asString();
        book.total = (*json)["total"].asInt();

        if (book.title.empty() || book.author.empty() ||
            book.category.empty() || book.semester.empty() ||
            book.total <= 0) {

            response["status"] = "error";
            response["message"] = "Invalid book information";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k400BadRequest);
            
            callback(resp);
            return;
        }

        if (!db.updateBook(book)) {
            response["status"] = "error";
            response["message"] = "Book update failed or book not found";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k400BadRequest);
            
            callback(resp);
            return;
        }

        response["status"] = "success";
        response["message"] = "Book updated successfully";

        auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
        

        callback(resp);
    },
    {drogon::Put}
);

    //update member
    drogon::app().registerHandler(
    "/api/members/{1}",
    [&db](const drogon::HttpRequestPtr& req,
          std::function<void(const drogon::HttpResponsePtr&)>&& callback,
          const std::string& idStr) {

        Json::Value response;

        int id;

        try {
            size_t pos;
            id = std::stoi(idStr, &pos);

            if (pos != idStr.size() || id <= 0) {
                throw std::invalid_argument("Invalid ID");
            }
        }
        catch (...) {
            response["status"] = "error";
            response["message"] = "Invalid member ID";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k400BadRequest);
            
            callback(resp);
            return;
        }

        auto json = req->getJsonObject();

        if (!json ||
            !json->isMember("memId") ||
            !json->isMember("name") ||
            !json->isMember("department") ||
            !json->isMember("semester") ||
            !(*json)["name"].isString() ||
            !(*json)["department"].isString() ||
            !(*json)["semester"].isString() ||
            !(*json)["memId"].isInt()) {

            response["status"] = "error";
            response["message"] = "Invalid or missing member information";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k400BadRequest);
            
            callback(resp);
            return;
        }

        Member member;

        member.id = (*json)["memId"].asInt();
        member.name = (*json)["name"].asString();
        member.dept = (*json)["department"].asString();
        member.sem = (*json)["semester"].asString();

        if (member.name.empty() || member.dept.empty() ||
            member.sem.empty() ||
            member.id <= 0) {

            response["status"] = "error";
            response["message"] = "Invalid member information";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k400BadRequest);
            
            callback(resp);
            return;
        }

        if (!db.updateMember(id,member)) {
            response["status"] = "error";
            response["message"] = "Member update failed or member not found";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k400BadRequest);
            
            callback(resp);
            return;
        }

        response["status"] = "success";
        response["message"] = "Member updated successfully";

        auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
        

        callback(resp);
    },
    {drogon::Put}
);

//delete book
drogon::app().registerHandler(
    "/api/books/{1}",
    [&db](const drogon::HttpRequestPtr& req,
          std::function<void(const drogon::HttpResponsePtr&)>&& callback,
          const std::string& idStr) {

        Json::Value response;
        int id;

        try {
            id = std::stoi(idStr);

            if (id <= 0) {
                throw std::invalid_argument("Invalid ID");
            }
        }
        catch (...) {
            response["status"] = "error";
            response["message"] = "Invalid book ID";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k400BadRequest);
            callback(resp);
            return;
        }

        if (!db.deleteBook(id)) {
            response["status"] = "error";
            response["message"] = "Book not found or deletion failed";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k404NotFound);
            callback(resp);
            return;
        }

        response["status"] = "success";
        response["message"] = "Book deleted successfully";

        auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
        resp->setStatusCode(drogon::k200OK);

        

        callback(resp);
    },
    {drogon::Delete}
);


//delete member
    drogon::app().registerHandler(
    "/api/members/{1}",
    [&db](const drogon::HttpRequestPtr& req,
          std::function<void(const drogon::HttpResponsePtr&)>&& callback,
          const std::string& idStr) {

        Json::Value response;
        int id;

        try {
            id = std::stoi(idStr);

            if (id <= 0) {
                throw std::invalid_argument("Invalid ID");
            }
        }
        catch (...) {
            response["status"] = "error";
            response["message"] = "Invalid member ID";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k400BadRequest);
            callback(resp);
            return;
        }

        if (!db.deleteMember(id)) {
            response["status"] = "error";
            response["message"] = "Member not found or deletion failed";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k404NotFound);
            callback(resp);
            return;
        }

        response["status"] = "success";
        response["message"] = "Member deleted successfully";

        auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
        resp->setStatusCode(drogon::k200OK);

        

        callback(resp);
    },
    {drogon::Delete}
);

//return book
drogon::app().registerHandler(
    "/api/loans/{1}/return",
    [&db](const drogon::HttpRequestPtr& req,
          std::function<void(const drogon::HttpResponsePtr&)>&& callback,
          const std::string& idStr) {

        Json::Value response;
        int id;

        try {
            size_t pos;
            id = std::stoi(idStr, &pos);

            if (pos != idStr.size() || id <= 0) {
                throw std::invalid_argument("Invalid ID");
            }
        }
        catch (...) {
            response["status"] = "error";
            response["message"] = "Invalid loan ID";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k400BadRequest);
            callback(resp);
            return;
        }

        if (!db.returnBook(id)) {
            response["status"] = "error";
            response["message"] = "Return failed";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
            resp->setStatusCode(drogon::k400BadRequest);
            callback(resp);
            return;
        }

        response["status"] = "success";
        response["message"] = "Book returned successfully";

        auto resp = drogon::HttpResponse::newHttpJsonResponse(response);
        resp->setStatusCode(drogon::k200OK);

        

        callback(resp);
    },
    {drogon::Post}
);



    



        

// 1. Handle OPTIONS preflight requests for all routes
drogon::app().registerPreRoutingAdvice(
    [](const drogon::HttpRequestPtr &req,
       drogon::AdviceCallback &&stop,
       drogon::AdviceChainCallback &&pass)
    {
        if (req->method() == drogon::HttpMethod::Options)
        {
            auto resp = drogon::HttpResponse::newHttpResponse();
            resp->setStatusCode(drogon::k204NoContent);
            resp->addHeader("Access-Control-Allow-Origin", "*");
            resp->addHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
            resp->addHeader("Access-Control-Allow-Headers", "Content-Type");
            stop(resp);
            return;
        }
        pass();
    });

// 2. Attach CORS headers to every normal response (GET, POST, PUT, DELETE, errors)
drogon::app().registerPostHandlingAdvice(
    [](const drogon::HttpRequestPtr &req,
       const drogon::HttpResponsePtr &resp)
    {
        resp->addHeader("Access-Control-Allow-Origin", "*");
        resp->addHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
        resp->addHeader("Access-Control-Allow-Headers", "Content-Type");
    });

    // Start HTTP server
    drogon::app()
        .addListener("127.0.0.1", 8080)
        .run();

    return 0;
}
