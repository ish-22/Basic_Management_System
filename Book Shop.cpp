#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>

using namespace std;

class Book {
public:
    string title;
    string author;
    int quantity;
    double price;
    double discount;
    int publishYear;

    Book(string t, string a, int q, double p, double d, int year)
        : title(t), author(a), quantity(q), price(p), discount(d), publishYear(year) {}
};

class Order {
public:
    vector<Book> books;
    double totalAmount;

    Order() : totalAmount(0.0) {}
};

class User {
public:
    string username;
    string password;

    User(string u, string p) : username(u), password(p) {}

    bool isValidCredentials(string enteredUsername, string enteredPassword) {
        return (enteredUsername == username && enteredPassword == password);
    }
};

bool loginUser(User& user) {
    string enteredUsername, enteredPassword;

    cout << "Enter username: ";
    cin >> enteredUsername;

    cout << "Enter password: ";
    cin >> enteredPassword;

    return user.isValidCredentials(enteredUsername, enteredPassword);
}

void addBook(vector<Book>& library) {
    char addAnother;

    do {
        string title, author;
        int quantity, publishYear;
        double price, discount;

        cout << "Enter book title: ";
        cin.ignore();
        getline(cin, title);

        cout << "Enter author: ";
        getline(cin, author);
        while (any_of(author.begin(), author.end(), ::isdigit)) {
            cout << "Invalid input! Author name cannot contain numbers. Enter author: ";
            getline(cin, author);
        }

        cout << "Enter quantity: ";
        while (!(cin >> quantity)) {
            cout << "Invalid input! Please enter a valid quantity: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Enter price: Rs.";
        while (!(cin >> price)) {
            cout << "Invalid input! Please enter a valid price: Rs.";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Enter discount percentage: ";
        cin >> discount;

        cout << "Enter publish year: ";
        while (!(cin >> publishYear)) {
            cout << "Invalid input! Please enter a valid publish year: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        library.push_back(Book(title, author, quantity, price, discount, publishYear));

        cout << "Book added successfully!" << endl;

        cout << "Do you want to add another book? (y/n): ";
        cin >> addAnother;

    } while (addAnother == 'y' || addAnother == 'Y');
}

void viewBooks(const vector<Book>& library) {
    cout << "Books in the library:\n";
    for (const auto& book : library) {
        cout << "Title: " << book.title << ", Author: " << book.author
            << ", Quantity: " << book.quantity << ", Price: Rs." << book.price
            << ", Discount: " << book.discount << "%, Publish Year: " << book.publishYear << endl;
    }
}

void searchBook(const vector<Book>& library) {
    string searchTitle;
    cout << "Enter the title of the book to search: ";
    cin.ignore();
    getline(cin, searchTitle);

    bool found = false;
    for (const auto& book : library) {
        if (book.title == searchTitle) {
            cout << "Book found:\n";
            cout << "Title: " << book.title << ", Author: " << book.author
                << ", Quantity: " << book.quantity << ", Price: Rs." << book.price
                << ", Discount: " << book.discount << "%, Publish Year: " << book.publishYear << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Book not found." << endl;
    }
}

void addOrder(vector<Book>& library, vector<Order>& orders) {
    Order order;

    char addAnother;
    do {
        string searchTitle;
        cout << "Enter the title of the book to add to the order: ";
        cin.ignore();
        getline(cin, searchTitle);

        bool found = false;
        for (const auto& book : library) {
            if (book.title == searchTitle) {
                order.books.push_back(book);
                order.totalAmount += (book.price * book.quantity * (1.0 - book.discount / 100.0));
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Book not found." << endl;
        }

        cout << "Do you want to add another book to the order? (y/n): ";
        cin >> addAnother;

    } while (addAnother == 'y' || addAnother == 'Y');

    orders.push_back(order);

    cout << "Order added successfully!" << endl;
}

void viewOrders(const vector<Order>& orders) {
    cout << "Orders:\n";
    for (size_t i = 0; i < orders.size(); ++i) {
        cout << "Order " << (i + 1) << " - Total Amount: Rs." << orders[i].totalAmount << endl;
    }
}

void prepareQuotation(const Order& order) {
    cout << "Quotation for the Order:\n";
    cout << "------------------------------------------------\n";
    for (const auto& book : order.books) {
        cout << "Title: " << book.title << ", Quantity: " << book.quantity
            << ", Price: Rs." << book.price << ", Discount: " << book.discount << "%\n";
    }
    cout << "------------------------------------------------\n";
    cout << "Total Amount (Undiscounted): Rs." << order.totalAmount << endl;

    double discountPercentage;
    cout << "Enter discount percentage for the entire order: ";
    cin >> discountPercentage;

    double discountedAmount = order.totalAmount * (1.0 - discountPercentage / 100.0);
    cout << "Total Amount (Discounted): Rs." << discountedAmount << endl;
}

int main() {
    User sampleUser("Ishan", "1234");
    bool loginSuccess = false;

    do {
        if (loginUser(sampleUser)) {
            cout << "Login successful!" << endl;
            loginSuccess = true;
        }
        else {
            cout << "Invalid credentials. Login failed." << endl;

            char tryAgain;
            cout << "Do you want to try again? (y/n): ";
            cin >> tryAgain;

            if (tryAgain != 'y' && tryAgain != 'Y') {
                cout << "Exiting the program. Goodbye!\n";
                return 0;
            }
        }
    } while (!loginSuccess);

    vector<Book> library;
    vector<Order> orders;

    int choice;
    do {
        cout << "\nMain Menu:\n";
        cout << "1. Book Management\n";
        cout << "2. Order Management\n";
        cout << "3. Log Out\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            int bookChoice;
            do {
                cout << "\nBook Management Menu:\n";
                cout << "1. Add Book\n";
                cout << "2. View Books\n";
                cout << "3. Search Book\n";
                cout << "4. Back to Main Menu\n";
                cout << "Enter your choice: ";
                cin >> bookChoice;

                switch (bookChoice) {
                case 1:
                    addBook(library);
                    break;
                case 2:
                    viewBooks(library);
                    break;
                case 3:
                    searchBook(library);
                    break;
                case 4:
                    cout << "Returning to the Main Menu.\n";
                    break;
                default:
                    cout << "Invalid choice. Please try again.\n";
                }
            } while (bookChoice != 4);
            break;

        case 2:
            int orderChoice;
            do {
                cout << "\nOrder Management Menu:\n";
                cout << "1. Add Order\n";
                cout << "2. View Orders\n";
                cout << "3. Prepare Quotation\n";
                cout << "4. Back to Main Menu\n";
                cout << "Enter your choice: ";
                cin >> orderChoice;

                switch (orderChoice) {
                case 1:
                    addOrder(library, orders);
                    break;
                case 2:
                    viewOrders(orders);
                    break;
                case 3:
                    int orderIndex;
                    cout << "Enter the order number to prepare a quotation: ";
                    cin >> orderIndex;
                    if (orderIndex >= 1 && orderIndex <= static_cast<int>(orders.size())) {
                        prepareQuotation(orders[orderIndex - 1]);
                    }
                    else {
                        cout << "Invalid order number.\n";
                    }
                    break;
                case 4:
                    cout << "Returning to the Main Menu.\n";
                    break;
                default:
                    cout << "Invalid choice. Please try again.\n";
                }
            } while (orderChoice != 4);
            break;

        case 3:
            cout << "Logging out. Goodbye!\n";
            break;

        case 4:
            cout << "Exiting the program. Goodbye!\n";
            break;

        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);

    return 0;
}