// combine functions
#include <stdio.h>
#include "lib.h"
#include <stdlib.h>

void lentBooks(User *mem) {
    User selUser = *mem;
    int n[bookCount], found = 0;
    // need a loop
    printf("Search for the book\n");
    searchBook(n);
    printf("\nChoose the book to be lent. Type 0 to return: ");
    scanf(" %d", &found);
    if (!found) {
        return;
    }
    printf("How many book to be lent: ");
    int cnt = 0;
    scanf("%d", &cnt);
    selUser.booksKept += cnt;
    books[n[found - 1]].booklent += cnt;
    books[n[found - 1]].available = books[n[found - 1]].total - books[n[found - 1]].booklent;
    *mem = selUser;
    printf("Book has been lent for 15 days.\n");
}

void returnBook(User *mem) {
    User selUser = *mem;
    int n[bookCount], found = 0;
    // need a loop
    printf("Search for the book\n");
    searchBook(n);
    printf("\nChoose the book to be returned. Type 0 to return: ");
    scanf(" %d", &found);
    if (!found) {
        return;
    }
    printf("How many book to be lent: ");
    int cnt = 0;
    scanf("%d", &cnt);
    selUser.booksKept -= cnt;
    books[n[found - 1]].booklent -= cnt;
    books[n[found - 1]].available += cnt;
    *mem = selUser;
    printf("Book has been returned.\n");
}



void load(){
     loadFile();
     dynamicArrayLoad();
     loadUserArray();
     loadBooksArray();

}

void updateCounter(){
    counter = fopen("counter.txt", "w");
    fprintf(counter,"%10s|%10s\n%10d%10d","User Count","Book Count",userCount,bookCount);
    fclose(counter);
}

void loadFile(){
    fmem = fopen("user.txt", "a+");
     fbook = fopen("books.txt", "a+");
     counter = fopen("counter.txt","a+");
    

     if (fmem == NULL || fbook == NULL || counter==NULL) {
        printf("The file is not opened.");
    }
    else{
        printf("File opened successfully\n");
    }
    //set position to the end
    
    fseek(fmem, 0, SEEK_END);
    fseek(fbook, 0, SEEK_END);
    fseek(counter,0,SEEK_END);
    //check file if empty or not
    if(ftell(fmem)==0){
        fprintf(fmem,"%8s|%20s|%5s|%5s|%10s|%5s|%10s\n","Id","Name","Dept","Sem","Borrowed","Due","Status");

    }
    if(ftell(fbook)==0){
        fprintf(fbook,"%8s|%30s|%30s|%10s|%5s|%6s|%10s|%10s|%10s\n","Id","Name","Author","Catagory","Sem","total","Borrowed","Available","Status");

    }
    if(ftell(counter)==0){
         fprintf(counter,"%10s|%10s\n%10d%10d","User Count","Book Count",0,0);
    }
    else{
        fseek(counter, -20,SEEK_END );
        
    fscanf(counter,"%10d%10d",userNum,bookNum);
    }


    printf("Loading successfull\nTotal User:%d\nTotal Books:%d\n",userCount,bookCount);
    //
    fclose(fmem);
    fclose(fbook);
    fclose(counter);
}

void dynamicArrayLoad(){
    users = malloc((userCount+100) * sizeof(struct User));
    books = malloc((bookCount+100) * sizeof(struct Book));
    fmem=fopen(FIle_Mem,"r");
    fbook=fopen(File_Book,"r");
    for(int i=0; i<userCount; i++){
        
    }
}

void loadUserArray(){
    fmem = fopen("user.txt", "r");
    if (fmem == NULL) {
        perror("user.txt");
        return;
    }
    char line[256];
     fgets(line, sizeof line, fmem);  // Skip the header
    
    for (int i = 0; i < userCount && fgets(line, sizeof line, fmem) != NULL; i++) {
        char status[11];
        int fields = sscanf(line,
            " %8d| %20[^|]| %5[^|]| %5[^|]|%10d|%5d| %10[^\r\n]",
            &users[i].id, users[i].name, users[i].dept,
            users[i].sem, &users[i].booksKept, &users[i].due,
            users[i].status);

        if (fields != 7) {
            printf("Parsed %d fields; line=[%s]\n", fields, line);
            continue;
        }
        // char *statusStart = status;
        // while (*statusStart == ' ') {
        //     statusStart++;
        // }
        // if (sscanf(statusStart, "%9s", users[i].status) != 1) {
        //     users[i].status[0] = '\0';
        // }
    }

    fclose(fmem);
}

void loadBooksArray(){
    fbook = fopen("books.txt", "r");
    if (fbook == NULL) {
        perror("user.txt");
        loadBooksArray();
    }
    char line[256];
     fgets(line, sizeof line, fbook);  // Skip the header
    
    for (int i = 0; i < bookCount && fgets(line, sizeof line, fbook) != NULL; i++) {
        char category[11];
        char status[11];
        int fields = sscanf(line,
            " %8d| %30[^|]| %30[^|]| %10[^|]| %5[^|]| %6d| %10d| %10d| %10[^\r\n]",
            &books[i].id, books[i].name, books[i].author, category,
            books[i].sem, &books[i].total, &books[i].booklent,
            &books[i].available, books[i].status);

        if (fields != 9) {
            printf("Parsed %d fields; line=[%s]\n", fields, line);
            continue;
        }
        // if (sscanf(category, "%9s", books[i].catg) != 1) {
        //     books[i].catg[0] = '\0';
        // }
        // char *statusStart = status;
        // while (*statusStart == ' ') {
        //     statusStart++;
        // }
        // if (sscanf(statusStart, "%9s", books[i].status) != 1) {
        //     books[i].status[0] = '\0';
        // }
        /*
        category contains the category field, including any padding spaces from the file.
         The sscanf call with %9s skips leading whitespace, copies up to nine non-whitespace characters into books[i].catg, and adds a null terminator.
         If it finds no word, the code sets the category to an empty string.
        The status handling works similarly: statusStart points to the status text, and the while loop advances past leading spaces. 
        The following sscanf copies up to nine characters into books[i].status; if there’s no status text, it stores an empty string instead.*/
    }

    fclose(fbook);

}

void reloadFile(){
    fmem = fopen(FIle_Mem, "w");
    fbook = fopen(File_Book,"w");
    if (fmem == NULL || fbook == NULL) {
        perror("Could not open data files for reload");
        if (fmem != NULL) {
            fclose(fmem);
        }
        if (fbook != NULL) {
            fclose(fbook);
        }
        return;
    }
    //header
    fprintf(fmem,"%8s|%20s|%5s|%5s|%10s|%5s|%10s\n","Id","Name","Dept","Sem","Borrowed","Due","Status");
    fprintf(fbook,"%8s|%30s|%30s|%10s|%5s|%6s|%10s|%10s|%10s\n","Id","Name","Author","Catagory","Sem","total","Borrowed","Available","Status");

    for (int i = 0; i < userCount; i++) {
        updateUserStatus(&users[i]);
        fprintf(fmem,"%8d|%20s|%5s|%5s|%10d|%5d|%10s\n",users[i].id,users[i].name,users[i].dept,users[i].sem,users[i].booksKept,users[i].due,users[i].status);
    }
    for (int j = 0; j < bookCount; j++) {
        updateBookStatus(&books[j]);
        fprintf(fbook,"%8d|%30s|%30s|%10s|%5s|%6d|%10d|%10d|%10s\n",books[j].id,books[j].name,books[j].author,books[j].catg,books[j].sem,books[j].total,books[j].booklent,books[j].available,books[j].status);
    }
    fclose(fmem);
    fclose(fbook);
    printf("\nFile reload is successful.");


}

