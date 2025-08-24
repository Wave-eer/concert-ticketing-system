#include <iostream>   // For basic input and output operations
#include <vector>     // For dynamic data storage using vectors
#include <string>     // For handling strings
#include <fstream>    // For file handling
#include <iomanip>    // For formatting output
#include <limits>     // For input validation

using namespace std;

// Structures to store information about concerts, customers, and tickets
struct Concert {
    int id;           // Unique ID for the concert
    string name;      // Name of the concert
    string date;      // Date of the concert (e.g., YYYY-MM-DD)
    string venue;     // Venue where the concert is held
};

struct Customer {
    int id;           // Unique ID for the customer
    string name;      // Name of the customer
    int age;          // Age of the customer
    string email;     // Email address of the customer
};

struct Ticket {
    int id;           // Unique ID for the ticket
    int concertId;    // ID of the concert associated with the ticket
    int customerId;   // ID of the customer who booked the ticket
};

// Vectors for dynamic storage of concerts, customers, and tickets
vector<Concert> concerts;   // List of concerts
vector<Customer> customers; // List of customers
vector<Ticket> tickets;     // List of tickets

// Function declarations
void loadConcerts();
void saveConcerts();
void loadCustomers();
void saveCustomers();
void loadTickets();
void saveTickets();
void adminMenu();
void customerMenu();
void addConcert();
void listConcerts();
void addCustomer();
void listCustomers();
void bookTicket();
void listTickets();

int main() {
    // Load data from files
    loadConcerts();
    loadCustomers();
    loadTickets();

    while (true) {
        // Display the main menu
        cout << "\n===========================================\n";
        cout << "   Welcome to the Online Ticketing System\n";
        cout << "===========================================\n";
        cout << "1. Admin Menu - Manage Concerts and Customers\n";
        cout << "2. Customer Menu - View Concerts and Book Tickets\n";
        cout << "3. Exit Program\n";
        cout << "===========================================\n";
        cout << "Enter your choice (1-3): ";
        
        int choice;
        cin >> choice;

        // Validate menu choice input
        if (cin.fail() || choice < 1 || choice > 3) {
            cin.clear(); // Clear input error flags
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
            cout << "Invalid choice! Please enter a valid option.\n";
            continue;
        }

        switch (choice) {
            case 1:
                adminMenu();
                break;
            case 2:
                customerMenu();
                break;
            case 3:
                // Confirm before exiting
                char confirm;
                cout << "Are you sure you want to exit? (y/n): ";
                cin >> confirm;
                if (tolower(confirm) == 'y') {
                    saveConcerts();
                    saveCustomers();
                    saveTickets();
                    cout << "Thank you for using the system. Goodbye!\n";
                    return 0;
                }
                break;
        }
    }
}

// Admin Menu - Allows admin to manage concerts and customers
void adminMenu() {
    while (true) {
        // Display admin menu options
        cout << "\n-----------------------------------\n";
        cout << "         Admin Menu\n";
        cout << "-----------------------------------\n";
        cout << "1. Add a New Concert\n";
        cout << "2. View All Concerts\n";
        cout << "3. Add a New Customer\n";
        cout << "4. View All Customers\n";
        cout << "5. Return to Main Menu\n";
        cout << "-----------------------------------\n";
        cout << "Enter your choice (1-5): ";

        int choice;
        cin >> choice;

        // Validate admin menu choice input
        if (cin.fail() || choice < 1 || choice > 5) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice! Please enter a valid option.\n";
            continue;
        }

        switch (choice) {
            case 1:
                addConcert();
                break;
            case 2:
                listConcerts();
                break;
            case 3:
                addCustomer();
                break;
            case 4:
                listCustomers();
                break;
            case 5:
                return; // Return to main menu
        }
    }
}

// Customer Menu - Allows customers to view concerts and book tickets
void customerMenu() {
    while (true) {
        // Display customer menu options
        cout << "\n-----------------------------------\n";
        cout << "       Customer Menu\n";
        cout << "-----------------------------------\n";
        cout << "1. View All Concerts\n";
        cout << "2. Book a Ticket\n";
        cout << "3. View Booked Tickets\n";
        cout << "4. Return to Main Menu\n";
        cout << "-----------------------------------\n";
        cout << "Enter your choice (1-4): ";

        int choice;
        cin >> choice;

        // Validate customer menu choice input
        if (cin.fail() || choice < 1 || choice > 4) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice! Please enter a valid option.\n";
            continue;
        }

        switch (choice) {
            case 1:
                listConcerts();
                break;
            case 2:
                bookTicket();
                break;
            case 3:
                listTickets();
                break;
            case 4:
                return; // Return to main menu
        }
    }
}

// Add a new concert
void addConcert() {
    Concert c;
    cout << "Enter Concert ID: ";
    cin >> c.id;
    cin.ignore();
    cout << "Enter Concert Name: ";
    getline(cin, c.name);
    cout << "Enter Concert Date (YYYY-MM-DD): ";
    getline(cin, c.date);
    cout << "Enter Concert Venue: ";
    getline(cin, c.venue);

    concerts.push_back(c); // Add concert to the vector
    saveConcerts();        // Save updated data
    cout << "Concert added successfully.\n";
}

// List all concerts
void listConcerts() {
    if (concerts.empty()) {
        cout << "No concerts available.\n";
        return;
    }

    cout << "\nList of Concerts\n";
    cout << "---------------------------------------\n";
    cout << "ID   Name               Date       Venue\n";
    cout << "---------------------------------------\n";

    for (const auto& c : concerts) {
        cout << setw(4) << c.id << "  "
             << setw(18) << c.name << "  "
             << setw(10) << c.date << "  "
             << c.venue << endl;
    }
}

// Add a new customer
void addCustomer() {
    Customer c;
    cout << "Enter Customer ID: ";
    cin >> c.id;
    cin.ignore();
    cout << "Enter Customer Name: ";
    getline(cin, c.name);
    cout << "Enter Customer Age: ";
    cin >> c.age;

    // Validate age (must be 21 or older)
    if (c.age < 21) {
        cout << "Customer must be at least 21 years old to attend a concert.\n";
        return;
    }

    cin.ignore();
    cout << "Enter Customer Email: ";
    getline(cin, c.email);

    customers.push_back(c); // Add customer to the vector
    saveCustomers();        // Save updated data
    cout << "Customer added successfully.\n";
}

// List all customers
void listCustomers() {
    if (customers.empty()) {
        cout << "No customers available.\n";
        return;
    }

    cout << "\nList of Customers\n";
    cout << "-------------------------------------------\n";
    cout << "ID   Name               Age   Email\n";
    cout << "-------------------------------------------\n";

    for (const auto& c : customers) {
        cout << setw(4) << c.id << "  "
             << setw(18) << c.name << "  "
             << setw(3) << c.age << "  "
             << c.email << endl;
    }
}

// Book a ticket
void bookTicket() {
    Ticket t;
    cout << "Enter Ticket ID: ";
    cin >> t.id;
    cout << "Enter Concert ID: ";
    cin >> t.concertId;
    cout << "Enter Customer ID: ";
    cin >> t.customerId;

    // Validate that the customer is at least 21 years old
    for (const auto& c : customers) {
        if (c.id == t.customerId) {
            if (c.age < 21) {
                cout << "Customer is underage and cannot book a ticket.\n";
                return;
            }
        }
    }

    tickets.push_back(t); // Add ticket to the vector
    saveTickets();        // Save updated data
    cout << "Ticket booked successfully.\n";
}

// List all tickets
void listTickets() {
    if (tickets.empty()) {
        cout << "No tickets booked.\n";
        return;
    }

    cout << "\nList of Tickets\n";
    cout << "-------------------------------------------\n";
    cout << "Ticket ID   Concert ID   Customer ID\n";
    cout << "-------------------------------------------\n";

    for (const auto& t : tickets) {
        cout << setw(9) << t.id << "  "
             << setw(11) << t.concertId << "  "
             << t.customerId << endl;
    }
}

// Load concerts from file
void loadConcerts() {
    ifstream file("concerts.txt");
    if (!file) return;

    Concert c;
    while (file >> c.id) {
        file.ignore();
        getline(file, c.name, '|');
        getline(file, c.date, '|');
        getline(file, c.venue);
        concerts.push_back(c);
    }
}

// Save concerts to file
void saveConcerts() {
    ofstream file("concerts.txt");
    for (const auto& c : concerts) {
        file << c.id << "|" << c.name << "|"
             << c.date << "|" << c.venue << endl;
    }
}

// Load customers from file
void loadCustomers() {
    ifstream file("customers.txt");
    if (!file) return;

    Customer c;
    while (file >> c.id) {
        file.ignore();
        getline(file, c.name, '|');
        file >> c.age;
        file.ignore();
        getline(file, c.email);
        customers.push_back(c);
    }
}

// Save customers to file
void saveCustomers() {
    ofstream file("customers.txt");
    for (const auto& c : customers) {
        file << c.id << "|" << c.name << "|" << c.age << "|" << c.email << endl;
    }
}

// Load tickets from file
void loadTickets() {
    ifstream file("tickets.txt");
    if (!file) return;

    Ticket t;
    while (file >> t.id >> t.concertId >> t.customerId) {
        tickets.push_back(t);
    }
}

// Save tickets to file
void saveTickets() {
    ofstream file("tickets.txt");
    for (const auto& t : tickets) {
        file << t.id << " " << t.concertId << " " << t.customerId << endl;
    }
}