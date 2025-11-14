#include <iostream>
#include <string>
using namespace std;

struct Book {
    string title;
    string author;
    bool isAvailable;
};

// Predefined array of books
Book books[100] = {
    {"The Great Gatsby", "F. Scott Fitzgerald", true},
    {"To Kill a Mockingbird", "Harper Lee", false},
    {"1984", "George Orwell", true},
    {"Read People like a Book", "Patrick King", false},
    {"Charlotte's Web", "E.B. White", true},
    {"Little Women", "Louisa May Alcott", false},
    {"A Game of Thrones", "George R. R. Martin", false},
    {"The Psychology of Money", "Morgan Housel", true},
    {"Pride and Prejudice", "Jane Austen", true},
    {"Wuthering Heights", "Emily Bronte", true},
    {"Madame Bovary", "Gustave Flaubert", false},
    {"Romeo and Juliet", "William Shakespeare", true},
    {"Physics", "Henry Fielding", false},
    {"The Hired Girl", "Laura Amy Schlitz", true},
    {"Peanuts Treasury", "Charles M. Schulz", false}
};
int bookCount = 15;

void menu();
void displayBooks();
void addBooks();
void deleteBooks();
void searchBooks();
void sortBooksByTitle();
void sortBooksByAuthor();

int main() {
    int userChoice;
    do {
        menu();
        cin >> userChoice;
        cin.ignore(); // Clear any leftover newline in the input buffer
        switch (userChoice) {
        case 1:
            displayBooks();
            break;
        case 2:
            addBooks();
            break;
        case 3:
            deleteBooks();
            break;
        case 4:
            searchBooks();
            break;
        case 5:
            sortBooksByTitle();
            break;
        case 6:
            sortBooksByAuthor();
            break;
        case 7:
            cout << "Exiting the program. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (userChoice != 7);

    return 0;
}

void menu() {
    cout << "\nWelcome to the Library Management System!\n";
    cout << "Choose an option below:\n";
    cout << "1. Display all books\n";
    cout << "2. Add a book\n";
    cout << "3. Delete a book\n";
    cout << "4. Search for a book\n";
    cout << "5. Display books sorted by title\n";
    cout << "6. Display books sorted by author\n";
    cout << "7. Exit\n";
    cout << "Enter your choice: ";
}

void displayBooks() {
    cout << "\nList of books:\n";
    for (int i = 0; i < bookCount; i++) {
        cout << i + 1 << ". " << books[i].title << " by " << books[i].author
            << (books[i].isAvailable ? " (Available)" : " (Borrowed)") << "\n";
    }
}

void addBooks() {
    if (bookCount >= 100) {
        cout << "Book list is full! Cannot add more books.\n";
        return;
    }

    Book newBook;
    cout << "Enter the title of the book: ";
    getline(cin, newBook.title);
    cout << "Enter the author of the book: ";
    getline(cin, newBook.author);
    newBook.isAvailable = true;

    books[bookCount++] = newBook;
    cout << "Book added successfully!\n";
}

void deleteBooks() {
    int index;
    cout << "Enter the number of the book to delete (1 to " << bookCount << "): ";
    cin >> index;

    if (index < 1 || index > bookCount) {
        cout << "Invalid book number.\n";
        return;
    }

    for (int i = index - 1; i < bookCount - 1; i++) {
        books[i] = books[i + 1];
    }
    bookCount--;
    cout << "Book deleted successfully!\n";
}

void searchBooks() {
    string searchTerm;
    cout << "Enter the title or author to search for: ";
    cin.ignore(); // Clear any leftover newline in the input buffer
    getline(cin, searchTerm);

    cout << "\nSearch results:\n";
    bool found = false;
    for (int i = 0; i < bookCount; i++) {
        if (books[i].title.find(searchTerm) != string::npos ||
            books[i].author.find(searchTerm) != string::npos) {
            cout << i + 1 << ". " << books[i].title << " by " << books[i].author
                << (books[i].isAvailable ? " (Available)" : " (Borrowed)") << "\n";
            found = true;
        }
    }

    if (!found) {
        cout << "No books found matching the search term.\n";
    }
}

void sortBooksByTitle() {
    for (int i = 0; i < bookCount - 1; i++) {
        for (int j = 0; j < bookCount - i - 1; j++) {
            if (books[j].title > books[j + 1].title) {
                Book temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }
    cout << "\nBooks sorted by title.\n";
    displayBooks();
}

void sortBooksByAuthor() {
    for (int i = 0; i < bookCount - 1; i++) {
        for (int j = 0; j < bookCount - i - 1; j++) {
            if (books[j].author > books[j + 1].author) {
                Book temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }
    cout << "\nBooks sorted by author.\n";
    displayBooks();
}
