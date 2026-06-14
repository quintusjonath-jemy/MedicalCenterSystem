#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include "models.h"
#include <QList>
#include <QString>
#include <QObject>

class DatabaseManager : public QObject {
    Q_OBJECT
private:
    DatabaseManager();
    ~DatabaseManager() override = default;

    QList<Patient> patients;
    QList<Doctor> doctors;
    QList<Appointment> appointments;
    QList<Bill> bills;
    QList<Prescription> prescriptions;

    QString getFilePath() const;
    void generateMockData();

public:
    static DatabaseManager& instance();

    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    bool load();
    bool save();

    // Patients
    const QList<Patient>& getPatients() const;
    void addPatient(const Patient& p);
    void updatePatient(const Patient& p);
    void deletePatient(const QString& id);

    // Doctors
    const QList<Doctor>& getDoctors() const;
    void addDoctor(const Doctor& d);
    void updateDoctor(const Doctor& d);
    void deleteDoctor(const QString& id);

    // Appointments
    const QList<Appointment>& getAppointments() const;
    void addAppointment(const Appointment& a);
    void updateAppointment(const Appointment& a);
    void deleteAppointment(const QString& id);

    // Bills
    const QList<Bill>& getBills() const;
    void addBill(const Bill& b);
    void updateBill(const Bill& b);
    void deleteBill(const QString& id);

    // Prescriptions
    const QList<Prescription>& getPrescriptions() const;
    void addPrescription(const Prescription& p);
    void updatePrescription(const Prescription& p);
    void deletePrescription(const QString& id);
};

#endif // DATABASE_MANAGER_H
