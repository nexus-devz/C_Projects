#ifndef BOOK_H
#define BOOK_H

#include <string>

typedef struct {
    int id;
    std::string title;
    std::string author;
    std::string category;
    std::string semester;
    int total;
    int borrowed;
    int available;
    std::string status;
} Book;

#endif