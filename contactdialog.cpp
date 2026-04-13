#include "contactdialog.h"

#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QDateEdit>
#include <QPushButton>
#include <QLabel>
#include <QDate>

ContactDialog::ContactDialog(QWidget *parent, const Contact &contact)
    : QDialog(parent), m_contactId(contact.id)
{
    setWindowTitle(contact.id == -1 ? tr("Add Contact") : tr("Edit Contact"));
    setMinimumWidth(400);

    // --- Form fields ---
    m_nameEdit     = new QLineEdit(contact.name, this);
    m_mobileEdit   = new QLineEdit(contact.mobile, this);
    m_emailEdit    = new QLineEdit(contact.email, this);
    m_birthdayEdit = new QDateEdit(this);

    m_nameEdit->setPlaceholderText(tr("Full name"));
    m_mobileEdit->setPlaceholderText(tr("+91 9876543210"));
    m_emailEdit->setPlaceholderText(tr("user@example.com"));

    m_birthdayEdit->setDisplayFormat("yyyy-MM-dd");
    m_birthdayEdit->setCalendarPopup(true);

    if (!contact.birthday.isEmpty()) {
        QDate d = QDate::fromString(contact.birthday, "yyyy-MM-dd");
        if (d.isValid())
            m_birthdayEdit->setDate(d);
    } else {
        m_birthdayEdit->setDate(QDate(2000, 1, 1));
    }

    // --- Layout ---
    QFormLayout *formLayout = new QFormLayout;
    formLayout->addRow(tr("&Name:"),     m_nameEdit);
    formLayout->addRow(tr("&Mobile:"),   m_mobileEdit);
    formLayout->addRow(tr("&Email:"),    m_emailEdit);
    formLayout->addRow(tr("&Birthday:"), m_birthdayEdit);

    // --- Buttons ---
    QPushButton *okButton     = new QPushButton(tr("Save"), this);
    QPushButton *cancelButton = new QPushButton(tr("Cancel"), this);

    connect(okButton,     &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);

    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addStretch();
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(formLayout);
    mainLayout->addLayout(buttonLayout);
}

Contact ContactDialog::getContact() const
{
    Contact c;
    c.id       = m_contactId;
    c.name     = m_nameEdit->text().trimmed();
    c.mobile   = m_mobileEdit->text().trimmed();
    c.email    = m_emailEdit->text().trimmed();
    c.birthday = m_birthdayEdit->date().toString("yyyy-MM-dd");
    return c;
}
