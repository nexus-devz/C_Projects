
#include <drogon/drogon.h>
#include "Database.h"

int main() {
    Database db;
    if (!db.connect("database/Library.db")) {
    std::cerr << "Database connection failed. Server not started.\n";
    return 1;
}
    // Register our first API endpoint
    drogon::app().registerHandler(
        "/api/health",

        [](const drogon::HttpRequestPtr& req,
           std::function<void(const drogon::HttpResponsePtr&)>&& callback) {

            Json::Value response;
            response["status"] = "ok";
            response["message"] = "Library API is running";

            auto resp = drogon::HttpResponse::newHttpJsonResponse(response);

            resp->addHeader(
    "Access-Control-Allow-Origin",
    "http://localhost:5500"
);

            callback(resp);
        },

        {drogon::Get}
    );
    //Get all books
    drogon::app().registerHandler(
    "/api/books",

    [&db](const drogon::HttpRequestPtr& req,
          std::function<void(const drogon::HttpResponsePtr&)>&& callback) {

        // Get books from SQLite
        vector<Book> books = db.getAllBooks();

        // Convert books into JSON array
        Json::Value booksJson(Json::arrayValue);

        for (const Book& book : books) {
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
    "http://localhost:5500"
);

        callback(resp);
    },

    {drogon::Get}
);

    //get book by id
    drogon::app().registerHandler(
    "/api/books/{1}",

    [&db](const drogon::HttpRequestPtr& req,
      std::function<void(const drogon::HttpResponsePtr&)>&& callback,
      const std::string& idStr) {

        // Convert string to integer
        int id;

        try {
            id = std::stoi(idStr);
        }
        catch (...) {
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

        if (!db.getBookById(id, book)) {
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

        resp->addHeader("Access-Control-Allow-Origin",
                        "http://127.0.0.1:5500");

        callback(resp);
    },

    {drogon::Get}
);


    drogon::app().registerHandler(
    "/api/members",

    [&db](const drogon::HttpRequestPtr& req,
          std::function<void(const drogon::HttpResponsePtr&)>&& callback) {

        // Get books from SQLite
        vector<Member> members = db.getAllMembers();

        // Convert books into JSON array
        Json::Value membersJson(Json::arrayValue);

        for (const Member& member : members) {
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
    "http://localhost:5500"
);

        callback(resp);
    },

    {drogon::Get}
);


    //get member by id
    drogon::app().registerHandler(
        "api/members/{1}",
        [&db](const drogon::HttpRequestPtr& req,
            function<void(const drogon::HttpResponsePtr&)>&& callback, const string& idStr){
            int id;

            try{
                id = stoi(idStr);
            }
            catch(...){
                Json::Value error;
                error["error"]="Invalid member ID";

                auto resp = drogon::HttpResponse::newHttpJsonResponse(error);
                resp ->setStatusCode(drogon::k400BadRequest);
                resp->addHeader("Access-Control-Allow-Origin",
                            "http://127.0.0.1:5500");

            callback(resp);
            return;
            }

            Member member;

            if(!db.getMemberById(id, member)){
                Json::Value error;
                error["error"]="Member not found";

                auto resp = drogon::HttpResponse::newHttpJsonResponse(error);
                resp ->setStatusCode(drogon::k404NotFound);
                resp->addHeader("Access-Control-Allow-Origin",
                            "http://127.0.0.1:5500");

            callback(resp);
            return;
            }

            Json::Value item;

            item["name"] = member.name;
            item["department"] = member.dept;
            item["semester"] = member.sem;
            // item["borrowed"] = member.bookskept;
            item["due"] = member.due;
            item["status"] = member.status;

            auto resp = drogon::HttpResponse::newHttpJsonResponse(item);
            resp->addHeader("Access-Control-Allow-Origin",
                            "http://127.0.0.1:5500");

            callback(resp);
        },

        {drogon::Get}
    );

    // Start HTTP server
    drogon::app()
        .addListener("127.0.0.1", 8080)
        .run();

    return 0;
}
