# Online Ticket Management System

## Project Overview
The Online Ticket Management System is a console-based application designed to manage concert tickets efficiently. It allows administrators to manage concerts and customer records while enabling customers to view concerts and book tickets. The program is built using C++ and stores data persistently using text files.

---

## Features

### Admin Features
- Add new concerts with details like ID, name, date, and venue.
- View the list of all concerts.
- Add new customers, including age validation (must be 21 or older).
- View the list of all registered customers.

### Customer Features
- View the list of available concerts.
- Book tickets by providing the concert and customer IDs.
- View all booked tickets.

---

## Folder Structure

```
Online_Ticket_System/
├── main.cpp        # Source code
├── concerts.txt    # Stores concert data
├── customers.txt   # Stores customer data
├── tickets.txt     # Stores ticket booking data
```

---

## Setup Instructions

### Requirements
- A C++ compiler supporting C++11 or newer.
- Dev-C++ or any IDE configured to compile C++ code.

### Compilation
1. Open the source file `main.cpp` in your IDE.
2. Ensure your compiler settings include `-std=c++11` or later.
3. Compile and run the program.

Alternatively, use the command line:
```bash
g++ -o OnlineTicketSystem main.cpp -std=c++11
./OnlineTicketSystem
```

---

## File Formats

### `concerts.txt`
Stores concert details in the following format:
```
<id>|<name>|<date>|<venue>
```
Example:
```
1|Coldplay|2025-01-20|Addis Ababa Stadium
2|Taylor Swift|2025-02-10|National Arena
```

### `customers.txt`
Stores customer details in the following format:
```
<id>|<name>|<age>|<email>
```
Example:
```
101|John Doe|25|john@example.com
102|Jane Smith|30|jane@example.com
```

### `tickets.txt`
Stores ticket details in the following format:
```
<ticket_id> <concert_id> <customer_id>
```
Example:
```
1 1 101
2 2 102
```

---

## Usage Guide

### Main Menu
1. Admin Menu - Access administrative features.
2. Customer Menu - View concerts and book tickets.
3. Exit Program - Save changes and exit the application.

### Admin Menu Options
- Add a new concert by entering its details.
- View all concerts listed in the system.
- Add a customer after validating their age.
- View all customers in the system.

### Customer Menu Options
- View all available concerts.
- Book a ticket by providing a valid concert ID and customer ID.
- View all booked tickets.

---

## Notes
- The program validates customer age before allowing registration (minimum 21 years).
- Ensure data files (`concerts.txt`, `customers.txt`, `tickets.txt`) exist in the same directory as the executable. If missing, the program will create empty files.
- Input validation is implemented to handle incorrect or invalid entries.

---

## Future Enhancements
- Add login authentication for admins and customers.
- Implement graphical user interface (GUI).
- Add features for ticket cancellations and concert updates.

---

Thank you for using the Online Ticket Management System!

