## University Transport Management System (C++)

A console-based **University Transport Management System** built in C++ demonstrating core Object-Oriented Programming (OOP) principles, dynamic memory management, templates, operator overloading, and flat-file persistence.

---

## Features

### Role-Based Access Control
* **User Registration & Authentication**: Supports separate account creation and login flows for **Students** and **Admins** (`users.txt`).
* **Default Admin Account**: Automatically seeds an initial admin account (`admin` / `admin123`) on first run if `users.txt` does not exist.

### Admin Portal
* **Fleet Management**: Add, edit (driver name & seating capacity), remove (with active-registration safety checks), and view **Buses** and **Vans**.
* **Route Management**: Create campus transport routes with start/end locations and distances (km), and assign vehicles to specific routes.
* **Application Processing**: Review student transport requests and approve or reject applications—automatically updating seat availability and student transport status.
* **Billing & Fine Management**: Apply overdue fines (Rs. 50/day) to approved registrations and mark bills as paid.
* **Reporting**: Generate total revenue reports (base fees vs. fines) and route-wise student usage summaries.

### Student Portal
* **Browse Routes**: View available routes, assigned vehicle types (Bus/Van), real-time seat availability, and monthly fees.
* **Apply for Transport**: Submit a transport registration request for an active route (prevents duplicate pending or approved registrations).
* **Registration & Billing Status**: View personal registration details alongside itemized bill breakdowns (base fee, late fines, total due, due date, and payment status).
* **Cancel Registration**: Cancel an existing application and automatically release the reserved seat if already approved.

---

## Object-Oriented Design & C++ Concepts

* **Inheritance & Polymorphism**:
  * `User` base class extended by `Student` and `Admin`.
  * `Vehicle` abstract/base class extended by `Bus` (default Rs. 3500/month) and `Van` (default Rs. 2500/month) with polymorphic `displayInfo()`, `getType()`, and `toFileLine()` methods.
* **Composition**: `Registration` encapsulates a `Bill` object to manage fee and fine calculations per application.
* **Operator Overloading**:
  * Stream insertion (`<<`) overloaded for `User`, `Vehicle`, `Route`, `Bill`, and `Registration`.
  * Equality (`==`) overloaded for `Student`, `Vehicle`, and `Registration`.
  * Compound assignment (`+=`) overloaded on `Bill` for fine adjustments.
  * Copy constructors and copy assignment operators (`=`) implemented across all classes.
* **Function Templates**: Generic utility templates (`calcTotal<T>` and `findMax<T>`) used in billing and financial reporting.
* **Dynamic Memory & File Persistence**: Uses dynamically allocated pointer arrays (`User**`, `Vehicle**`, `Route**`, `Registration**`) with full cleanup on exit, persisting state across pipe-delimited (`|`) text files (`users.txt`, `vehicles.txt`, `routes.txt`, `registrations.txt`).

---

## Project Structure

```text
├── CCCp.cpp            # Class method implementations, file I/O, and CLI menus
├── classes.h           # Class declarations, inheritance hierarchy, and templates
├── users.txt           # Auto-generated user records (students & admins)
├── vehicles.txt        # Auto-generated fleet records (buses & vans)
├── routes.txt          # Auto-generated route records
└── registrations.txt   # Auto-generated registration and billing records
