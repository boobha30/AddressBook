#include "mainwindow.h"
#include "contactdialog.h"

#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QToolBar>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(tr("Address Book"));
    resize(750, 500);

    // --- Open database ---
    if (!m_database.open()) {
        QMessageBox::critical(this, tr("Database Error"),
                              tr("Could not open the contacts database."));
    }

    // --- Central widget ---
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    // --- Table ---
    m_table = new QTableWidget(0, 4, this);
    m_table->setHorizontalHeaderLabels({tr("Name"), tr("Mobile"),
                                        tr("Email"), tr("Birthday")});
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);

    // --- Buttons ---
    m_addButton    = new QPushButton(tr("&Add"),    this);
    m_editButton   = new QPushButton(tr("&Edit"),   this);
    m_deleteButton = new QPushButton(tr("&Delete"), this);

    connect(m_addButton,    &QPushButton::clicked, this, &MainWindow::addContact);
    connect(m_editButton,   &QPushButton::clicked, this, &MainWindow::editContact);
    connect(m_deleteButton, &QPushButton::clicked, this, &MainWindow::deleteContact);

    // Also allow double-click to edit
    connect(m_table, &QTableWidget::cellDoubleClicked,
            this, &MainWindow::editContact);

    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(m_addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addStretch();

    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->addWidget(m_table);
    mainLayout->addLayout(buttonLayout);

    // --- Status bar ---
    statusBar()->showMessage(tr("Ready"));

    // --- Initial data load ---
    refreshTable();
}

MainWindow::~MainWindow() {}

// ---------------------------------------------------------------------------
// Slots
// ---------------------------------------------------------------------------

void MainWindow::addContact()
{
    ContactDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        Contact c = dlg.getContact();
        if (c.name.isEmpty()) {
            QMessageBox::warning(this, tr("Validation"),
                                 tr("Name cannot be empty."));
            return;
        }
        if (m_database.addContact(c)) {
            refreshTable();
            statusBar()->showMessage(tr("Contact added."), 3000);
        }
    }
}

void MainWindow::editContact()
{
    int row = m_table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, tr("Edit"),
                                 tr("Please select a contact to edit."));
        return;
    }

    // Retrieve id stored in the first column's UserRole
    int id = m_table->item(row, 0)->data(Qt::UserRole).toInt();

    // Build a Contact from the current row
    Contact existing;
    existing.id       = id;
    existing.name     = m_table->item(row, 0)->text();
    existing.mobile   = m_table->item(row, 1)->text();
    existing.email    = m_table->item(row, 2)->text();
    existing.birthday = m_table->item(row, 3)->text();

    ContactDialog dlg(this, existing);
    if (dlg.exec() == QDialog::Accepted) {
        Contact c = dlg.getContact();
        if (c.name.isEmpty()) {
            QMessageBox::warning(this, tr("Validation"),
                                 tr("Name cannot be empty."));
            return;
        }
        if (m_database.updateContact(c)) {
            refreshTable();
            statusBar()->showMessage(tr("Contact updated."), 3000);
        }
    }
}

void MainWindow::deleteContact()
{
    int row = m_table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, tr("Delete"),
                                 tr("Please select a contact to delete."));
        return;
    }

    QString name = m_table->item(row, 0)->text();
    int id = m_table->item(row, 0)->data(Qt::UserRole).toInt();

    int ret = QMessageBox::question(
        this, tr("Confirm Delete"),
        tr("Are you sure you want to delete \"%1\"?").arg(name),
        QMessageBox::Yes | QMessageBox::No);

    if (ret == QMessageBox::Yes) {
        if (m_database.deleteContact(id)) {
            refreshTable();
            statusBar()->showMessage(tr("Contact deleted."), 3000);
        }
    }
}

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

void MainWindow::refreshTable()
{
    QList<Contact> contacts = m_database.getAllContacts();

    m_table->setRowCount(0);
    m_table->setRowCount(contacts.size());

    for (int i = 0; i < contacts.size(); ++i) {
        const Contact &c = contacts[i];

        QTableWidgetItem *nameItem = new QTableWidgetItem(c.name);
        nameItem->setData(Qt::UserRole, c.id);  // store id for later lookup

        m_table->setItem(i, 0, nameItem);
        m_table->setItem(i, 1, new QTableWidgetItem(c.mobile));
        m_table->setItem(i, 2, new QTableWidgetItem(c.email));
        m_table->setItem(i, 3, new QTableWidgetItem(c.birthday));
    }

    statusBar()->showMessage(
        tr("%n contact(s) loaded.", "", contacts.size()), 3000);
}
