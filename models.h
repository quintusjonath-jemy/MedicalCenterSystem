#ifndef MODELS_H
#define MODELS_H

#include <QString>
#include <QDate>
#include <QDateTime>
#include <QStringList>
#include <QJsonObject>
#include <QJsonArray>

struct Patient {
    QString id;
    QString name;
    QDate dob;
    QString gender;
    QString phone;
    QString email;
    QString address;
    QString bloodType;
    QStringList medicalHistory;
    QStringList allergies;

    QJsonObject toJson() const {
        QJsonObject obj;
        obj["id"] = id;
        obj["name"] = name;
        obj["dob"] = dob.toString(Qt::ISODate);
        obj["gender"] = gender;
        obj["phone"] = phone;
        obj["email"] = email;
        obj["address"] = address;
        obj["bloodType"] = bloodType;
        obj["medicalHistory"] = QJsonArray::fromStringList(medicalHistory);
        obj["allergies"] = QJsonArray::fromStringList(allergies);
        return obj;
    }

    static Patient fromJson(const QJsonObject& obj) {
        Patient p;
        p.id = obj["id"].toString();
        p.name = obj["name"].toString();
        p.dob = QDate::fromString(obj["dob"].toString(), Qt::ISODate);
        p.gender = obj["gender"].toString();
        p.phone = obj["phone"].toString();
        p.email = obj["email"].toString();
        p.address = obj["address"].toString();
        p.bloodType = obj["bloodType"].toString();
        
        QJsonArray histArr = obj["medicalHistory"].toArray();
        for (const auto& val : histArr) {
            p.medicalHistory.append(val.toString());
        }
        
        QJsonArray allArr = obj["allergies"].toArray();
        for (const auto& val : allArr) {
            p.allergies.append(val.toString());
        }
        return p;
    }
};

struct Doctor {
    QString id;
    QString name;
    QString specialty;
    QString phone;
    QString email;
    QString availability;

    QJsonObject toJson() const {
        QJsonObject obj;
        obj["id"] = id;
        obj["name"] = name;
        obj["specialty"] = specialty;
        obj["phone"] = phone;
        obj["email"] = email;
        obj["availability"] = availability;
        return obj;
    }

    static Doctor fromJson(const QJsonObject& obj) {
        Doctor d;
        d.id = obj["id"].toString();
        d.name = obj["name"].toString();
        d.specialty = obj["specialty"].toString();
        d.phone = obj["phone"].toString();
        d.email = obj["email"].toString();
        d.availability = obj["availability"].toString();
        return d;
    }
};

struct Appointment {
    QString id;
    QString patientId;
    QString doctorId;
    QDateTime dateTime;
    QString reason;
    QString status; // "Scheduled", "Completed", "Cancelled"
    QString notes;

    QJsonObject toJson() const {
        QJsonObject obj;
        obj["id"] = id;
        obj["patientId"] = patientId;
        obj["doctorId"] = doctorId;
        obj["dateTime"] = dateTime.toString(Qt::ISODate);
        obj["reason"] = reason;
        obj["status"] = status;
        obj["notes"] = notes;
        return obj;
    }

    static Appointment fromJson(const QJsonObject& obj) {
        Appointment a;
        a.id = obj["id"].toString();
        a.patientId = obj["patientId"].toString();
        a.doctorId = obj["doctorId"].toString();
        a.dateTime = QDateTime::fromString(obj["dateTime"].toString(), Qt::ISODate);
        a.reason = obj["reason"].toString();
        a.status = obj["status"].toString();
        a.notes = obj["notes"].toString();
        return a;
    }
};

struct Bill {
    QString id;
    QString appointmentId;
    double amount;
    double tax;
    double discount;
    double total;
    QString paymentStatus; // "Paid", "Unpaid"
    QDate date;
    QStringList services;

    QJsonObject toJson() const {
        QJsonObject obj;
        obj["id"] = id;
        obj["appointmentId"] = appointmentId;
        obj["amount"] = amount;
        obj["tax"] = tax;
        obj["discount"] = discount;
        obj["total"] = total;
        obj["paymentStatus"] = paymentStatus;
        obj["date"] = date.toString(Qt::ISODate);
        obj["services"] = QJsonArray::fromStringList(services);
        return obj;
    }

    static Bill fromJson(const QJsonObject& obj) {
        Bill b;
        b.id = obj["id"].toString();
        b.appointmentId = obj["appointmentId"].toString();
        b.amount = obj["amount"].toDouble();
        b.tax = obj["tax"].toDouble();
        b.discount = obj["discount"].toDouble();
        b.total = obj["total"].toDouble();
        b.paymentStatus = obj["paymentStatus"].toString();
        b.date = QDate::fromString(obj["date"].toString(), Qt::ISODate);
        
        QJsonArray servArr = obj["services"].toArray();
        for (const auto& val : servArr) {
            b.services.append(val.toString());
        }
        return b;
    }
};

struct Prescription {
    QString id;
    QString patientId;
    QString doctorId;
    QDate date;
    QStringList medications;
    QString instructions;

    QJsonObject toJson() const {
        QJsonObject obj;
        obj["id"] = id;
        obj["patientId"] = patientId;
        obj["doctorId"] = doctorId;
        obj["date"] = date.toString(Qt::ISODate);
        obj["medications"] = QJsonArray::fromStringList(medications);
        obj["instructions"] = instructions;
        return obj;
    }

    static Prescription fromJson(const QJsonObject& obj) {
        Prescription p;
        p.id = obj["id"].toString();
        p.patientId = obj["patientId"].toString();
        p.doctorId = obj["doctorId"].toString();
        p.date = QDate::fromString(obj["date"].toString(), Qt::ISODate);
        p.instructions = obj["instructions"].toString();
        
        QJsonArray medArr = obj["medications"].toArray();
        for (const auto& val : medArr) {
            p.medications.append(val.toString());
        }
        return p;
    }
};

#endif // MODELS_H
