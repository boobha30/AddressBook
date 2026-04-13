# Address Book — Qt/C++ Application

A simple address-book management application built with **Qt 5 / Qt 6** (Widgets + SQL) and a **qmake** build system. Contacts are persisted in a local **SQLite** database.

---

## Features

| Feature | Description |
|---------|-------------|
| **List contacts** | All stored contacts are displayed in a sortable table when the application starts. |
| **Add contact** | Opens a form dialog to enter Name, Mobile, Email, and Birthday. |
| **Edit contact** | Select a row and click *Edit* (or double-click the row) to modify an existing contact. |
| **Delete contact** | Select a row and click *Delete*; a confirmation dialog is shown before removal. |
| **Persistent storage** | Contacts are stored in an SQLite database under the user's application-data directory. |

---

## Contact Fields

Each contact record contains the following fields:

- **Name** — Full name of the contact (required).
- **Mobile** — Phone / mobile number.
- **Email address** — Email address.
- **Birthday** — Date of birth (displayed as `yyyy-MM-dd`; a calendar popup is provided).

---

## Prerequisites

Install the required packages on **Debian GNU/Linux** (or Ubuntu):

```bash
# Qt 5
sudo apt-get update
sudo apt-get install -y build-essential qt5-qmake qtbase5-dev libqt5sql5-sqlite

# — OR — Qt 6 (Debian 12+)
sudo apt-get install -y build-essential qmake6 qt6-base-dev libqt6sql6-sqlite
```

> **Note:** The project uses only `QtCore`, `QtWidgets`, and `QtSql` — no extra Qt modules are needed.

---

## Building from the Command Line

```bash
# Clone the repository
git clone https://github.com/<your-username>/AddressBook.git
cd AddressBook

# Generate the Makefile (use qmake or qmake6 depending on your Qt version)
qmake addressbook.pro
# or: qmake6 addressbook.pro

# Compile
make

# Run
./addressbook
```

A successful build produces the `addressbook` binary in the current directory.

---

## Project Structure

```
AddressBook/
├── addressbook.pro      # qmake project file
├── main.cpp             # Application entry point
├── mainwindow.h         # Main window declaration
├── mainwindow.cpp       # Main window implementation (table + buttons)
├── contactdialog.h      # Add / Edit dialog declaration
├── contactdialog.cpp    # Add / Edit dialog implementation
├── database.h           # Database helper & Contact struct
├── database.cpp         # SQLite CRUD operations
└── README.md            # This file
```

---

## How It Works

1. **Startup** — `main.cpp` creates a `QApplication`, sets the organisation and application name (used by `QStandardPaths` to determine the database path), and shows the `MainWindow`.
2. **Database** — `Database::open()` creates (or opens) an SQLite file at `~/.local/share/HiProIT/AddressBook/addressbook.db` (Linux). The `contacts` table is created automatically on first run.
3. **Main window** — A `QTableWidget` displays all contacts. Three push buttons (`Add`, `Edit`, `Delete`) sit below the table. Double-clicking a row also opens the edit dialog.
4. **Contact dialog** — A `QDialog` with a `QFormLayout` containing line-edits for Name, Mobile, and Email, plus a `QDateEdit` with a calendar popup for Birthday.

---

## Screenshots

*(Run the application to see the UI — a table of contacts with Add / Edit / Delete buttons.)*

---

## License

This project is released under the **MIT License**. See `LICENSE` for details.
