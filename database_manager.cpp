#include "database_manager.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QCoreApplication>
#include <QDir>

DatabaseManager::DatabaseManager() {
    if (!load()) {
        generateMockData();
        save();
    }
}

DatabaseManager& DatabaseManager::instance() {
    static DatabaseManager inst;
    return inst;
}

QString DatabaseManager::getFilePath() const {
    // Save to the application folder for persistence
    return QCoreApplication::applicationDirPath() + "/medical_data.json";
}

bool DatabaseManager::load() {
    QFile file(getFilePath());
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Could not open database file for reading:" << file.errorString();
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isObject()) {
        qWarning() << "Invalid JSON format in database file";
        return false;
    }

    QJsonObject root = doc.object();

    // Clear current lists
    patients.clear();
    doctors.clear();
    appointments.clear();
    bills.clear();
    prescriptions.clear();

    // Load patients
    QJsonArray patientArr = root["patients"].toArray();
    for (const auto& val : patientArr) {
        patients.append(Patient::fromJson(val.toObject()));
    }

    // Load doctors
    QJsonArray doctorArr = root["doctors"].toArray();
    for (const auto& val : doctorArr) {
        doctors.append(Doctor::fromJson(val.toObject()));
    }

    // Load appointments
    QJsonArray appArr = root["appointments"].toArray();
    for (const auto& val : appArr) {
        appointments.append(Appointment::fromJson(val.toObject()));
    }

    // Load bills
    QJsonArray billArr = root["bills"].toArray();
    for (const auto& val : billArr) {
        bills.append(Bill::fromJson(val.toObject()));
    }

    // Load prescriptions
    QJsonArray prescArr = root["prescriptions"].toArray();
    for (const auto& val : prescArr) {
        prescriptions.append(Prescription::fromJson(val.toObject()));
    }

    return true;
}

bool DatabaseManager::save() {
    QJsonObject root;

    // Save patients
    QJsonArray patientArr;
    for (const auto& p : patients) {
        patientArr.append(p.toJson());
    }
    root["patients"] = patientArr;

    // Save doctors
    QJsonArray doctorArr;
    for (const auto& d : doctors) {
        doctorArr.append(d.toJson());
    }
    root["doctors"] = doctorArr;

    // Save appointments
    QJsonArray appArr;
    for (const auto& a : appointments) {
        appArr.append(a.toJson());
    }
    root["appointments"] = appArr;

    // Save bills
    QJsonArray billArr;
    for (const auto& b : bills) {
        billArr.append(b.toJson());
    }
    root["bills"] = billArr;

    // Save prescriptions
    QJsonArray prescArr;
    for (const auto& p : prescriptions) {
        prescArr.append(p.toJson());
    }
    root["prescriptions"] = prescArr;

    QFile file(getFilePath());
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << "Could not open database file for writing:" << file.errorString();
        return false;
    }

    QJsonDocument doc(root);
    file.write(doc.toJson());
    file.close();
    return true;
}

void DatabaseManager::generateMockData() {
    // Generate initial sample data for first launch

    // 1. Doctors
    Doctor d1{"D001", "Dr. Sarah Jenkins", "Cardiology", "+1 (555) 019-2834", "s.jenkins@medicalcenter.com", "Mon-Wed 09:00-15:00"};
    Doctor d2{"D002", "Dr. Marcus Chen", "Pediatrics", "+1 (555) 014-9982", "m.chen@medicalcenter.com", "Tue-Thu 10:00-17:00"};
    Doctor d3{"D003", "Dr. Elena Rostova", "Neurology", "+1 (555) 018-4721", "e.rostova@medicalcenter.com", "Mon-Fri 09:00-13:00"};
    Doctor d4{"D004", "Dr. David Kim", "Orthopedics", "+1 (555) 012-7634", "d.kim@medicalcenter.com", "Wed-Fri 12:00-18:00"};
    doctors = {d1, d2, d3, d4};

    // 2. Patients
    Patient p1{"P001", "John Doe", QDate(1980, 5, 14), "Male", "+1 (555) 011-2233", "john.doe@email.com", "123 Maple St, Springfield", "A+", {"Hypertension", "Mild Asthma"}, {"Penicillin"}};
    Patient p2{"P002", "Jane Smith", QDate(1993, 11, 23), "Female", "+1 (555) 015-4422", "jane.smith@email.com", "456 Oak Ave, Riverdale", "O-", {"None"}, {"Peanuts", "Sulfa Drugs"}};
    Patient p3{"P003", "Robert Johnson", QDate(1957, 8, 9), "Male", "+1 (555) 017-8899", "r.johnson@email.com", "789 Pine Rd, Metro City", "B+", {"Type 2 Diabetes", "High Cholesterol"}, {"None"}};
    Patient p4{"P004", "Emily Davis", QDate(2013, 2, 4), "Female", "+1 (555) 013-3377", "emily.d@email.com", "101 Elm Blvd, Greenwood", "AB+", {"Asthma"}, {"Shellfish"}};
    patients = {p1, p2, p3, p4};

    // 3. Appointments (today and tomorrow)
    QDate today = QDate::currentDate();
    Appointment a1{"A001", "P001", "D001", QDateTime(today, QTime(10, 0)), "Routine cardiac checkup", "Scheduled", "Patient complains of occasional shortness of breath."};
    Appointment a2{"A002", "P002", "D003", QDateTime(today, QTime(11, 30)), "Chronic migraine follow-up", "Completed", "Migraines frequency decreased, continue current medication."};
    Appointment a3{"A003", "P004", "D002", QDateTime(today, QTime(14, 0)), "Pediatric allergy consultation", "Scheduled", "Check reactions to environmental allergens."};
    Appointment a4{"A004", "P003", "D004", QDateTime(today.addDays(1), QTime(9, 30)), "Knee replacement checkup", "Scheduled", "Assess postoperative flexibility and pain level."};
    appointments = {a1, a2, a3, a4};

    // 4. Bills
    Bill b1{"B001", "A002", 150.00, 15.00, 10.00, 155.00, "Paid", today, {"Consultation Fee", "Neurological Screening"}};
    Bill b2{"B002", "A001", 200.00, 20.00, 0.00, 220.00, "Unpaid", today, {"Cardiology Consultation", "ECG Scan"}};
    Bill b3{"B003", "A003", 120.00, 12.00, 5.00, 127.00, "Unpaid", today, {"Pediatric Consultation", "Skin Prick Test"}};
    bills = {b1, b2, b3};

    // 5. Prescriptions
    Prescription pr1{"PR001", "P002", "D003", today, {"Sumatriptan 50mg (Take at migraine onset)", "Propranolol 40mg (Daily)"}, "Avoid bright lights during episodes. Keep a migraine diary."};
    Prescription pr2{"PR002", "P001", "D001", today, {"Lisinopril 10mg (1x daily morning)", "Amlodipine 5mg (1x daily night)"}, "Monitor blood pressure daily and record."};
    prescriptions = {pr1, pr2};
}

// Patients API
const QList<Patient>& DatabaseManager::getPatients() const { return patients; }
void DatabaseManager::addPatient(const Patient& p) {
    patients.append(p);
    save();
}
void DatabaseManager::updatePatient(const Patient& p) {
    for (int i = 0; i < patients.size(); ++i) {
        if (patients[i].id == p.id) {
            patients[i] = p;
            save();
            return;
        }
    }
}
void DatabaseManager::deletePatient(const QString& id) {
    for (int i = 0; i < patients.size(); ++i) {
        if (patients[i].id == id) {
            patients.removeAt(i);
            save();
            return;
        }
    }
}

// Doctors API
const QList<Doctor>& DatabaseManager::getDoctors() const { return doctors; }
void DatabaseManager::addDoctor(const Doctor& d) {
    doctors.append(d);
    save();
}
void DatabaseManager::updateDoctor(const Doctor& d) {
    for (int i = 0; i < doctors.size(); ++i) {
        if (doctors[i].id == d.id) {
            doctors[i] = d;
            save();
            return;
        }
    }
}
void DatabaseManager::deleteDoctor(const QString& id) {
    for (int i = 0; i < doctors.size(); ++i) {
        if (doctors[i].id == id) {
            doctors.removeAt(i);
            save();
            return;
        }
    }
}

// Appointments API
const QList<Appointment>& DatabaseManager::getAppointments() const { return appointments; }
void DatabaseManager::addAppointment(const Appointment& a) {
    appointments.append(a);
    save();
}
void DatabaseManager::updateAppointment(const Appointment& a) {
    for (int i = 0; i < appointments.size(); ++i) {
        if (appointments[i].id == a.id) {
            appointments[i] = a;
            save();
            return;
        }
    }
}
void DatabaseManager::deleteAppointment(const QString& id) {
    for (int i = 0; i < appointments.size(); ++i) {
        if (appointments[i].id == id) {
            appointments.removeAt(i);
            save();
            return;
        }
    }
}

// Bills API
const QList<Bill>& DatabaseManager::getBills() const { return bills; }
void DatabaseManager::addBill(const Bill& b) {
    bills.append(b);
    save();
}
void DatabaseManager::updateBill(const Bill& b) {
    for (int i = 0; i < bills.size(); ++i) {
        if (bills[i].id == b.id) {
            bills[i] = b;
            save();
            return;
        }
    }
}
void DatabaseManager::deleteBill(const QString& id) {
    for (int i = 0; i < bills.size(); ++i) {
        if (bills[i].id == id) {
            bills.removeAt(i);
            save();
            return;
        }
    }
}

// Prescriptions API
const QList<Prescription>& DatabaseManager::getPrescriptions() const { return prescriptions; }
void DatabaseManager::addPrescription(const Prescription& p) {
    prescriptions.append(p);
    save();
}
void DatabaseManager::updatePrescription(const Prescription& p) {
    for (int i = 0; i < prescriptions.size(); ++i) {
        if (prescriptions[i].id == p.id) {
            prescriptions[i] = p;
            save();
            return;
        }
    }
}
void DatabaseManager::deletePrescription(const QString& id) {
    for (int i = 0; i < prescriptions.size(); ++i) {
        if (prescriptions[i].id == id) {
            prescriptions.removeAt(i);
            save();
            return;
        }
    }
}
