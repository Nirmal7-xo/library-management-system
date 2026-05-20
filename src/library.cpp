#include "../include/library.h"
#include <iostream>
#include <algorithm>
using namespace std;

Book* Library::findBook(int id) {
    for (auto& b : books)
        if (b.id == id) return &b;
    return nullptr;
}

Member* Library::findMember(int id) {
    for (auto& m : members)
        if (m.id == id) return &m;
    return nullptr;
}

void Library::addBook(int id, const string& title, const string& author) {
    if (findBook(id)) { cout << "Book ID already exists.\n"; return; }
    books.push_back({id, title, author});
    cout << "Book added: " << title << "\n";
}

void Library::addMember(int id, const string& name) {
    if (findMember(id)) { cout << "Member ID already exists.\n"; return; }
    members.push_back({id, name});
    cout << "Member added: " << name << "\n";
}

void Library::issueBook(int bookId, int memberId, const string& date) {
    Book* b = findBook(bookId);
    Member* m = findMember(memberId);
    if (!b) { cout << "Book not found.\n"; return; }
    if (!m) { cout << "Member not found.\n"; return; }
    if (b->isIssued) { cout << "Book already issued.\n"; return; }

    b->isIssued = true;
    b->issuedToMemberId = memberId;
    m->borrowedBookIds.push_back(bookId);
    records.push_back({bookId, memberId, date, ""});
    cout << "Book \"" << b->title << "\" issued to " << m->name << "\n";
}

void Library::returnBook(int bookId, const string& date) {
    Book* b = findBook(bookId);
    if (!b || !b->isIssued) { cout << "Book not issued or not found.\n"; return; }

    Member* m = findMember(b->issuedToMemberId);
    if (m) {
        auto& ids = m->borrowedBookIds;
        ids.erase(remove(ids.begin(), ids.end(), bookId), ids.end());
    }
    for (auto& r : records)
        if (r.bookId == bookId && r.returnDate.empty())
            r.returnDate = date;

    b->isIssued = false;
    b->issuedToMemberId = -1;
    cout << "Book \"" << b->title << "\" returned.\n";
}

void Library::searchByTitle(const string& keyword) const {
    bool found = false;
    for (const auto& b : books)
        if (b.title.find(keyword) != string::npos) {
            cout << "[" << b.id << "] " << b.title << " by " << b.author
                 << (b.isIssued ? " [Issued]" : " [Available]") << "\n";
            found = true;
        }
    if (!found) cout << "No books found.\n";
}

void Library::searchByAuthor(const string& keyword) const {
    bool found = false;
    for (const auto& b : books)
        if (b.author.find(keyword) != string::npos) {
            cout << "[" << b.id << "] " << b.title << " by " << b.author
                 << (b.isIssued ? " [Issued]" : " [Available]") << "\n";
            found = true;
        }
    if (!found) cout << "No books found.\n";
}

void Library::listBooks() const {
    if (books.empty()) { cout << "No books.\n"; return; }
    for (const auto& b : books)
        cout << "[" << b.id << "] " << b.title << " by " << b.author
             << (b.isIssued ? " [Issued]" : " [Available]") << "\n";
}

void Library::listMembers() const {
    if (members.empty()) { cout << "No members.\n"; return; }
    for (const auto& m : members) {
        cout << "[" << m.id << "] " << m.name << " | Borrowed: ";
        if (m.borrowedBookIds.empty()) cout << "None";
        else for (int id : m.borrowedBookIds) cout << id << " ";
        cout << "\n";
    }
}

void Library::listBorrowRecords() const {
    if (records.empty()) { cout << "No records.\n"; return; }
    for (const auto& r : records)
        cout << "Book:" << r.bookId << " Member:" << r.memberId
             << " Issued:" << r.issueDate
             << " Returned:" << (r.returnDate.empty() ? "N/A" : r.returnDate) << "\n";
}
