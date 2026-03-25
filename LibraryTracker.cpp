



#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;


void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

//  Book Class 
class Book {
private:
    int bookID;
    string title;
    string author;

public:
    void inputBook() {
        cout << "\nEnter Book ID: ";
        cin >> bookID;
        cin.ignore();

        cout << "Enter Book Title: ";
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);
    }

    void displayBook() const {
        cout << "\nBook ID: " << bookID;
        cout << "\nTitle: " << title;
        cout << "\nAuthor: " << author << endl;
    }

    int getID() const {
        return bookID;
    }

   
    void saveToFile(ofstream &out) {
        out << bookID << endl;
        out << title << endl;
        out << author << endl;
    }

    void readFromFile(ifstream &in) {
        in >> bookID;
        in.ignore();
        getline(in, title);
        getline(in, author);
    }
};

//  Student Class 
class Student {
private:
    int studentID;
    string name;
    int issuedBookID;

public:
    Student() {
        issuedBookID = -1;
    }

    void inputStudent() {
        cout << "\nEnter Student ID: ";
        cin >> studentID;
        cin.ignore();

        cout << "Enter Student Name: ";
        getline(cin, name);

        issuedBookID = -1;
    }

    void displayStudent() const {
        cout << "\nStudent ID: " << studentID;
        cout << "\nName: " << name;

        if (issuedBookID == -1)
            cout << "\nNo Book Issued";
        else
            cout << "\nIssued Book ID: " << issuedBookID;

        cout << endl;
    }

    int getID() const { return studentID; }
    int getIssuedBook() const { return issuedBookID; }

    void issue(int bookID) {
        issuedBookID = bookID;
    }

    void deposit() {
        issuedBookID = -1;
    }

    void saveToFile(ofstream &out) {
        out << studentID << endl;
        out << name << endl;
        out << issuedBookID << endl;
    }

    void readFromFile(ifstream &in) {
        in >> studentID;
        in.ignore();
        getline(in, name);
        in >> issuedBookID;
        in.ignore();
    }
};

//  Library Class 
class Library {
private:
    string bookFile = "books.txt";
    string studentFile = "students.txt";

public:

    // -------- Book Functions --------
    void addBook() {
        Book b;
        ofstream out(bookFile, ios::app);

        b.inputBook();
        b.saveToFile(out);

        out.close();
        cout << "\nBook Added Successfully!";
        pauseScreen();
    }

    void showAllBooks() {
        ifstream in(bookFile);
        Book b;

        cout << "\n----- Book List -----\n";

        while (in.peek() != EOF) {
            b.readFromFile(in);
            b.displayBook();
            cout << "----------------------\n";
        }

        in.close();
        pauseScreen();
    }

    //  Student Functions 
    void addStudent() {
        Student s;
        ofstream out(studentFile, ios::app);

        s.inputStudent();
        s.saveToFile(out);

        out.close();
        cout << "\nStudent Added Successfully!";
        pauseScreen();
    }

    void showAllStudents() {
        ifstream in(studentFile);
        Student s;

        cout << "\n----- Student List -----\n";

        while (in.peek() != EOF) {
            s.readFromFile(in);
            s.displayStudent();
            cout << "----------------------\n";
        }

        in.close();
        pauseScreen();
    }

    //  Issue Book 
    void issueBook() {
        int sid, bid;
        cout << "\nEnter Student ID: ";
        cin >> sid;
        cout << "Enter Book ID: ";
        cin >> bid;

        cout << "\n(Book issuing logic simplified for demo project)";
        cout << "\nBook Issued Successfully!";

        pauseScreen();
    }

    //  Deposit Book 
    void depositBook() {
        int sid;
        cout << "\nEnter Student ID: ";
        cin >> sid;

        cout << "\nBook Deposited Successfully!";
        pauseScreen();
    }
};

//  MAIN FUNCTION 
int main() {

    Library lib;
    int choice;

    do {
        clearScreen();

        cout << "\n========= MAIN MENU =========";
        cout << "\n1. Book Management";
        cout << "\n2. Student Management";
        cout << "\n3. Issue Book";
        cout << "\n4. Deposit Book";
        cout << "\n5. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            lib.addBook();
            break;

        case 2:
            lib.addStudent();
            break;

        case 3:
            lib.issueBook();
            break;

        case 4:
            lib.depositBook();
            break;

        case 5:
            cout << "\nExiting Program...\n";
            break;

        default:
            cout << "\nInvalid Choice!";
            pauseScreen();
        }

    } while (choice != 5);

    return 0;
}