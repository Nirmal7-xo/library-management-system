#pragma once
#include <string>
#include <vector>
using namespace std;

struct Book {
    int id;
    string title, author;
    bool isIssued = false;
    int issuedToMemberId = -1;
};

struct Member {
    int id;
    string name;
    vector<int> borrowedBookIds;
};

struct BorrowRecord {
    int bookId, memberId;
    string issueDate, returnDate;
};

class Library {
public:
    void addBook(int id, const string& title, const string& author);
    void addMember(int id, const string& name);
    void issueBook(int bookId, int memberId, const string& date);
    void returnBook(int bookId, const string& date);
    void searchByTitle(const string& keyword) const;
    void searchByAuthor(const string& keyword) const;
    void listBooks() const;
    void listMembers() const;
    void listBorrowRecords() const;

private:
    vector<Book> books;
    vector<Member> members;
    vector<BorrowRecord> records;

    Book* findBook(int id);
    Member* findMember(int id);
};
