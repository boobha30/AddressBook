#include "database.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QStandardPaths>
#include <QDir>
#include <QDebug>

Database::Database() {}

Database::~Database()
{
    if (m_db.isOpen())
        m_db.close();
}

bool Database::open()
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");

    // Store the database in a user-writable location
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataPath);
    QString dbPath = dataPath + "/addressbook.db";

    m_db.setDatabaseName(dbPath);

    if (!m_db.open()) {
        qCritical() << "Failed to open database:" << m_db.lastError().text();
        return false;
    }

    // Create the contacts table if it does not exist
    QSqlQuery query;
    bool ok = query.exec(
        "CREATE TABLE IF NOT EXISTS contacts ("
        "  id       INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  name     TEXT NOT NULL,"
        "  mobile   TEXT,"
        "  email    TEXT,"
        "  birthday TEXT"
        ")"
    );

    if (!ok) {
        qCritical() << "Failed to create table:" << query.lastError().text();
        return false;
    }

    qDebug() << "Database opened at" << dbPath;
    return true;
}

QList<Contact> Database::getAllContacts() const
{
    QList<Contact> contacts;
    QSqlQuery query("SELECT id, name, mobile, email, birthday FROM contacts ORDER BY name");

    while (query.next()) {
        Contact c;
        c.id       = query.value(0).toInt();
        c.name     = query.value(1).toString();
        c.mobile   = query.value(2).toString();
        c.email    = query.value(3).toString();
        c.birthday = query.value(4).toString();
        contacts.append(c);
    }

    return contacts;
}

bool Database::addContact(const Contact &contact)
{
    QSqlQuery query;
    query.prepare("INSERT INTO contacts (name, mobile, email, birthday) "
                  "VALUES (:name, :mobile, :email, :birthday)");
    query.bindValue(":name",     contact.name);
    query.bindValue(":mobile",   contact.mobile);
    query.bindValue(":email",    contact.email);
    query.bindValue(":birthday", contact.birthday);

    if (!query.exec()) {
        qWarning() << "addContact failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool Database::updateContact(const Contact &contact)
{
    QSqlQuery query;
    query.prepare("UPDATE contacts SET name=:name, mobile=:mobile, "
                  "email=:email, birthday=:birthday WHERE id=:id");
    query.bindValue(":name",     contact.name);
    query.bindValue(":mobile",   contact.mobile);
    query.bindValue(":email",    contact.email);
    query.bindValue(":birthday", contact.birthday);
    query.bindValue(":id",       contact.id);

    if (!query.exec()) {
        qWarning() << "updateContact failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool Database::deleteContact(int id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM contacts WHERE id=:id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qWarning() << "deleteContact failed:" << query.lastError().text();
        return false;
    }
    return true;
}
