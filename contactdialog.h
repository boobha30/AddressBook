#ifndef CONTACTDIALOG_H
#define CONTACTDIALOG_H

#include <QDialog>
#include "database.h"

class QLineEdit;
class QDateEdit;
class QPushButton;

/**
 * @brief A dialog for adding or editing a contact.
 *
 * When opened in "Add" mode (no existing contact), all fields are blank.
 * When opened in "Edit" mode, the fields are pre-populated with the
 * existing contact data.
 */
class ContactDialog : public QDialog {
    Q_OBJECT

public:
    /**
     * @brief Construct a ContactDialog.
     * @param parent   Parent widget.
     * @param contact  Optional existing contact (for editing). Pass a
     *                 default-constructed Contact for "Add" mode.
     */
    explicit ContactDialog(QWidget *parent = nullptr,
                           const Contact &contact = Contact());

    /** Return the contact data currently entered in the dialog fields. */
    Contact getContact() const;

private:
    QLineEdit  *m_nameEdit;
    QLineEdit  *m_mobileEdit;
    QLineEdit  *m_emailEdit;
    QDateEdit  *m_birthdayEdit;

    int m_contactId; // -1 for new contacts
};

#endif // CONTACTDIALOG_H
