#ifndef VIEWS_H
#define VIEWS_H

#include <QWidget>
#include <QDialog>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QDateTimeEdit>
#include <QDoubleSpinBox>
#include <QPlainTextEdit>
#include <QLabel>
#include <QCalendarWidget>
#include <QGridLayout>
#include <QPushButton>
#include "models.h"

// Custom Chart Widget
class TrendChartWidget : public QWidget {
    Q_OBJECT
public:
    explicit TrendChartWidget(QWidget* parent = nullptr);
protected:
    void paintEvent(QPaintEvent* event) override;
};

// Dialogs
class PatientDialog : public QDialog {
    Q_OBJECT
public:
    PatientDialog(QWidget* parent, const Patient* existing = nullptr);
    Patient getPatient() const;
private:
    QLineEdit* nameEdit;
    QDateEdit* dobEdit;
    QComboBox* genderCombo;
    QLineEdit* phoneEdit;
    QLineEdit* emailEdit;
    QLineEdit* addressEdit;
    QComboBox* bloodCombo;
    QPlainTextEdit* historyEdit;
    QPlainTextEdit* allergiesEdit;
    QString existingId;
};

class DoctorDialog : public QDialog {
    Q_OBJECT
public:
    DoctorDialog(QWidget* parent, const Doctor* existing = nullptr);
    Doctor getDoctor() const;
private:
    QLineEdit* nameEdit;
    QLineEdit* specialtyEdit;
    QLineEdit* phoneEdit;
    QLineEdit* emailEdit;
    QLineEdit* availEdit;
    QString existingId;
};

class AppointmentDialog : public QDialog {
    Q_OBJECT
public:
    AppointmentDialog(QWidget* parent, const Appointment* existing = nullptr);
    Appointment getAppointment() const;
private:
    QComboBox* patientCombo;
    QComboBox* doctorCombo;
    QDateTimeEdit* dateTimeEdit;
    QLineEdit* reasonEdit;
    QComboBox* statusCombo;
    QPlainTextEdit* notesEdit;
    QString existingId;
};

class BillDialog : public QDialog {
    Q_OBJECT
public:
    BillDialog(QWidget* parent, const Bill* existing = nullptr);
    Bill getBill() const;
private:
    QComboBox* appointmentCombo;
    QDoubleSpinBox* amountSpin;
    QDoubleSpinBox* taxSpin;
    QDoubleSpinBox* discountSpin;
    QComboBox* statusCombo;
    QPlainTextEdit* servicesEdit;
    QString existingId;
};

// Main Views
class DashboardView : public QWidget {
    Q_OBJECT
public:
    explicit DashboardView(QWidget* parent = nullptr);
    void refresh();
private:
    QLabel* totalPatientsLabel;
    QLabel* todayApptsLabel;
    QLabel* activeDoctorsLabel;
    QLabel* pendingBillsLabel;
    QTableWidget* apptsTable;
    TrendChartWidget* chartWidget;
};

class PatientsView : public QWidget {
    Q_OBJECT
public:
    explicit PatientsView(QWidget* parent = nullptr);
    void refresh();
private slots:
    void onSearchChanged(const QString& text);
    void onAddPatient();
    void onEditPatient();
    void onDeletePatient();
    void onSelectionChanged();
private:
    QLineEdit* searchEdit;
    QTableWidget* table;
    QLabel* detailsLabel;
    QPushButton* editBtn;
    QPushButton* deleteBtn;
};

class DoctorsView : public QWidget {
    Q_OBJECT
public:
    explicit DoctorsView(QWidget* parent = nullptr);
    void refresh();
private slots:
    void onAddDoctor();
    void onEditDoctor(const QString& id);
    void onDeleteDoctor(const QString& id);
private:
    QGridLayout* gridLayout;
    QWidget* scrollWidget;
};

class AppointmentsView : public QWidget {
    Q_OBJECT
public:
    explicit AppointmentsView(QWidget* parent = nullptr);
    void refresh();
private slots:
    void onDateChanged();
    void onBookAppointment();
    void onEditAppointment();
    void onMarkCompleted();
    void onCancelAppointment();
    void onDeleteAppointment();
private:
    QCalendarWidget* calendar;
    QTableWidget* table;
    QLabel* dateLabel;
    QPushButton* editBtn;
    QPushButton* completeBtn;
    QPushButton* cancelBtn;
    QPushButton* deleteBtn;
};

class BillingView : public QWidget {
    Q_OBJECT
public:
    explicit BillingView(QWidget* parent = nullptr);
    void refresh();
private slots:
    void onCreateInvoice();
    void onMarkPaid();
    void onViewInvoice();
    void onFilterChanged(int index);
private:
    QTableWidget* table;
    QComboBox* filterCombo;
    QPushButton* payBtn;
    QPushButton* viewBtn;
};

class PrescriptionDialog : public QDialog {
    Q_OBJECT
public:
    PrescriptionDialog(QWidget* parent, const Prescription* existing = nullptr);
    Prescription getPrescription() const;
private:
    QComboBox* patientCombo;
    QComboBox* doctorCombo;
    QDateEdit* dateEdit;
    QPlainTextEdit* medsEdit;
    QPlainTextEdit* instEdit;
    QString existingId;
};

class PrescriptionsView : public QWidget {
    Q_OBJECT
public:
    explicit PrescriptionsView(QWidget* parent = nullptr);
    void refresh();
private slots:
    void onAddPrescription();
    void onDeletePrescription();
    void onViewPrescription();
    void onSearchChanged(const QString& text);
private:
    QLineEdit* searchEdit;
    QTableWidget* table;
    QPushButton* viewBtn;
    QPushButton* deleteBtn;
};

class SettingsView : public QWidget {
    Q_OBJECT
public:
    explicit SettingsView(QWidget* parent = nullptr);
    void refresh();
signals:
    void themeChanged(bool isDarkMode);
private slots:
    void onToggleTheme();
    void onSaveSettings();
private:
    QPushButton* themeBtn;
    QLineEdit* clinicNameEdit;
    QLineEdit* clinicContactEdit;
    QLabel* statusLabel;
    bool darkThemeActive;
};

#endif // VIEWS_H
