#ifndef USER_H
#define USER_H
#include<bits/stdc++.h>
#include<string>
using namespace std;
extern void repeat(char ch, int n);
class User{
        string pass;
    public:
    string name;
    string status;
    string dept;
    int id;
    int booksKept;
    int due;
    string sem;
    User(string name="", int id=0, string sem="", int bookkept=0, string dept=""){
        this->name = name;
        this->id = id;
        this->sem = sem;
        this->dept = dept;
        this->booksKept = bookkept;
        due = 0;
        status = "new";
    }
    void profile(){
        repeat('-',50);
        cout <<"User profile"<<endl;
        cout<<"ID:" << id <<endl;
        cout<<"Name:" << name <<endl;
        cout<<"Department:" << dept <<endl;
        cout<<"Semester:" << sem <<endl;
        cout<<"Book borrowed:" << booksKept <<endl;
        cout<<"Due:" << due<<endl;
        cout<<"Status:" << status <<endl;
    }
};

void registerUser();
vector<int> searchUser(int c);
vector<int> searchByName();
vector<int> searchById(int n[]);
void updateUserStatus(User &mem);

#endif