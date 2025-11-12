# include <iostream>
# include <vector>
# include <string>
# include <fstream>
# include <sstream>
# include <algorithm>

// We use & for variables if we want to make a reference and modify it directly 
// We don't use an & if we just want to make our own isolated copy
// We use const and & if we want to reference the variable directly and can only read (it's kept constant)

// cin >> variable: reads a single word or number (stops at space/newline), leaves a buffer
// getline: reads the entire line (spaces included) until you hit Enter
// We use cin.ignore: ignore the leftover characters (often \n) usually used after cin >> variable
// Use this when mixing cin >> variable with getline(cin, somethingElse)
// Don't have to use this when using multiple cin or getline

struct Book {
    int id;
    std::string title;
    std::string author;
    int year;
    bool isBorrowed = false;
};

// Function to add a book which can be a vector of one or more books
void addBook(std::vector<Book>& library) {
    Book b;
    std::cout << "Enter ID: ";
    std::cin >> b.id;
    std::cin.ignore(); // flush a newline

    std::cout << "Enter title: ";
    getline(std::cin, b.title);

    std::cout << "Enter author: ";
    getline(std::cin, b.author);

    std::cout << "Enter publication year: ";
    std::cin >> b.year;
    
    library.push_back(b);
    std::cout << "Book added successfully!\n";
}

// function to return all the books which needs a parameter of a vector of books
void listBooks(const std::vector<Book>& library) {
    std::cout << "\n--- Book List in the library ---\n";
    for (auto& b : library) {
        std::cout << "[" << b.id << "] " << b.title << " by " << b.author << " (" << b.year << ") " << (b.isBorrowed ? "[Borrowed]" : "") << "\n";
    }
}

void searchBook(std::vector<Book>& library, std::string& keyword) {
    bool found = false;

    for (auto& b : library) {
        if (b.title.find(keyword) != std::string::npos) {
            std::cout << "[" << b.id << "] " << b.title << " by " << b.author << " (" << b.year << ") " << (b.isBorrowed ? "[Borrowed]" : "") << "\n";
            found = true;
        }
    }
    if (!found) std::cout << "No book found with that title.\n";
}   

void removeBook(std::vector<Book> library, int id) {
    // remove_if part of the algorithm library
    // remove_if(being, end, condition)
    // this method takes the books that fulfill the condition in the library
    auto it = std::remove_if(library.begin(), library.end(), [id](Book& b){ return b.id == id; });

    if (it != library.end()) {
        library.erase(it, library.end());
        std::cout << "Book removed successfully.\n";
    } else {
        std::cout << "Book not found.\n";
    }
}

// void borrow return Book () {

// }

void saveToFile(std::vector<Book>& library, const std::string& filename){
    // Use ofstream to create and write to files
    std::ofstream file(filename);
    // Saving every book and its attributes to the file
    for (auto& b : library) {
        file << b.id << "," << b.title << "," << b.author << "," << b.year << "," << b.isBorrowed << "\n";
    }
    std::cout << "Library saved to " << filename << "\n";
}

void loadFromFile(std::vector<Book>& library, const std::string& filename) {
    // Use ifstream to read files
    std::ifstream file(filename);

    // If the file doesn't exist return null, edge case
    if (!file) return;
    // We clear the library to make room for the loaded file's books
    library.clear();
    
    Book b;
    std::string line;
    while (getline(file, line)) {
        // Turn the read line into a string
        std::stringstream ss(line);
        // We will then split the string
        // field is a temp string variable that stores one piece of the line at a time
        std::string field;
        // reads from the stream ss, stores characters into field and stop when you reach ','
        getline(ss, field, ','); b.id = stoi(field);
        getline(ss, b.title, ',');
        getline(ss, b.author, ',');
        getline(ss, field, ','); b.year = stoi(field);
        getline(ss, field, ','); b.isBorrowed = stoi(field);
        library.push_back(b);
    }
    std::cout << "Loaded " << library.size() << " books from file.\n";
}


int main() {
    std::vector<Book> library;
    loadFromFile(library, "library.txt");

    int choice;
    while (true) {
        std::cout << "\n1. Add Book 2. List 3. Search 4. Remove 5. Save 0. Exit \n";
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 1) addBook(library);
        else if (choice == 2) listBooks(library);
        else if (choice == 3) {
            std::string keyword;
            std::cout << "Enter title keyword: ";
            getline(std::cin, keyword);
            searchBook(library, keyword);
        }
        else if (choice == 4) {
            int id;
            std::cout << "Enter ID: ";
            std::cin >> id;
            removeBook(library, id);
        }
        else if (choice == 5) saveToFile(library, "library.txt");
        else if (choice == 0) break;
    }
}