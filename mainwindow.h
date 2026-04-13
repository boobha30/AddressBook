#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "database.h"

class QTableWidget;
class QPushButton;

/**
 * @brief The main application window.
 *
 * Displays a table of all contacts and provides toolbar buttons
 * for Add, Edit, and Delete operations.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void addContact();
    void editContact();
    void deleteContact();

private:
    /** Reload all contacts from the database into the table. */
    void refreshTable();

    Database      m_database;
    QTableWidget *m_table;
    QPushButton  *m_addButton;
    QPushButton  *m_editButton;
    QPushButton  *m_deleteButton;
};

#endif // MAINWINDOW_H
