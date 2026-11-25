// user.h
#ifndef USER_H
#define USER_H
typedef struct User {
    char name[50];
    char pass[50];
    char status[10];
    char dept[10];
    int id;
    int booksKept;
    int due;
    char sem[6];
} User;

/* function prototypes — types User and Book come from types.h */
void registerUser();
void searchUser(int n[], int c);
void profile(User* user);
void searchByName(int n[]);
void searchById(int n[]);
void updateUserStatus(User *mem);
#endif