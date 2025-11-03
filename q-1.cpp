#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

class LibraryItem {
private:
    string title;
    int itemID;
    bool isCheckedOut;

public:
    LibraryItem(string t = "", int id = 0)
        : title(t), itemID(id), isCheckedOut(false) {}

    virtual ~LibraryItem() {}

    void setTitle(string t) {
        if (t.empty())
            throw invalid_argument("Title cannot be empty.");
        title = t;
    }

    string getTitle() const { return title; }

    void setItemID(int id) {
        if (id <= 0)
            throw invalid_argument("Item ID must be positive.");
        itemID = id;
    }

    int getItemID() const { return itemID; }

    bool getIsCheckedOut() const { return isCheckedOut; }

    void checkOut() {
        if (isCheckedOut)
            cout << "Item already checked out!\n";
        else {
            isCheckedOut = true;
            cout << "Item checked out successfully.\n";
        }
    }

    void returnItem() {
        if (!isCheckedOut)
            cout << "Item was not checked out!\n";
        else {
            isCheckedOut = false;
            cout << "Item returned successfully.\n";
        }
    }

    virtual void displayInfo() const {
        cout << "\nItem ID: " << itemID
             << "\nTitle: " << title
             << "\nChecked Out: " << (isCheckedOut ? "Yes" : "No") << endl;
    }

    virtual double calculateFine(int daysLate) const = 0;
};

class Book : public LibraryItem {
private:
    string author;

public:
    Book(string t, int id, string a)
        : LibraryItem(t, id), author(a) {}

    void displayInfo() const override {
        cout << "\n--- Book Info ---";
        LibraryItem::displayInfo();
        cout << "Author: " << author << endl;
    }

    double calculateFine(int daysLate) const override {
        return daysLate * 2.0; // Rs.2 per day
    }
};

class DVD : public LibraryItem {
private:
    int duration; // in minutes

public:
    DVD(string t, int id, int d)
        : LibraryItem(t, id), duration(d) {}

    void displayInfo() const override {
        cout << "\n--- DVD Info ---";
        LibraryItem::displayInfo();
        cout << "Duration: " << duration << " minutes" << endl;
    }

    double calculateFine(int daysLate) const override {
        return daysLate * 3.0; // Rs.3 per day
    }
};

class Magazine : public LibraryItem {
private:
    int issueNumber;

public:
    Magazine(string t, int id, int issue)
        : LibraryItem(t, id), issueNumber(issue) {}

    void displayInfo() const override {
        cout << "\n--- Magazine Info ---";
        LibraryItem::displayInfo();
        cout << "Issue Number: " << issueNumber << endl;
    }

    double calculateFine(int daysLate) const override {
        return daysLate * 1.0; // Rs.1 per day
    }
};

int main() {
    vector<LibraryItem*> library;
    int choice;

    cout << "===== Library Management System =====\n";

    do {
        cout << "\n1. Add Book"
             << "\n2. Add DVD"
             << "\n3. Add Magazine"
             << "\n4. Display All Items"
             << "\n5. Check Out Item"
             << "\n6. Return Item"
             << "\n7. Calculate Fine"
             << "\n8. Exit"
             << "\nEnter your choice: ";
        cin >> choice;

        try {
            if (choice == 1) {
                string title, author;
                int id;
                cout << "Enter Book ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter Book Title: ";
                getline(cin, title);
                cout << "Enter Author Name: ";
                getline(cin, author);

                library.push_back(new Book(title, id, author));
                cout << "Book added successfully!\n";
            }

            else if (choice == 2) {
                string title;
                int id, duration;
                cout << "Enter DVD ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter DVD Title: ";
                getline(cin, title);
                cout << "Enter Duration (minutes): ";
                cin >> duration;

                library.push_back(new DVD(title, id, duration));
                cout << "DVD added successfully!\n";
            }

            else if (choice == 3) {
                string title;
                int id, issue;
                cout << "Enter Magazine ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter Magazine Title: ";
                getline(cin, title);
                cout << "Enter Issue Number: ";
                cin >> issue;

                library.push_back(new Magazine(title, id, issue));
                cout << "Magazine added successfully!\n";
            }

            else if (choice == 4) {
                if (library.empty())
                    cout << "No items in library.\n";
                else
                    for (auto item : library)
                        item->displayInfo();
            }

            else if (choice == 5) {
                int id;
                cout << "Enter Item ID to Check Out: ";
                cin >> id;
                bool found = false;
                for (auto item : library) {
                    if (item->getItemID() == id) {
                        item->checkOut();
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "Item not found.\n";
            }

            else if (choice == 6) {
                int id;
                cout << "Enter Item ID to Return: ";
                cin >> id;
                bool found = false;
                for (auto item : library) {
                    if (item->getItemID() == id) {
                        item->returnItem();
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "Item not found.\n";
            }

            else if (choice == 7) {
                int id, days;
                cout << "Enter Item ID: ";
                cin >> id;
                cout << "Enter Days Late: ";
                cin >> days;

                bool found = false;
                for (auto item : library) {
                    if (item->getItemID() == id) {
                        cout << "Fine: Rs." << item->calculateFine(days) << endl;
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "Item not found.\n";
            }

            else if (choice == 8) {
                cout << "Exiting... Thank you!\n";
            }

            else {
                cout << "Invalid choice! Try again.\n";
            }

        } catch (const exception &e) {
            cout << "Error: " << e.what() << endl;
        }

    } while (choice != 8);

    for (auto item : library)
        delete item;

    return 0;
}
