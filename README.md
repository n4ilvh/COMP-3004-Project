# COMP 3004 – DragonEndPOS

## Deliverable 2 – Vertical Prototype

DragonEndPOS is a café point-of-sale and online ordering system developed using C++, Qt Widgets and SQLite. The system supports customers, kitchen staff, cashiers, managers and system administrators through role-specific interfaces.

## 1. System Requirements

- COMP 3004 course virtual machine or OpenStack
- Ubuntu Linux
- Qt Creator 6.0.2
- C++17
- qmake
- Qt Widgets
- Qt SQL with SQLite support

All required libraries are provided in the course VM. No additional installations or configuration changes are required.

## 2. Installation, Build and Launch

1. Extract `team_1_D2.zip`.
2. Open Qt Creator on the course VM.
3. Select File → Open File or Project.
4. Open `COMP3000Project.pro` from the extracted project folder.
5. Select the existing desktop kit if prompted.
6. Click Configure Project if prompted.
7. Select Build → Build Project, or press Ctrl+B.
8. Click Run, or press Ctrl+R.

The DragonEndPOS identification screen will appear when the application launches successfully.

## 3. Database Setup – Option A

The application uses Option A (automatic database copying).

The pre-populated SQLite database, `dragonEndPOS.sqlite3`, is included in the source directory alongside the `.pro` file.

The project configuration contains a qmake rule that automatically copies the database into the build directory if it does not already exist.

No manual database copying, server configuration or database installation is required.

The database stores user information, menu items, ingredients, orders, order histories, loyalty points, account credit balances and information required to reconstruct the kitchen order queue.

Changes are retained between application executions. The database is not overwritten during subsequent builds if it already exists in the build directory.

## 4. Default User Identification

The application uses user identification rather than password-based authentication. Users can enter either their username or their corresponding loyalty number or staff ID.

No passwords are required.

| Name | Role | Username | Loyalty Number / Staff ID |
|---|---|---|---|
| Alice Archer | Customer | aarcher | LP-100001 |
| Bruno Brightblade | Customer | bbrightblade | LP-100002 |
| Cora Wells | Customer | cwells | LP-100003 |
| Dmitri Stone | Customer | dstone | LP-100004 |
| Elena Frost | Customer | efrost | LP-100005 |
| Timmy Tortoise | Kitchen | ttortoise | K-001 |
| Kira Kettle | Kitchen | kkettle | K-002 |
| Harold Hare | Cashier | hhare | C-001 |
| Rosa Rapid | Cashier | rrapid | C-002 |
| Magnus Moss | Manager | mmoss | M-001 |
| Sage Sysop | Administrator | ssysop | A-001 |

After identification, the application displays the appropriate interface for the user's role. Users can exit their current session and return to the identification screen.

## 5. Implemented Features

### General
- User identification using SQLite
- Role-based navigation
- Session clearing

### Customer
- View café menu
- Place an online order
- Apply loyalty points and account credit
- View customer dashboard
- View current order and order history
- Update contact information
- Cancel an online order
- Process cancellation refunds and loyalty point adjustments

### Kitchen Staff
- View order queue
- View order details
- Complete orders
- Award earned loyalty points

### Cashier
- View orders ready for pickup
- Mark completed orders as picked up
- Record pickup date and time

### Manager
- View menu items by category
- View ingredients and required quantities
- Change menu item prices

### System Administrator
- View user name and role
- Exit the current session

## 6. Order Lifecycle

Orders follow the following lifecycle:

In Progress → Completed → Picked Up

Customers may cancel eligible orders in the In Progress or Completed state.

Picked Up and Cancelled orders are retained in the customer's order history. Customers may have only one current order at a time.

Order status changes and relevant account balance updates are stored in SQLite.

## 7. Project Structure

- `COMP3000Project.pro` – Qt project configuration and automatic database copying
- `dragonEndPOS.sqlite3` – Pre-populated SQLite database
- `main.cpp` – Application entry point
- `mainwindow.cpp/.h` – Main window and role-based navigation
- `database.cpp/.h` – SQLite connection management
- `defaultdata.cpp/.h` – Loading persistent application data
- `userdao.cpp/.h` – User data access
- `orderdao.cpp/.h` – Order data access
- Remaining `.cpp`, `.h` and `.ui` files – Domain classes, feature controllers and graphical interfaces
- `README.md` – Installation and usage instructions
- `team_1_D2.pdf` – System decomposition diagrams and written explanation

## 8. Unimplemented or Partially Implemented Requirements

All 12 required D2 features have corresponding source-code implementations.

Full end-to-end testing and verification on the course VM must be completed before submission. Any outstanding issues identified during testing should be documented in this section.

The following functionality is intentionally excluded from the D2 prototype, as specified in the deliverable requirements:

- Password-based authentication
- External payment processing
- In-person ordering
- Inventory tracking and ingredient deduction
- Sold-out item management
- Administrator management features
- Reports and audit trails
- Automatic session timeout
- AODA accessibility compliance

## 9. Data Persistence

The application uses SQLite to preserve system data between sessions. Closing and reopening the application does not reset the database.

To restore the original default data for development testing, close the application, remove the runtime database from the build directory and rebuild the project. The original database from the source directory will be copied automatically.

This reset is optional and is not required for normal installation or operation.
