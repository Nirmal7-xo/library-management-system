#include "../include/library.h"
#include <iostream>
#include <limits>
using namespace std;

static void clearInput() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    Library lib;
    int choice;

    while (true) {
        cout << "\n=== Library Management System ===\n"
             << "1. Add Book\n"
             << "2. Add Member\n"
             << "3. Issue Book\n"
             << "4. Return Book\n"
             << "5. Search by Title\n"
             << "6. Search by Author\n"
             << "7. List All Books\n"
             << "8. List All Members\n"
             << "9. Borrow Records\n"
             << "0. Exit\n"
             << "Choice: ";
        cin >> choice;
        clearInput();

        if (choice == 0) break;

        int id, memberId;
        string title, author, name, date, keyword;

        switch (choice) {
        case 1:
            cout << "Book ID: "; cin >> id; clearInput();
            cout << "Title: ";   getline(cin, title);
            cout << "Author: ";  getline(cin, author);
            lib.addBook(id, title, author);
            break;
        case 2:
            cout << "Member ID: "; cin >> id; clearInput();
            cout << "Name: ";      getline(cin, name);
            lib.addMember(id, name);
            break;
        case 3:
            cout << "Book ID: ";   cin >> id; clearInput();
            cout << "Member ID: "; cin >> memberId; clearInput();
            cout << "Date (YYYY-MM-DD): "; getline(cin, date);
            lib.issueBook(id, memberId, date);
            break;
        case 4:
            cout << "Book ID: "; cin >> id; clearInput();
            cout << "Date (YYYY-MM-DD): "; getline(cin, date);
            lib.returnBook(id, date);
            break;
        case 5:
            cout << "Title keyword: "; getline(cin, keyword);
            lib.searchByTitle(keyword);
            break;
        case 6:
            cout << "Author keyword: "; getline(cin, keyword);
            lib.searchByAuthor(keyword);
            break;
        case 7: lib.listBooks();         break;
        case 8: lib.listMembers();       break;
        case 9: lib.listBorrowRecords(); break;
        default: cout << "Invalid choice.\n";
        }
    }
    return 0;
}
