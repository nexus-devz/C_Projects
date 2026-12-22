#ifndef LOAN_H
#define LOAN_H

#include <string>

struct Loan {
    int id;
    int userId;
    int bookId;
    std::string borrowDate;
    std::string dueDate;
    std::string returnDate;
    std::string status;
};

#endif