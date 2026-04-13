#ifndef DATABASE_H
#define DATABASE_H

#include <QString>
#include <QList>
#include <QSqlDatabase>

/**
 * @brief Represents a single contact entry in the address book.
 */
struct Contact {
    int id = -1;
    QString name;
    QString mobile;
    QString email;
    QString birthday; // Stored as "yyyy-MM-dd"
};

/**
 * @brief Manages the SQLite database for storing contacts.
 *
 * Provides CRUD operations: create, read, update, delete.
 * The database file is stored alongside the application binary
 * or in a user-writable location.
 */
class Database {
public:
    Database();
    ~Database();

    /** Open (or create) the SQLite database and ensure the contacts table exists. */
    bool open();

    /** Retrieve all contacts from the database, ordered by name. */
    QList<Contact> getAllContacts() const;

    /** Insert a new contact. Returns true on success. */
    bool addContact(const Contact &contact);

    /** Update an existing contact (matched by id). Returns true on success. */
    bool updateContact(const Contact &contact);

    /** Delete a contact by its id. Returns true on success. */
    bool deleteContact(int id);

private:
    QSqlDatabase m_db;
};

#endif // DATABASE_H
