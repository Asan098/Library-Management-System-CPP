#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

// किताब का स्ट्रक्चर
struct Book {
    string title;
    string author;
    int id;
};

// सभी किताबों को एक वेक्टर में स्टोर करेंगे
vector<Book> library;

// फाइल का नाम जिसमें डेटा सेव होगा
const string FILENAME = "library_data.txt";

// डेटा को फाइल में सेव करने का फंक्शन
void saveData() {
    ofstream outFile(FILENAME);
    if (outFile.is_open()) {
        for (const auto& book : library) {
            outFile << book.id << "," << book.title << "," << book.author << endl;
        }
        outFile.close();
    }
}

// फाइल से डेटा लोड करने का फंक्शन
void loadData() {
    ifstream inFile(FILENAME);
    if (inFile.is_open()) {
        library.clear();
        int id;
        string title, author, line;
        while (getline(inFile, line)) {
            // CSV फॉर्मेट से डेटा पार्स करना
            size_t pos1 = line.find(',');
            size_t pos2 = line.find(',', pos1 + 1);
            
            id = stoi(line.substr(0, pos1));
            title = line.substr(pos1 + 1, pos2 - pos1 - 1);
            author = line.substr(pos2 + 1);
            
            library.push_back({title, author, id});
        }
        inFile.close();
    }
}

// नई किताब जोड़ने का फंक्शन
void addBook() {
    Book newBook;
    cout << "Enter Book ID: ";
    cin >> newBook.id;
    cin.ignore(); // बफर क्लियर करने के लिए
    cout << "Enter Book Title: ";
    getline(cin, newBook.title);
    cout << "Enter Book Author: ";
    getline(cin, newBook.author);

    library.push_back(newBook);
    saveData(); // बदलाव को फाइल में सेव करें
    cout << "Book added successfully!" << endl;
}

// सभी किताबें दिखाने का फंक्शन
void displayBooks() {
    if (library.empty()) {
        cout << "Library is empty." << endl;
        return;
    }
    cout << "\n--- Library Books ---" << endl;
    for (const auto& book : library) {
        cout << "ID: " << book.id << "\tTitle: " << book.title << "\tAuthor: " << book.author << endl;
    }
    cout << "--------------------" << endl;
}

int main() {
    loadData(); // प्रोग्राम शुरू होने पर पुराना डेटा लोड करें
    int choice;

    do {
        cout << "\nLibrary Management System" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Display All Books" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                displayBooks();
                break;
            case 3:
                cout << "Exiting program." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 3);

    return 0;
}
