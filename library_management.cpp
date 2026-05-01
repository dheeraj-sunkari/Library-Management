#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <ctime>

using namespace std;

// ─────────────────────────────────────────────
//  Book Class
// ─────────────────────────────────────────────
class Book {
private:
    int    bookId;
    string title;
    string author;
    string category;
    int    totalCopies;
    int    availableCopies;

public:
    Book() {}
    Book(int id, string t, string a, string cat, int copies)
        : bookId(id), title(t), author(a), category(cat),
          totalCopies(copies), availableCopies(copies) {}

    // Getters
    int    getBookId()         const { return bookId;          }
    string getTitle()          const { return title;           }
    string getAuthor()         const { return author;          }
    string getCategory()       const { return category;        }
    int    getTotalCopies()    const { return totalCopies;     }
    int    getAvailableCopies()const { return availableCopies; }

    // Setters
    void setTitle(const string& t)    { title = t;    }
    void setAuthor(const string& a)   { author = a;   }
    void setCategory(const string& c) { category = c; }

    bool issueBook() {
        if (availableCopies <= 0) return false;
        availableCopies--;
        return true;
    }

    bool returnBook() {
        if (availableCopies >= totalCopies) return false;
        availableCopies++;
        return true;
    }

    void writeToFile(ofstream& fout) const {
        fout << bookId         << "\n"
             << title          << "\n"
             << author         << "\n"
             << category       << "\n"
             << totalCopies    << "\n"
             << availableCopies << "\n";
    }

    bool readFromFile(ifstream& fin) {
        if (!(fin >> bookId)) return false;
        fin.ignore();
        getline(fin, title);
        getline(fin, author);
        getline(fin, category);
        fin >> totalCopies >> availableCopies;
        fin.ignore();
        return true;
    }

    void display() const {
        cout << left
             << setw(6)  << bookId
             << setw(28) << title.substr(0, 26)
             << setw(20) << author.substr(0, 18)
             << setw(14) << category
             << setw(7)  << totalCopies
             << setw(7)  << availableCopies
             << "\n";
    }
};

// ─────────────────────────────────────────────
//  Member Class
// ─────────────────────────────────────────────
class Member {
private:
    int    memberId;
    string name;
    string phone;
    string email;
    int    booksIssued;   // current count

public:
    Member() {}
    Member(int id, string n, string ph, string em)
        : memberId(id), name(n), phone(ph), email(em), booksIssued(0) {}

    int    getMemberId()   const { return memberId;   }
    string getName()       const { return name;       }
    string getPhone()      const { return phone;      }
    string getEmail()      const { return email;      }
    int    getBooksIssued()const { return booksIssued;}

    void setName(const string& n)  { name  = n; }
    void setPhone(const string& p) { phone = p; }
    void setEmail(const string& e) { email = e; }

    bool canIssue()  const { return booksIssued < 3; } // max 3 books
    void incrementIssued() { booksIssued++; }
    void decrementIssued() { if (booksIssued > 0) booksIssued--; }

    void writeToFile(ofstream& fout) const {
        fout << memberId    << "\n"
             << name        << "\n"
             << phone       << "\n"
             << email       << "\n"
             << booksIssued << "\n";
    }

    bool readFromFile(ifstream& fin) {
        if (!(fin >> memberId)) return false;
        fin.ignore();
        getline(fin, name);
        getline(fin, phone);
        getline(fin, email);
        fin >> booksIssued;
        fin.ignore();
        return true;
    }

    void display() const {
        cout << left
             << setw(8)  << memberId
             << setw(22) << name.substr(0, 20)
             << setw(14) << phone
             << setw(26) << email.substr(0, 24)
             << setw(5)  << booksIssued
             << "\n";
    }
};

// ─────────────────────────────────────────────
//  BorrowRecord Struct
// ─────────────────────────────────────────────
struct BorrowRecord {
    int    recordId;
    int    memberId;
    int    bookId;
    string memberName;
    string bookTitle;
    string issueDate;
    string returnDate;  // empty if not returned
    bool   returned;

    void writeToFile(ofstream& fout) const {
        fout << recordId   << "\n"
             << memberId   << "\n"
             << bookId     << "\n"
             << memberName << "\n"
             << bookTitle  << "\n"
             << issueDate  << "\n"
             << returnDate << "\n"
             << returned   << "\n";
    }

    bool readFromFile(ifstream& fin) {
        if (!(fin >> recordId)) return false;
        fin >> memberId >> bookId;
        fin.ignore();
        getline(fin, memberName);
        getline(fin, bookTitle);
        getline(fin, issueDate);
        getline(fin, returnDate);
        fin >> returned;
        fin.ignore();
        return true;
    }
};

// ─────────────────────────────────────────────
//  Library Class
// ─────────────────────────────────────────────
class Library {
private:
    vector<Book>         books;
    vector<Member>       members;
    vector<BorrowRecord> records;

    const string BOOKS_FILE   = "lib_books.dat";
    const string MEMBERS_FILE = "lib_members.dat";
    const string RECORDS_FILE = "lib_records.dat";

    // ── File helpers ──
    void loadBooks() {
        books.clear();
        ifstream fin(BOOKS_FILE);
        Book b;
        while (b.readFromFile(fin)) books.push_back(b);
        fin.close();
    }
    void saveBooks() {
        ofstream fout(BOOKS_FILE);
        for (auto& b : books) b.writeToFile(fout);
    }

    void loadMembers() {
        members.clear();
        ifstream fin(MEMBERS_FILE);
        Member m;
        while (m.readFromFile(fin)) members.push_back(m);
        fin.close();
    }
    void saveMembers() {
        ofstream fout(MEMBERS_FILE);
        for (auto& m : members) m.writeToFile(fout);
    }

    void loadRecords() {
        records.clear();
        ifstream fin(RECORDS_FILE);
        BorrowRecord r;
        while (r.readFromFile(fin)) records.push_back(r);
        fin.close();
    }
    void saveRecords() {
        ofstream fout(RECORDS_FILE);
        for (auto& r : records) r.writeToFile(fout);
    }

    // ── Index finders ──
    int findBook(int id) {
        for (int i = 0; i < (int)books.size(); i++)
            if (books[i].getBookId() == id) return i;
        return -1;
    }
    int findMember(int id) {
        for (int i = 0; i < (int)members.size(); i++)
            if (members[i].getMemberId() == id) return i;
        return -1;
    }

    // ── Current date string ──
    string currentDate() {
        time_t t = time(0);
        tm* now = localtime(&t);
        char buf[20];
        sprintf(buf, "%02d/%02d/%04d",
                now->tm_mday, now->tm_mon + 1, now->tm_year + 1900);
        return string(buf);
    }

    int nextBookId()   { return books.empty()   ? 101 : books.back().getBookId() + 1;     }
    int nextMemberId() { return members.empty() ? 1   : members.back().getMemberId() + 1; }
    int nextRecordId() { return records.empty() ? 1   : records.back().recordId + 1;      }

    void bookHeader() {
        cout << "\n" << left
             << setw(6)  << "ID"
             << setw(28) << "Title"
             << setw(20) << "Author"
             << setw(14) << "Category"
             << setw(7)  << "Total"
             << setw(7)  << "Avail"
             << "\n" << string(82, '-') << "\n";
    }
    void memberHeader() {
        cout << "\n" << left
             << setw(8)  << "MemberID"
             << setw(22) << "Name"
             << setw(14) << "Phone"
             << setw(26) << "Email"
             << setw(5)  << "Issued"
             << "\n" << string(75, '-') << "\n";
    }

public:
    Library() { loadBooks(); loadMembers(); loadRecords(); }

    // ─────────────────────────────────────────
    //  BOOK OPERATIONS
    // ─────────────────────────────────────────
    void addBook() {
        string title, author, category;
        int copies;

        cout << "\n--- Add New Book ---\n";
        int id = nextBookId();
        cout << "Auto Book ID : " << id << "\n";
        cin.ignore();
        cout << "Title        : "; getline(cin, title);
        cout << "Author       : "; getline(cin, author);
        cout << "Category     : "; getline(cin, category);
        cout << "No. of Copies: "; cin >> copies;

        books.push_back(Book(id, title, author, category, copies));
        saveBooks();
        cout << "\n✔ Book added successfully! Book ID: " << id << "\n";
    }

    void displayAllBooks() {
        if (books.empty()) { cout << "\nNo books found.\n"; return; }
        bookHeader();
        for (auto& b : books) b.display();
        cout << "\nTotal Books: " << books.size() << "\n";
    }

    void searchBook() {
        int choice;
        cout << "\n--- Search Book ---\n";
        cout << "1. Search by Title\n2. Search by Author\nChoice: ";
        cin >> choice;
        cin.ignore();

        string keyword;
        cout << "Enter keyword: "; getline(cin, keyword);

        // Convert keyword to lowercase
        string kwLower = keyword;
        transform(kwLower.begin(), kwLower.end(), kwLower.begin(), ::tolower);

        bool found = false;
        bookHeader();
        for (auto& b : books) {
            string field = (choice == 1) ? b.getTitle() : b.getAuthor();
            string fieldLower = field;
            transform(fieldLower.begin(), fieldLower.end(), fieldLower.begin(), ::tolower);

            if (fieldLower.find(kwLower) != string::npos) {
                b.display();
                found = true;
            }
        }
        if (!found) cout << "\nNo books found matching '" << keyword << "'\n";
    }

    void updateBook() {
        int id;
        cout << "\n--- Update Book ---\n";
        cout << "Enter Book ID: "; cin >> id;
        int idx = findBook(id);
        if (idx == -1) { cout << "\nBook not found!\n"; return; }

        string tmp; cin.ignore();
        cout << "New Title    [" << books[idx].getTitle()    << "]: "; getline(cin, tmp);
        if (!tmp.empty()) books[idx].setTitle(tmp);
        cout << "New Author   [" << books[idx].getAuthor()   << "]: "; getline(cin, tmp);
        if (!tmp.empty()) books[idx].setAuthor(tmp);
        cout << "New Category [" << books[idx].getCategory() << "]: "; getline(cin, tmp);
        if (!tmp.empty()) books[idx].setCategory(tmp);

        saveBooks();
        cout << "\n✔ Book updated successfully!\n";
    }

    void deleteBook() {
        int id;
        cout << "\n--- Delete Book ---\n";
        cout << "Enter Book ID: "; cin >> id;
        int idx = findBook(id);
        if (idx == -1) { cout << "\nBook not found!\n"; return; }

        bookHeader();
        books[idx].display();
        cout << "Confirm delete? (y/n): "; char c; cin >> c;
        if (c == 'y' || c == 'Y') {
            books.erase(books.begin() + idx);
            saveBooks();
            cout << "\n✔ Book deleted!\n";
        }
    }

    // ─────────────────────────────────────────
    //  MEMBER OPERATIONS
    // ─────────────────────────────────────────
    void addMember() {
        string name, phone, email;
        cout << "\n--- Add New Member ---\n";
        int id = nextMemberId();
        cout << "Auto Member ID : " << id << "\n";
        cin.ignore();
        cout << "Full Name      : "; getline(cin, name);
        cout << "Phone          : "; getline(cin, phone);
        cout << "Email          : "; getline(cin, email);

        members.push_back(Member(id, name, phone, email));
        saveMembers();
        cout << "\n✔ Member added! Member ID: " << id << "\n";
    }

    void displayAllMembers() {
        if (members.empty()) { cout << "\nNo members found.\n"; return; }
        memberHeader();
        for (auto& m : members) m.display();
        cout << "\nTotal Members: " << members.size() << "\n";
    }

    void updateMember() {
        int id;
        cout << "\n--- Update Member ---\n";
        cout << "Enter Member ID: "; cin >> id;
        int idx = findMember(id);
        if (idx == -1) { cout << "\nMember not found!\n"; return; }

        string tmp; cin.ignore();
        cout << "New Name  [" << members[idx].getName()  << "]: "; getline(cin, tmp);
        if (!tmp.empty()) members[idx].setName(tmp);
        cout << "New Phone [" << members[idx].getPhone() << "]: "; getline(cin, tmp);
        if (!tmp.empty()) members[idx].setPhone(tmp);
        cout << "New Email [" << members[idx].getEmail() << "]: "; getline(cin, tmp);
        if (!tmp.empty()) members[idx].setEmail(tmp);

        saveMembers();
        cout << "\n✔ Member updated!\n";
    }

    void deleteMember() {
        int id;
        cout << "\n--- Delete Member ---\n";
        cout << "Enter Member ID: "; cin >> id;
        int idx = findMember(id);
        if (idx == -1) { cout << "\nMember not found!\n"; return; }

        memberHeader();
        members[idx].display();
        cout << "Confirm delete? (y/n): "; char c; cin >> c;
        if (c == 'y' || c == 'Y') {
            members.erase(members.begin() + idx);
            saveMembers();
            cout << "\n✔ Member deleted!\n";
        }
    }

    // ─────────────────────────────────────────
    //  ISSUE BOOK
    // ─────────────────────────────────────────
    void issueBook() {
        int mId, bId;
        cout << "\n--- Issue Book ---\n";
        cout << "Enter Member ID : "; cin >> mId;
        cout << "Enter Book ID   : "; cin >> bId;

        int mIdx = findMember(mId);
        int bIdx = findBook(bId);

        if (mIdx == -1) { cout << "\nMember not found!\n"; return; }
        if (bIdx == -1) { cout << "\nBook not found!\n";   return; }
        if (!members[mIdx].canIssue()) {
            cout << "\nMember already has 3 books issued (maximum limit)!\n"; return;
        }
        if (!books[bIdx].issueBook()) {
            cout << "\nNo copies available for this book!\n"; return;
        }

        BorrowRecord r;
        r.recordId   = nextRecordId();
        r.memberId   = mId;
        r.bookId     = bId;
        r.memberName = members[mIdx].getName();
        r.bookTitle  = books[bIdx].getTitle();
        r.issueDate  = currentDate();
        r.returnDate = "";
        r.returned   = false;

        members[mIdx].incrementIssued();
        records.push_back(r);

        saveBooks(); saveMembers(); saveRecords();

        cout << "\n✔ Book issued successfully!\n";
        cout << "   Record ID  : " << r.recordId   << "\n";
        cout << "   Member     : " << r.memberName << "\n";
        cout << "   Book       : " << r.bookTitle  << "\n";
        cout << "   Issue Date : " << r.issueDate  << "\n";
    }

    // ─────────────────────────────────────────
    //  RETURN BOOK
    // ─────────────────────────────────────────
    void returnBook() {
        int recId;
        cout << "\n--- Return Book ---\n";
        cout << "Enter Record ID : "; cin >> recId;

        bool found = false;
        for (auto& r : records) {
            if (r.recordId == recId && !r.returned) {
                int bIdx = findBook(r.bookId);
                int mIdx = findMember(r.memberId);

                r.returned   = true;
                r.returnDate = currentDate();

                if (bIdx != -1) books[bIdx].returnBook();
                if (mIdx != -1) members[mIdx].decrementIssued();

                saveBooks(); saveMembers(); saveRecords();

                cout << "\n✔ Book returned successfully!\n";
                cout << "   Book       : " << r.bookTitle  << "\n";
                cout << "   Member     : " << r.memberName << "\n";
                cout << "   Return Date: " << r.returnDate << "\n";
                found = true;
                break;
            }
        }
        if (!found) cout << "\nRecord not found or already returned!\n";
    }

    // ─────────────────────────────────────────
    //  VIEW BORROW RECORDS
    // ─────────────────────────────────────────
    void viewRecords() {
        if (records.empty()) { cout << "\nNo borrow records found.\n"; return; }

        cout << "\n" << left
             << setw(8)  << "RecID"
             << setw(8)  << "MemID"
             << setw(6)  << "BkID"
             << setw(22) << "Member"
             << setw(24) << "Book"
             << setw(12) << "Issued"
             << setw(12) << "Returned"
             << setw(10) << "Status"
             << "\n" << string(102, '-') << "\n";

        for (auto& r : records) {
            cout << left
                 << setw(8)  << r.recordId
                 << setw(8)  << r.memberId
                 << setw(6)  << r.bookId
                 << setw(22) << r.memberName.substr(0, 20)
                 << setw(24) << r.bookTitle.substr(0, 22)
                 << setw(12) << r.issueDate
                 << setw(12) << (r.returnDate.empty() ? "---" : r.returnDate)
                 << setw(10) << (r.returned ? "Returned" : "Issued")
                 << "\n";
        }
        cout << "\nTotal Records: " << records.size() << "\n";
    }
};

// ─────────────────────────────────────────────
//  Menus
// ─────────────────────────────────────────────
void showMainMenu() {
    cout << "\n╔═══════════════════════════════════╗\n";
    cout << "║    LIBRARY MANAGEMENT SYSTEM      ║\n";
    cout << "╠═══════════════════════════════════╣\n";
    cout << "║  1. Book Management               ║\n";
    cout << "║  2. Member Management             ║\n";
    cout << "║  3. Issue Book                    ║\n";
    cout << "║  4. Return Book                   ║\n";
    cout << "║  5. View All Borrow Records       ║\n";
    cout << "║  6. Exit                          ║\n";
    cout << "╚═══════════════════════════════════╝\n";
    cout << "Enter choice: ";
}

void showBookMenu() {
    cout << "\n╔═══════════════════════════╗\n";
    cout << "║       BOOK MENU           ║\n";
    cout << "╠═══════════════════════════╣\n";
    cout << "║  1. Add Book              ║\n";
    cout << "║  2. Display All Books     ║\n";
    cout << "║  3. Search Book           ║\n";
    cout << "║  4. Update Book           ║\n";
    cout << "║  5. Delete Book           ║\n";
    cout << "║  6. Back to Main Menu     ║\n";
    cout << "╚═══════════════════════════╝\n";
    cout << "Enter choice: ";
}

void showMemberMenu() {
    cout << "\n╔═══════════════════════════╗\n";
    cout << "║      MEMBER MENU          ║\n";
    cout << "╠═══════════════════════════╣\n";
    cout << "║  1. Add Member            ║\n";
    cout << "║  2. Display All Members   ║\n";
    cout << "║  3. Update Member         ║\n";
    cout << "║  4. Delete Member         ║\n";
    cout << "║  6. Back to Main Menu     ║\n";
    cout << "╚═══════════════════════════╝\n";
    cout << "Enter choice: ";
}

// ─────────────────────────────────────────────
//  Main
// ─────────────────────────────────────────────
int main() {
    Library lib;
    int choice;

    cout << "\n  Welcome to Library Management System\n";

    do {
        showMainMenu();
        cin >> choice;

        if (choice == 1) {
            int bc;
            do {
                showBookMenu();
                cin >> bc;
                switch (bc) {
                    case 1: lib.addBook();        break;
                    case 2: lib.displayAllBooks();break;
                    case 3: lib.searchBook();     break;
                    case 4: lib.updateBook();     break;
                    case 5: lib.deleteBook();     break;
                    case 6: break;
                    default: cout << "\nInvalid!\n";
                }
            } while (bc != 6);

        } else if (choice == 2) {
            int mc;
            do {
                showMemberMenu();
                cin >> mc;
                switch (mc) {
                    case 1: lib.addMember();         break;
                    case 2: lib.displayAllMembers(); break;
                    case 3: lib.updateMember();      break;
                    case 4: lib.deleteMember();      break;
                    case 6: break;
                    default: cout << "\nInvalid!\n";
                }
            } while (mc != 6);

        } else {
            switch (choice) {
                case 3: lib.issueBook();   break;
                case 4: lib.returnBook();  break;
                case 5: lib.viewRecords(); break;
                case 6: cout << "\nThank you! Goodbye.\n"; break;
                default: cout << "\nInvalid choice!\n";
            }
        }

    } while (choice != 6);

    return 0;
}
