#include <iostream>
#include <string>
using namespace std;

class Book {
    int bookID;
    string title;
    string author;
    int status;   

public:

    Book() {
        bookID = 0;
        title = "Unknown";
        author = "Unknown";
        status = 0;
    }

    Book(int id, string t, string a) {
        bookID = id;
        title = t;
        author = a;
        status = 0;
    }

    int getBookID() { 
return bookID; 
}
    string getTitle() { 
return title; 
}
    int getStatus() { 
return status;
}
    void issueBook() { 
status = 1; 
}
    void returnBook() { 
status = 0;
}

    void displayBook() {
        cout << "Book ID: " << bookID << ", Title: " << title<< ", Author: " << author<< ", Status: " << (status == 1 ? "Issued" : "Available") << endl;
    }
};

class Member {
    int memberID;
    string name;

public:

    Member() {
        memberID = 0;
        name = "Unknown";
    }

    Member(int id, string n) {
        memberID = id;
        name = n;
    }

    int getMemberID() { 
return memberID;
 }
    string getName() { 
return name;
}

    void displayMember() {
        cout << "Member ID: " << memberID
             << ", Name: " << name << endl;
    }
};
class Library {
    Book *books;     
    Member *members; 
    int totalBooks;
    int totalMembers;

public:
    Library(Book *b, int tb, Member *m, int tm) {  
        books = b;
        members = m;
        totalBooks = tb;
        totalMembers = tm;
    }

    void displayAllBooks() {
        cout << "\n--- Book List ---\n";
        for (int i = 0; i < totalBooks; i++) {
            books[i].displayBook();
        }
    }

    void displayAllMembers() {
        cout << "\n--- Member List ---\n";
        for (int i = 0; i < totalMembers; i++) {
            members[i].displayMember();
        }
    }

    void issueBook(int bookID, int memberID) {
        for (int i = 0; i < totalBooks; i++) {
            if (books[i].getBookID() == bookID) {
                if (books[i].getStatus() == 1) {
                    cout << "Sorry, the book is already issued.\n";
                    return;
                }
                books[i].issueBook();
                cout << "Book issued successfully to Member ID: " << memberID << endl;
                return;
            }
        }
        cout << "Book not found.\n";
    }

    void returnBook(int bookID) {
        for (int i = 0; i < totalBooks; i++) {
            if (books[i].getBookID() == bookID) {
                if (books[i].getStatus() == 0) {
                    cout << "This book was not issued.\n";
                    return;
                }
                books[i].returnBook();
                cout << "Book returned successfully.\n";
                return;
            }
        }
        cout << "Book not found.\n";
    }

    void checkAvailability(int bookID) {
        for (int i = 0; i < totalBooks; i++) {
            if (books[i].getBookID() == bookID) {
                cout << "Book Title: " << books[i].getTitle() << endl;
                cout << "Status: " << (books[i].getStatus() == 1 ? "Issued" : "Available") << endl;
                return;
            }
        }
        cout << "Book not found.\n";
    }
};


int main() {

    Book bookList[3] = {
        Book(101, "C++ Programming", "Writer 1"),
        Book(102, "Data Structures", "Writer 2"),
        Book(103, "Operating System", "writer 3")
    };


    Member memberList[2] = {
        Member(1, "Amit"),
        Member(2, "Rahul")
    };

    Library lib(bookList, 3, memberList, 2);

    int choice, bookID, memberID;

    cout << "------ Library Management System ------\n";

    while (true) {
        cout << "\n1. Display All Books";
        cout << "\n2. Display All Members";
        cout << "\n3. Issue Book";
        cout << "\n4. Return Book";
        cout << "\n5. Check Book Availability";
        cout << "\n6. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            lib.displayAllBooks();
            break;
        case 2:
            lib.displayAllMembers();
            break;
        case 3:
            cout << "Enter Book ID to issue: ";
            cin >> bookID;
            cout << "Enter Member ID: ";
            cin >> memberID;
            lib.issueBook(bookID, memberID);
            break;
        case 4:
            cout << "Enter Book ID to return: ";
            cin >> bookID;
            lib.returnBook(bookID);
            break;
        case 5:
            cout << "Enter Book ID to check availability: ";
            cin >> bookID;
            lib.checkAvailability(bookID);
            break;
        case 6:
            cout << "\nThank you for using the Library Management System!\n";
            return 0;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    }
}
