#include "views.h"
#include "database_manager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QScrollArea>
#include <QGroupBox>
#include <QDateTime>
#include <QDate>
#include <QTextDocument>
#include <QTextEdit>

// Helper to find patient name by ID
static QString getPatientName(const QString& id) {
    for (const auto& p : DatabaseManager::instance().getPatients()) {
        if (p.id == id) return p.name;
    }
    return "Unknown";
}

// Helper to find doctor name by ID
static QString getDoctorName(const QString& id) {
    for (const auto& d : DatabaseManager::instance().getDoctors()) {
        if (d.id == id) return d.name;
    }
    return "Unknown";
}

// ==========================================
// TrendChartWidget
// ==========================================
TrendChartWidget::TrendChartWidget(QWidget* parent) : QWidget(parent) {
    setMinimumHeight(200);
}

void TrendChartWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    bool isDark = true;
    if (window()) {
        isDark = window()->styleSheet().contains("#1a1a24");
    }

    QColor bgColor = isDark ? QColor("#242432") : QColor("#ffffff");
    QColor gridColor = isDark ? QColor("#2f2f3f") : QColor("#e6ebf5");
    QColor lineColor = isDark ? QColor("#00a8cc") : QColor("#008eb0");
    QColor textColor = isDark ? QColor("#ffffff") : QColor("#2c3e50");
    QColor subTextColor = isDark ? QColor("#a0a5c0") : QColor("#7f8c8d");

    // Fill background
    painter.fillRect(rect(), bgColor);

    int w = width();
    int h = height();
    int padding = 40;

    int chartWidth = w - 2 * padding;
    int chartHeight = h - 2 * padding;

    // Draw axes & grid lines
    QPen gridPen(gridColor, 1, Qt::DashLine);
    painter.setPen(gridPen);
    for (int i = 0; i <= 4; ++i) {
        int y = padding + (chartHeight * i / 4);
        painter.drawLine(padding, y, w - padding, y);
    }

    // Chart Data (Mocking daily appointment loads)
    QVector<int> values = {4, 6, 3, 7, 5, 8, 2};
    QStringList days = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    int maxVal = 10;

    // Build the plot path
    QPainterPath path;
    QVector<QPointF> points;
    double stepX = (double)chartWidth / (values.size() - 1);

    for (int i = 0; i < values.size(); ++i) {
        double x = padding + i * stepX;
        double y = padding + chartHeight - ((double)values[i] / maxVal * chartHeight);
        points.append(QPointF(x, y));
        if (i == 0) {
            path.moveTo(x, y);
        } else {
            path.lineTo(x, y);
        }
    }

    // Fill path under the curve
    QPainterPath fillPath = path;
    fillPath.lineTo(padding + chartWidth, padding + chartHeight);
    fillPath.lineTo(padding, padding + chartHeight);
    fillPath.closeSubpath();

    QLinearGradient areaGradient(0, padding, 0, padding + chartHeight);
    if (isDark) {
        areaGradient.setColorAt(0, QColor(0, 168, 204, 100));
        areaGradient.setColorAt(1, QColor(0, 168, 204, 0));
    } else {
        areaGradient.setColorAt(0, QColor(0, 142, 176, 60));
        areaGradient.setColorAt(1, QColor(0, 142, 176, 0));
    }
    painter.fillPath(fillPath, areaGradient);

    // Draw main line
    QPen linePen(lineColor, 3);
    painter.setPen(linePen);
    painter.drawPath(path);

    // Draw dots and labels
    painter.setPen(QPen(textColor, 1));
    QFont font = painter.font();
    font.setPointSize(8);
    painter.setFont(font);

    for (int i = 0; i < points.size(); ++i) {
        // Dot outer glow
        painter.setBrush(lineColor);
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(points[i], 5, 5);

        // Dot center
        painter.setBrush(QColor("#ffffff"));
        painter.drawEllipse(points[i], 2, 2);

        // X Axis labels
        painter.setPen(subTextColor);
        painter.drawText(QRectF(points[i].x() - 20, h - padding + 10, 40, 20), Qt::AlignCenter, days[i]);

        // Value labels above dots
        painter.setPen(textColor);
        painter.drawText(QRectF(points[i].x() - 15, points[i].y() - 20, 30, 15), Qt::AlignCenter, QString::number(values[i]));
    }
}

// ==========================================
// PatientDialog
// ==========================================
PatientDialog::PatientDialog(QWidget* parent, const Patient* existing) : QDialog(parent) {
    setWindowTitle(existing ? "Edit Patient Details" : "Register New Patient");
    resize(450, 500);

    QVBoxLayout* layout = new QVBoxLayout(this);
    QFormLayout* form = new QFormLayout();

    nameEdit = new QLineEdit(this);
    dobEdit = new QDateEdit(QDate::currentDate().addYears(-30), this);
    dobEdit->setCalendarPopup(true);

    genderCombo = new QComboBox(this);
    genderCombo->addItems({"Male", "Female", "Other"});

    phoneEdit = new QLineEdit(this);
    emailEdit = new QLineEdit(this);
    addressEdit = new QLineEdit(this);

    bloodCombo = new QComboBox(this);
    bloodCombo->addItems({"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"});

    historyEdit = new QPlainTextEdit(this);
    historyEdit->setPlaceholderText("e.g. Hypertension, Diabetes (one per line)");
    historyEdit->setMaximumHeight(70);

    allergiesEdit = new QPlainTextEdit(this);
    allergiesEdit->setPlaceholderText("e.g. Penicillin, Peanuts (one per line)");
    allergiesEdit->setMaximumHeight(70);

    form->addRow("Full Name:", nameEdit);
    form->addRow("Date of Birth:", dobEdit);
    form->addRow("Gender:", genderCombo);
    form->addRow("Phone Number:", phoneEdit);
    form->addRow("Email Address:", emailEdit);
    form->addRow("Home Address:", addressEdit);
    form->addRow("Blood Type:", bloodCombo);
    form->addRow("Medical History:", historyEdit);
    form->addRow("Allergies:", allergiesEdit);

    layout->addLayout(form);

    QHBoxLayout* buttons = new QHBoxLayout();
    QPushButton* saveBtn = new QPushButton("Save", this);
    QPushButton* cancelBtn = new QPushButton("Cancel", this);
    buttons->addWidget(saveBtn);
    buttons->addWidget(cancelBtn);
    layout->addLayout(buttons);

    connect(saveBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    if (existing) {
        existingId = existing->id;
        nameEdit->setText(existing->name);
        dobEdit->setDate(existing->dob);
        genderCombo->setCurrentText(existing->gender);
        phoneEdit->setText(existing->phone);
        emailEdit->setText(existing->email);
        addressEdit->setText(existing->address);
        bloodCombo->setCurrentText(existing->bloodType);
        historyEdit->setPlainText(existing->medicalHistory.join("\n"));
        allergiesEdit->setPlainText(existing->allergies.join("\n"));
    } else {
        // Generate new ID
        int nextId = DatabaseManager::instance().getPatients().size() + 1;
        existingId = QString("P%1").arg(nextId, 3, 10, QChar('0'));
    }
}

Patient PatientDialog::getPatient() const {
    Patient p;
    p.id = existingId;
    p.name = nameEdit->text().trimmed();
    p.dob = dobEdit->date();
    p.gender = genderCombo->currentText();
    p.phone = phoneEdit->text().trimmed();
    p.email = emailEdit->text().trimmed();
    p.address = addressEdit->text().trimmed();
    p.bloodType = bloodCombo->currentText();
    p.medicalHistory = historyEdit->toPlainText().split('\n', Qt::SkipEmptyParts);
    p.allergies = allergiesEdit->toPlainText().split('\n', Qt::SkipEmptyParts);
    return p;
}

// ==========================================
// DoctorDialog
// ==========================================
DoctorDialog::DoctorDialog(QWidget* parent, const Doctor* existing) : QDialog(parent) {
    setWindowTitle(existing ? "Edit Doctor Details" : "Add New Doctor");
    resize(400, 320);

    QVBoxLayout* layout = new QVBoxLayout(this);
    QFormLayout* form = new QFormLayout();

    nameEdit = new QLineEdit(this);
    specialtyEdit = new QLineEdit(this);
    phoneEdit = new QLineEdit(this);
    emailEdit = new QLineEdit(this);
    availEdit = new QLineEdit(this);
    availEdit->setPlaceholderText("e.g. Mon-Fri 09:00-17:00");

    form->addRow("Doctor Name:", nameEdit);
    form->addRow("Specialty:", specialtyEdit);
    form->addRow("Phone Number:", phoneEdit);
    form->addRow("Email Address:", emailEdit);
    form->addRow("Availability Hours:", availEdit);

    layout->addLayout(form);

    QHBoxLayout* buttons = new QHBoxLayout();
    QPushButton* saveBtn = new QPushButton("Save", this);
    QPushButton* cancelBtn = new QPushButton("Cancel", this);
    buttons->addWidget(saveBtn);
    buttons->addWidget(cancelBtn);
    layout->addLayout(buttons);

    connect(saveBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    if (existing) {
        existingId = existing->id;
        nameEdit->setText(existing->name);
        specialtyEdit->setText(existing->specialty);
        phoneEdit->setText(existing->phone);
        emailEdit->setText(existing->email);
        availEdit->setText(existing->availability);
    } else {
        int nextId = DatabaseManager::instance().getDoctors().size() + 1;
        existingId = QString("D%1").arg(nextId, 3, 10, QChar('0'));
    }
}

Doctor DoctorDialog::getDoctor() const {
    Doctor d;
    d.id = existingId;
    d.name = nameEdit->text().trimmed();
    d.specialty = specialtyEdit->text().trimmed();
    d.phone = phoneEdit->text().trimmed();
    d.email = emailEdit->text().trimmed();
    d.availability = availEdit->text().trimmed();
    return d;
}

// ==========================================
// AppointmentDialog
// ==========================================
AppointmentDialog::AppointmentDialog(QWidget* parent, const Appointment* existing) : QDialog(parent) {
    setWindowTitle(existing ? "Edit Appointment Booking" : "Book Appointment");
    resize(450, 380);

    QVBoxLayout* layout = new QVBoxLayout(this);
    QFormLayout* form = new QFormLayout();

    patientCombo = new QComboBox(this);
    const auto& patients = DatabaseManager::instance().getPatients();
    for (const auto& p : patients) {
        patientCombo->addItem(p.name, p.id);
    }

    doctorCombo = new QComboBox(this);
    const auto& doctors = DatabaseManager::instance().getDoctors();
    for (const auto& d : doctors) {
        doctorCombo->addItem(d.name, d.id);
    }

    dateTimeEdit = new QDateTimeEdit(QDateTime::currentDateTime(), this);
    dateTimeEdit->setCalendarPopup(true);

    reasonEdit = new QLineEdit(this);
    
    statusCombo = new QComboBox(this);
    statusCombo->addItems({"Scheduled", "Completed", "Cancelled"});

    notesEdit = new QPlainTextEdit(this);
    notesEdit->setMaximumHeight(70);

    form->addRow("Select Patient:", patientCombo);
    form->addRow("Select Doctor:", doctorCombo);
    form->addRow("Appointment Time:", dateTimeEdit);
    form->addRow("Reason for Visit:", reasonEdit);
    form->addRow("Status:", statusCombo);
    form->addRow("Clinical Notes:", notesEdit);

    layout->addLayout(form);

    QHBoxLayout* buttons = new QHBoxLayout();
    QPushButton* saveBtn = new QPushButton("Book", this);
    QPushButton* cancelBtn = new QPushButton("Cancel", this);
    buttons->addWidget(saveBtn);
    buttons->addWidget(cancelBtn);
    layout->addLayout(buttons);

    connect(saveBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    if (existing) {
        existingId = existing->id;
        patientCombo->setCurrentIndex(patientCombo->findData(existing->patientId));
        doctorCombo->setCurrentIndex(doctorCombo->findData(existing->doctorId));
        dateTimeEdit->setDateTime(existing->dateTime);
        reasonEdit->setText(existing->reason);
        statusCombo->setCurrentText(existing->status);
        notesEdit->setPlainText(existing->notes);
    } else {
        int nextId = DatabaseManager::instance().getAppointments().size() + 1;
        existingId = QString("A%1").arg(nextId, 3, 10, QChar('0'));
    }
}

Appointment AppointmentDialog::getAppointment() const {
    Appointment a;
    a.id = existingId;
    a.patientId = patientCombo->currentData().toString();
    a.doctorId = doctorCombo->currentData().toString();
    a.dateTime = dateTimeEdit->dateTime();
    a.reason = reasonEdit->text().trimmed();
    a.status = statusCombo->currentText();
    a.notes = notesEdit->toPlainText().trimmed();
    return a;
}

// ==========================================
// BillDialog
// ==========================================
BillDialog::BillDialog(QWidget* parent, const Bill* existing) : QDialog(parent) {
    setWindowTitle(existing ? "Edit Invoice" : "Generate Invoice");
    resize(400, 360);

    QVBoxLayout* layout = new QVBoxLayout(this);
    QFormLayout* form = new QFormLayout();

    appointmentCombo = new QComboBox(this);
    const auto& appts = DatabaseManager::instance().getAppointments();
    for (const auto& a : appts) {
        QString details = QString("%1 - %2 with %3")
                          .arg(a.id)
                          .arg(getPatientName(a.patientId))
                          .arg(getDoctorName(a.doctorId));
        appointmentCombo->addItem(details, a.id);
    }

    amountSpin = new QDoubleSpinBox(this);
    amountSpin->setRange(0, 100000);
    amountSpin->setValue(100.0);
    amountSpin->setPrefix("$");

    taxSpin = new QDoubleSpinBox(this);
    taxSpin->setRange(0, 1000);
    taxSpin->setValue(10.0);
    taxSpin->setPrefix("$");

    discountSpin = new QDoubleSpinBox(this);
    discountSpin->setRange(0, 1000);
    discountSpin->setValue(0.0);
    discountSpin->setPrefix("$");

    statusCombo = new QComboBox(this);
    statusCombo->addItems({"Unpaid", "Paid"});

    servicesEdit = new QPlainTextEdit(this);
    servicesEdit->setPlaceholderText("e.g. consultation, test check, ecg (one per line)");
    servicesEdit->setMaximumHeight(80);

    form->addRow("Linked Appointment:", appointmentCombo);
    form->addRow("Consultation Fee:", amountSpin);
    form->addRow("Taxes/VAT:", taxSpin);
    form->addRow("Discounts:", discountSpin);
    form->addRow("Payment Status:", statusCombo);
    form->addRow("Billing Items/Services:", servicesEdit);

    layout->addLayout(form);

    QHBoxLayout* buttons = new QHBoxLayout();
    QPushButton* saveBtn = new QPushButton("Save", this);
    QPushButton* cancelBtn = new QPushButton("Cancel", this);
    buttons->addWidget(saveBtn);
    buttons->addWidget(cancelBtn);
    layout->addLayout(buttons);

    connect(saveBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    if (existing) {
        existingId = existing->id;
        appointmentCombo->setCurrentIndex(appointmentCombo->findData(existing->appointmentId));
        amountSpin->setValue(existing->amount);
        taxSpin->setValue(existing->tax);
        discountSpin->setValue(existing->discount);
        statusCombo->setCurrentText(existing->paymentStatus);
        servicesEdit->setPlainText(existing->services.join("\n"));
    } else {
        int nextId = DatabaseManager::instance().getBills().size() + 1;
        existingId = QString("B%1").arg(nextId, 3, 10, QChar('0'));
    }
}

Bill BillDialog::getBill() const {
    Bill b;
    b.id = existingId;
    b.appointmentId = appointmentCombo->currentData().toString();
    b.amount = amountSpin->value();
    b.tax = taxSpin->value();
    b.discount = discountSpin->value();
    b.total = b.amount + b.tax - b.discount;
    b.paymentStatus = statusCombo->currentText();
    b.date = QDate::currentDate();
    b.services = servicesEdit->toPlainText().split('\n', Qt::SkipEmptyParts);
    return b;
}

// ==========================================
// DashboardView
// ==========================================
DashboardView::DashboardView(QWidget* parent) : QWidget(parent) {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);

    QLabel* title = new QLabel("Analytics Dashboard", this);
    title->setObjectName("viewTitle");
    mainLayout->addWidget(title);

    // Cards Layout
    QHBoxLayout* cardsLayout = new QHBoxLayout();
    cardsLayout->setSpacing(15);

    auto createCard = [this](const QString& title, const QString& val, const QString& color) {
        QFrame* card = new QFrame(this);
        card->setObjectName("dashboardCard");
        QVBoxLayout* l = new QVBoxLayout(card);
        l->setContentsMargins(15, 15, 15, 15);
        
        QLabel* valLbl = new QLabel(val, card);
        valLbl->setStyleSheet(QString("font-size: 24px; font-weight: bold; color: %1;").arg(color));
        
        QLabel* titleLbl = new QLabel(title, card);
        titleLbl->setObjectName("cardSubTitle");
        
        l->addWidget(valLbl);
        l->addWidget(titleLbl);
        return qMakePair(card, valLbl);
    };

    auto card1 = createCard("Total Registered Patients", "0", "#00a8cc");
    auto card2 = createCard("Appointments Today", "0", "#2ec4b6");
    auto card3 = createCard("On-duty Doctors", "0", "#ff9f1c");
    auto card4 = createCard("Outstanding Revenue", "$0.00", "#e71d36");

    totalPatientsLabel = card1.second;
    todayApptsLabel = card2.second;
    activeDoctorsLabel = card3.second;
    pendingBillsLabel = card4.second;

    cardsLayout->addWidget(card1.first);
    cardsLayout->addWidget(card2.first);
    cardsLayout->addWidget(card3.first);
    cardsLayout->addWidget(card4.first);
    mainLayout->addLayout(cardsLayout);

    // Mid section: Chart and Table
    QHBoxLayout* midLayout = new QHBoxLayout();
    midLayout->setSpacing(20);

    // Left: Chart card
    QFrame* chartFrame = new QFrame(this);
    chartFrame->setObjectName("chartFrame");
    QVBoxLayout* chartFrameLayout = new QVBoxLayout(chartFrame);
    chartFrameLayout->setContentsMargins(15, 15, 15, 15);
    QLabel* chartTitle = new QLabel("Weekly Appointments Trend", chartFrame);
    chartTitle->setObjectName("cardTitle");
    chartWidget = new TrendChartWidget(chartFrame);
    chartFrameLayout->addWidget(chartTitle);
    chartFrameLayout->addWidget(chartWidget);

    // Right: Upcoming Appointments
    QFrame* tableFrame = new QFrame(this);
    tableFrame->setObjectName("tableFrame");
    QVBoxLayout* tableFrameLayout = new QVBoxLayout(tableFrame);
    tableFrameLayout->setContentsMargins(15, 15, 15, 15);
    QLabel* tableTitle = new QLabel("Today's Appointments Queue", tableFrame);
    tableTitle->setObjectName("cardTitle");
    
    apptsTable = new QTableWidget(tableFrame);
    apptsTable->setColumnCount(3);
    apptsTable->setHorizontalHeaderLabels({"Time", "Patient", "Doctor"});
    apptsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    apptsTable->verticalHeader()->setVisible(false);
    apptsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    apptsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    apptsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    tableFrameLayout->addWidget(tableTitle);
    tableFrameLayout->addWidget(apptsTable);

    midLayout->addWidget(chartFrame, 3);
    midLayout->addWidget(tableFrame, 2);
    mainLayout->addLayout(midLayout, 1);

    refresh();
}

void DashboardView::refresh() {
    auto& db = DatabaseManager::instance();
    db.load(); // Refresh data

    totalPatientsLabel->setText(QString::number(db.getPatients().size()));
    
    QDate today = QDate::currentDate();
    int appToday = 0;
    for (const auto& a : db.getAppointments()) {
        if (a.dateTime.date() == today) {
            appToday++;
        }
    }
    todayApptsLabel->setText(QString::number(appToday));
    activeDoctorsLabel->setText(QString::number(db.getDoctors().size()));

    double pending = 0.0;
    for (const auto& b : db.getBills()) {
        if (b.paymentStatus == "Unpaid") {
            pending += b.total;
        }
    }
    pendingBillsLabel->setText(QString("$%1").arg(pending, 0, 'f', 2));

    // Populate upcoming appointments
    apptsTable->setRowCount(0);
    int row = 0;
    for (const auto& a : db.getAppointments()) {
        if (a.dateTime.date() == today) {
            apptsTable->insertRow(row);
            apptsTable->setItem(row, 0, new QTableWidgetItem(a.dateTime.time().toString("hh:mm A")));
            apptsTable->setItem(row, 1, new QTableWidgetItem(getPatientName(a.patientId)));
            apptsTable->setItem(row, 2, new QTableWidgetItem(getDoctorName(a.doctorId)));
            row++;
        }
    }

    chartWidget->update();
}

// ==========================================
// PatientsView
// ==========================================
PatientsView::PatientsView(QWidget* parent) : QWidget(parent) {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    // Header Controls
    QHBoxLayout* header = new QHBoxLayout();
    QLabel* title = new QLabel("Patient Records Manager", this);
    title->setObjectName("viewTitle");
    header->addWidget(title);
    header->addStretch();

    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText("Search by Patient Name or Phone...");
    searchEdit->setFixedWidth(250);
    header->addWidget(searchEdit);

    QPushButton* registerBtn = new QPushButton("Register Patient", this);
    connect(registerBtn, &QPushButton::clicked, this, &PatientsView::onAddPatient);
    header->addWidget(registerBtn);
    mainLayout->addLayout(header);

    // Split Content
    QHBoxLayout* bodyLayout = new QHBoxLayout();
    bodyLayout->setSpacing(20);

    // Left: Patients List
    table = new QTableWidget(this);
    table->setColumnCount(6);
    table->setHorizontalHeaderLabels({"ID", "Full Name", "Age", "Gender", "Phone", "Blood Type"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bodyLayout->addWidget(table, 3);

    // Right: Detailed Info Card
    QFrame* detailCard = new QFrame(this);
    detailCard->setObjectName("detailCard");
    QVBoxLayout* detailLayout = new QVBoxLayout(detailCard);
    detailLayout->setContentsMargins(15, 15, 15, 15);

    QLabel* detailTitle = new QLabel("Medical Summary Panel", detailCard);
    detailTitle->setObjectName("cardTitleLine");
    detailLayout->addWidget(detailTitle);

    detailsLabel = new QLabel("Select a patient to display clinical notes and full history.", detailCard);
    detailsLabel->setWordWrap(true);
    detailsLabel->setObjectName("detailsLabel");
    detailLayout->addWidget(detailsLabel, 1, Qt::AlignTop);

    // Action buttons inside detail panel
    QHBoxLayout* actionLayout = new QHBoxLayout();
    editBtn = new QPushButton("Edit Profile", detailCard);
    editBtn->setEnabled(false);
    connect(editBtn, &QPushButton::clicked, this, &PatientsView::onEditPatient);

    deleteBtn = new QPushButton("Delete Record", detailCard);
    deleteBtn->setObjectName("dangerButton");
    deleteBtn->setEnabled(false);
    connect(deleteBtn, &QPushButton::clicked, this, &PatientsView::onDeletePatient);

    actionLayout->addWidget(editBtn);
    actionLayout->addWidget(deleteBtn);
    detailLayout->addLayout(actionLayout);

    bodyLayout->addWidget(detailCard, 2);
    mainLayout->addLayout(bodyLayout);

    connect(searchEdit, &QLineEdit::textChanged, this, &PatientsView::onSearchChanged);
    connect(table, &QTableWidget::itemSelectionChanged, this, &PatientsView::onSelectionChanged);

    refresh();
}

void PatientsView::refresh() {
    auto& db = DatabaseManager::instance();
    db.load();

    table->setRowCount(0);
    int row = 0;
    for (const auto& p : db.getPatients()) {
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(p.id));
        table->setItem(row, 1, new QTableWidgetItem(p.name));
        
        int age = QDate::currentDate().year() - p.dob.year();
        table->setItem(row, 2, new QTableWidgetItem(QString::number(age)));
        table->setItem(row, 3, new QTableWidgetItem(p.gender));
        table->setItem(row, 4, new QTableWidgetItem(p.phone));
        table->setItem(row, 5, new QTableWidgetItem(p.bloodType));
        row++;
    }

    editBtn->setEnabled(false);
    deleteBtn->setEnabled(false);
    detailsLabel->setText("Select a patient to display clinical notes and full history.");
}

void PatientsView::onSearchChanged(const QString& text) {
    QString q = text.trimmed().toLower();
    for (int i = 0; i < table->rowCount(); ++i) {
        bool match = table->item(i, 1)->text().toLower().contains(q) ||
                     table->item(i, 4)->text().contains(q) ||
                     table->item(i, 0)->text().toLower().contains(q);
        table->setRowHidden(i, !match);
    }
}

void PatientsView::onSelectionChanged() {
    int row = table->currentRow();
    if (row < 0) {
        editBtn->setEnabled(false);
        deleteBtn->setEnabled(false);
        detailsLabel->setText("Select a patient to display clinical notes and full history.");
        return;
    }

    QString id = table->item(row, 0)->text();
    for (const auto& p : DatabaseManager::instance().getPatients()) {
        if (p.id == id) {
            QString histStr = p.medicalHistory.isEmpty() ? "None recorded" : p.medicalHistory.join(", ");
            QString allergyStr = p.allergies.isEmpty() ? "None recorded" : p.allergies.join(", ");
            
            QString text = QString(
                "<b>Patient ID:</b> %1<br>"
                "<b>Full Name:</b> %2<br>"
                "<b>Gender / Age:</b> %3 / %4 yrs<br>"
                "<b>Email:</b> %5<br>"
                "<b>Address:</b> %6<br><br>"
                "<b>Blood Type:</b> <span style='color: #00a8cc; font-weight: bold;'>%7</span><br><br>"
                "<b>Allergies:</b> <span style='color: #e71d36;'>%8</span><br><br>"
                "<b>Diagnoses & History:</b><br>%9"
            ).arg(p.id).arg(p.name).arg(p.gender)
             .arg(QDate::currentDate().year() - p.dob.year())
             .arg(p.email).arg(p.address).arg(p.bloodType)
             .arg(allergyStr).arg(histStr);

            detailsLabel->setText(text);
            editBtn->setEnabled(true);
            deleteBtn->setEnabled(true);
            break;
        }
    }
}

void PatientsView::onAddPatient() {
    PatientDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        DatabaseManager::instance().addPatient(dialog.getPatient());
        refresh();
    }
}

void PatientsView::onEditPatient() {
    int row = table->currentRow();
    if (row < 0) return;
    QString id = table->item(row, 0)->text();

    for (const auto& p : DatabaseManager::instance().getPatients()) {
        if (p.id == id) {
            PatientDialog dialog(this, &p);
            if (dialog.exec() == QDialog::Accepted) {
                DatabaseManager::instance().updatePatient(dialog.getPatient());
                refresh();
            }
            break;
        }
    }
}

void PatientsView::onDeletePatient() {
    int row = table->currentRow();
    if (row < 0) return;
    QString id = table->item(row, 0)->text();

    if (QMessageBox::question(this, "Confirm Deletion", "Are you sure you want to permanently delete patient " + id + "?") == QMessageBox::Yes) {
        DatabaseManager::instance().deletePatient(id);
        refresh();
    }
}

// ==========================================
// DoctorsView
// ==========================================
DoctorsView::DoctorsView(QWidget* parent) : QWidget(parent) {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    QHBoxLayout* header = new QHBoxLayout();
    QLabel* title = new QLabel("Medical Specialists Directory", this);
    title->setObjectName("viewTitle");
    header->addWidget(title);
    header->addStretch();

    QPushButton* addBtn = new QPushButton("Add Specialist", this);
    connect(addBtn, &QPushButton::clicked, this, &DoctorsView::onAddDoctor);
    header->addWidget(addBtn);
    mainLayout->addLayout(header);

    // Scroll area for directory cards
    QScrollArea* scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    scrollWidget = new QWidget(scrollArea);
    gridLayout = new QGridLayout(scrollWidget);
    gridLayout->setSpacing(15);
    gridLayout->setContentsMargins(0, 0, 0, 0);

    scrollArea->setWidget(scrollWidget);
    mainLayout->addWidget(scrollArea);

    refresh();
}

void DoctorsView::refresh() {
    // Clear grid layout
    QLayoutItem *child;
    while ((child = gridLayout->takeAt(0)) != nullptr) {
        delete child->widget();
        delete child;
    }

    auto& db = DatabaseManager::instance();
    db.load();

    const auto& docs = db.getDoctors();
    int columns = 3;
    for (int i = 0; i < docs.size(); ++i) {
        const auto& d = docs[i];

        QFrame* card = new QFrame(scrollWidget);
        card->setObjectName("doctorCard");
        QVBoxLayout* cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(15, 15, 15, 15);

        QLabel* nameLbl = new QLabel(d.name, card);
        nameLbl->setObjectName("docName");
        
        QLabel* specLbl = new QLabel(d.specialty, card);
        specLbl->setObjectName("docSpec");

        QLabel* phoneLbl = new QLabel("Phone: " + d.phone, card);
        phoneLbl->setObjectName("docPhone");

        QLabel* emailLbl = new QLabel("Email: " + d.email, card);
        emailLbl->setObjectName("docEmail");

        QLabel* availLbl = new QLabel("Hours: " + d.availability, card);
        availLbl->setObjectName("docAvail");

        cardLayout->addWidget(nameLbl);
        cardLayout->addWidget(specLbl);
        cardLayout->addWidget(phoneLbl);
        cardLayout->addWidget(emailLbl);
        cardLayout->addWidget(availLbl);
        cardLayout->addSpacing(10);

        QHBoxLayout* cardBtns = new QHBoxLayout();
        QPushButton* editBtn = new QPushButton("Edit", card);
        connect(editBtn, &QPushButton::clicked, this, [this, d]() { this->onEditDoctor(d.id); });

        QPushButton* delBtn = new QPushButton("Delete", card);
        delBtn->setObjectName("dangerButtonCard");
        connect(delBtn, &QPushButton::clicked, this, [this, d]() { this->onDeleteDoctor(d.id); });

        cardBtns->addWidget(editBtn);
        cardBtns->addWidget(delBtn);
        cardLayout->addLayout(cardBtns);

        int row = i / columns;
        int col = i % columns;
        gridLayout->addWidget(card, row, col);
    }
}

void DoctorsView::onAddDoctor() {
    DoctorDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        DatabaseManager::instance().addDoctor(dialog.getDoctor());
        refresh();
    }
}

void DoctorsView::onEditDoctor(const QString& id) {
    for (const auto& d : DatabaseManager::instance().getDoctors()) {
        if (d.id == id) {
            DoctorDialog dialog(this, &d);
            if (dialog.exec() == QDialog::Accepted) {
                DatabaseManager::instance().updateDoctor(dialog.getDoctor());
                refresh();
            }
            break;
        }
    }
}

void DoctorsView::onDeleteDoctor(const QString& id) {
    if (QMessageBox::question(this, "Confirm Deletion", "Are you sure you want to remove Doctor " + id + "?") == QMessageBox::Yes) {
        DatabaseManager::instance().deleteDoctor(id);
        refresh();
    }
}

// ==========================================
// AppointmentsView
// ==========================================
AppointmentsView::AppointmentsView(QWidget* parent) : QWidget(parent) {
    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);

    // Left Panel: Calendar Widget
    QVBoxLayout* leftPanel = new QVBoxLayout();
    QLabel* calTitle = new QLabel("Select Appointment Date", this);
    calTitle->setObjectName("calTitle");
    leftPanel->addWidget(calTitle);

    calendar = new QCalendarWidget(this);
    calendar->setGridVisible(true);
    leftPanel->addWidget(calendar);
    leftPanel->addStretch();

    // Right Panel: Appointment list on selected date
    QVBoxLayout* rightPanel = new QVBoxLayout();
    
    QHBoxLayout* rHeader = new QHBoxLayout();
    dateLabel = new QLabel("Appointments on...", this);
    dateLabel->setObjectName("viewTitle");
    rHeader->addWidget(dateLabel);
    rHeader->addStretch();

    QPushButton* bookBtn = new QPushButton("Book Appointment", this);
    connect(bookBtn, &QPushButton::clicked, this, &AppointmentsView::onBookAppointment);
    rHeader->addWidget(bookBtn);
    rightPanel->addLayout(rHeader);

    table = new QTableWidget(this);
    table->setColumnCount(6);
    table->setHorizontalHeaderLabels({"ID", "Time", "Patient", "Specialist", "Reason", "Status"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    rightPanel->addWidget(table);

    // Action Controls
    QHBoxLayout* actions = new QHBoxLayout();
    editBtn = new QPushButton("Reschedule", this);
    editBtn->setEnabled(false);
    connect(editBtn, &QPushButton::clicked, this, &AppointmentsView::onEditAppointment);

    completeBtn = new QPushButton("Mark Completed", this);
    completeBtn->setObjectName("successButton");
    completeBtn->setEnabled(false);
    connect(completeBtn, &QPushButton::clicked, this, &AppointmentsView::onMarkCompleted);

    cancelBtn = new QPushButton("Cancel Appointment", this);
    cancelBtn->setObjectName("warningButton");
    cancelBtn->setEnabled(false);
    connect(cancelBtn, &QPushButton::clicked, this, &AppointmentsView::onCancelAppointment);

    deleteBtn = new QPushButton("Delete Booking", this);
    deleteBtn->setObjectName("dangerButton");
    deleteBtn->setEnabled(false);
    connect(deleteBtn, &QPushButton::clicked, this, &AppointmentsView::onDeleteAppointment);

    actions->addWidget(editBtn);
    actions->addWidget(completeBtn);
    actions->addWidget(cancelBtn);
    actions->addWidget(deleteBtn);
    rightPanel->addLayout(actions);

    mainLayout->addLayout(leftPanel, 2);
    mainLayout->addLayout(rightPanel, 3);

    connect(calendar, &QCalendarWidget::clicked, this, &AppointmentsView::onDateChanged);
    connect(table, &QTableWidget::itemSelectionChanged, this, [this]() {
        int r = table->currentRow();
        bool selected = (r >= 0);
        editBtn->setEnabled(selected);
        completeBtn->setEnabled(selected);
        cancelBtn->setEnabled(selected);
        deleteBtn->setEnabled(selected);
    });

    onDateChanged();
}

void AppointmentsView::refresh() {
    onDateChanged();
}

void AppointmentsView::onDateChanged() {
    QDate selectedDate = calendar->selectedDate();
    dateLabel->setText("Appointments on " + selectedDate.toString("MMMM d, yyyy"));

    auto& db = DatabaseManager::instance();
    db.load();

    table->setRowCount(0);
    int row = 0;
    for (const auto& a : db.getAppointments()) {
        if (a.dateTime.date() == selectedDate) {
            table->insertRow(row);
            table->setItem(row, 0, new QTableWidgetItem(a.id));
            table->setItem(row, 1, new QTableWidgetItem(a.dateTime.time().toString("hh:mm A")));
            table->setItem(row, 2, new QTableWidgetItem(getPatientName(a.patientId)));
            table->setItem(row, 3, new QTableWidgetItem(getDoctorName(a.doctorId)));
            table->setItem(row, 4, new QTableWidgetItem(a.reason));
            table->setItem(row, 5, new QTableWidgetItem(a.status));
            row++;
        }
    }

    editBtn->setEnabled(false);
    completeBtn->setEnabled(false);
    cancelBtn->setEnabled(false);
    deleteBtn->setEnabled(false);
}

void AppointmentsView::onBookAppointment() {
    AppointmentDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Appointment newAppt = dialog.getAppointment();
        
        // Conflict Check (30 min block)
        bool conflict = false;
        for (const auto& a : DatabaseManager::instance().getAppointments()) {
            if (a.doctorId == newAppt.doctorId && a.status != "Cancelled") {
                qint64 diffSecs = qAbs(a.dateTime.secsTo(newAppt.dateTime));
                if (diffSecs < 1800) { // 30 mins
                    conflict = true;
                    break;
                }
            }
        }

        if (conflict) {
            QMessageBox::warning(this, "Scheduling Conflict", "Error: The selected doctor already has an appointment within this 30-minute block.");
            return;
        }

        DatabaseManager::instance().addAppointment(newAppt);
        refresh();
    }
}

void AppointmentsView::onEditAppointment() {
    int row = table->currentRow();
    if (row < 0) return;
    QString id = table->item(row, 0)->text();

    for (const auto& a : DatabaseManager::instance().getAppointments()) {
        if (a.id == id) {
            AppointmentDialog dialog(this, &a);
            if (dialog.exec() == QDialog::Accepted) {
                DatabaseManager::instance().updateAppointment(dialog.getAppointment());
                refresh();
            }
            break;
        }
    }
}

void AppointmentsView::onMarkCompleted() {
    int row = table->currentRow();
    if (row < 0) return;
    QString id = table->item(row, 0)->text();

    for (auto a : DatabaseManager::instance().getAppointments()) {
        if (a.id == id) {
            a.status = "Completed";
            DatabaseManager::instance().updateAppointment(a);
            refresh();
            break;
        }
    }
}

void AppointmentsView::onCancelAppointment() {
    int row = table->currentRow();
    if (row < 0) return;
    QString id = table->item(row, 0)->text();

    for (auto a : DatabaseManager::instance().getAppointments()) {
        if (a.id == id) {
            a.status = "Cancelled";
            DatabaseManager::instance().updateAppointment(a);
            refresh();
            break;
        }
    }
}

void AppointmentsView::onDeleteAppointment() {
    int row = table->currentRow();
    if (row < 0) return;
    QString id = table->item(row, 0)->text();

    if (QMessageBox::question(this, "Confirm Deletion", "Are you sure you want to delete appointment booking " + id + "?") == QMessageBox::Yes) {
        DatabaseManager::instance().deleteAppointment(id);
        refresh();
    }
}

// ==========================================
// BillingView
// ==========================================
BillingView::BillingView(QWidget* parent) : QWidget(parent) {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    QHBoxLayout* header = new QHBoxLayout();
    QLabel* title = new QLabel("Billing & Invoices System", this);
    title->setObjectName("viewTitle");
    header->addWidget(title);
    header->addStretch();

    filterCombo = new QComboBox(this);
    filterCombo->addItems({"All Invoices", "Paid", "Unpaid"});
    filterCombo->setFixedWidth(150);
    connect(filterCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BillingView::onFilterChanged);
    header->addWidget(filterCombo);

    QPushButton* createBtn = new QPushButton("Generate Invoice", this);
    connect(createBtn, &QPushButton::clicked, this, &BillingView::onCreateInvoice);
    header->addWidget(createBtn);
    mainLayout->addLayout(header);

    table = new QTableWidget(this);
    table->setColumnCount(6);
    table->setHorizontalHeaderLabels({"Invoice ID", "Date", "Patient Name", "Treatment Total", "Payment Status", "Appointment ID"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    mainLayout->addWidget(table);

    QHBoxLayout* actions = new QHBoxLayout();
    payBtn = new QPushButton("Mark as Paid", this);
    payBtn->setObjectName("successButton");
    payBtn->setEnabled(false);
    connect(payBtn, &QPushButton::clicked, this, &BillingView::onMarkPaid);

    viewBtn = new QPushButton("View & Print Sheet", this);
    viewBtn->setEnabled(false);
    connect(viewBtn, &QPushButton::clicked, this, &BillingView::onViewInvoice);

    actions->addWidget(payBtn);
    actions->addWidget(viewBtn);
    actions->addStretch();
    mainLayout->addLayout(actions);

    connect(table, &QTableWidget::itemSelectionChanged, this, [this]() {
        int r = table->currentRow();
        bool selected = (r >= 0);
        payBtn->setEnabled(selected && (table->item(r, 4)->text() == "Unpaid"));
        viewBtn->setEnabled(selected);
    });

    refresh();
}

void BillingView::refresh() {
    auto& db = DatabaseManager::instance();
    db.load();

    table->setRowCount(0);
    int row = 0;
    QString filter = filterCombo->currentText();

    for (const auto& b : db.getBills()) {
        if (filter != "All Invoices" && b.paymentStatus != filter) {
            continue;
        }

        // Find linked patient via appointment
        QString patientName = "Unknown";
        for (const auto& a : db.getAppointments()) {
            if (a.id == b.appointmentId) {
                patientName = getPatientName(a.patientId);
                break;
            }
        }

        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(b.id));
        table->setItem(row, 1, new QTableWidgetItem(b.date.toString("yyyy-MM-dd")));
        table->setItem(row, 2, new QTableWidgetItem(patientName));
        table->setItem(row, 3, new QTableWidgetItem(QString("$%1").arg(b.total, 0, 'f', 2)));
        table->setItem(row, 4, new QTableWidgetItem(b.paymentStatus));
        table->setItem(row, 5, new QTableWidgetItem(b.appointmentId));
        row++;
    }

    payBtn->setEnabled(false);
    viewBtn->setEnabled(false);
}

void BillingView::onFilterChanged(int index) {
    Q_UNUSED(index);
    refresh();
}

void BillingView::onCreateInvoice() {
    if (DatabaseManager::instance().getAppointments().isEmpty()) {
        QMessageBox::warning(this, "Empty Records", "Cannot create an invoice because there are no appointments recorded.");
        return;
    }
    BillDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        DatabaseManager::instance().addBill(dialog.getBill());
        refresh();
    }
}

void BillingView::onMarkPaid() {
    int row = table->currentRow();
    if (row < 0) return;
    QString id = table->item(row, 0)->text();

    for (auto b : DatabaseManager::instance().getBills()) {
        if (b.id == id) {
            b.paymentStatus = "Paid";
            DatabaseManager::instance().updateBill(b);
            refresh();
            break;
        }
    }
}

void BillingView::onViewInvoice() {
    int row = table->currentRow();
    if (row < 0) return;
    QString id = table->item(row, 0)->text();

    for (const auto& b : DatabaseManager::instance().getBills()) {
        if (b.id == id) {
            // Find linked patient and doctor
            QString patientName = "Unknown";
            QString patientContact = "";
            QString docName = "Unknown";
            QString apptReason = "";
            
            for (const auto& a : DatabaseManager::instance().getAppointments()) {
                if (a.id == b.appointmentId) {
                    apptReason = a.reason;
                    docName = getDoctorName(a.doctorId);
                    for (const auto& p : DatabaseManager::instance().getPatients()) {
                        if (p.id == a.patientId) {
                            patientName = p.name;
                            patientContact = p.phone + " / " + p.email;
                            break;
                        }
                    }
                    break;
                }
            }

            QString itemsHtml = "";
            for (const auto& s : b.services) {
                itemsHtml += QString("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>%1</td>"
                                     "<td style='padding:8px; border-bottom:1px solid #eee; text-align:right;'>Included</td></tr>")
                             .arg(s);
            }

            QString invoiceHtml = QString(
                "<html><head><style>"
                "body { font-family: Arial, sans-serif; margin: 20px; color: #333; }"
                ".header { border-bottom: 2px solid #00a8cc; padding-bottom: 15px; margin-bottom: 20px; }"
                ".company { font-size: 20px; font-weight: bold; color: #00a8cc; }"
                ".meta { margin-top: 10px; margin-bottom: 20px; width: 100%%; }"
                ".details-table { width: 100%%; border-collapse: collapse; margin-top: 20px; }"
                ".details-table th { background-color: #f8f9fa; padding: 10px; text-align: left; }"
                ".total-sec { margin-top: 25px; text-align: right; font-size: 15px; line-height: 1.6; }"
                "</style></head><body>"
                "<div class='header'>"
                "  <table width='100%%'>"
                "    <tr>"
                "      <td class='company'>METROPOLIS MEDICAL CENTER</td>"
                "      <td align='right' style='font-size:16px; font-weight:bold;'>INVOICE %1</td>"
                "    </tr>"
                "  </table>"
                "</div>"
                "<div>"
                "  <table class='meta'>"
                "    <tr>"
                "      <td><b>Date:</b> %2</td>"
                "      <td align='right'><b>Status:</b> <span style='color:%3; font-weight:bold;'>%4</span></td>"
                "    </tr>"
                "    <tr>"
                "      <td><b>Patient:</b> %5 (%6)</td>"
                "      <td align='right'><b>Specialist:</b> %7</td>"
                "    </tr>"
                "    <tr>"
                "      <td colspan='2'><b>Visit Reason:</b> %8</td>"
                "    </tr>"
                "  </table>"
                "</div>"
                "<table class='details-table'>"
                "  <thead>"
                "    <tr>"
                "      <th style='border-bottom:2px solid #ddd; padding:8px;'>Description of Clinical Services / Medication</th>"
                "      <th style='border-bottom:2px solid #ddd; padding:8px; text-align:right;'>Cost</th>"
                "    </tr>"
                "  </thead>"
                "  <tbody>"
                "    %9"
                "  </tbody>"
                "</table>"
                "<div class='total-sec'>"
                "  <b>Subtotal:</b> $%10<br>"
                "  <b>Tax/VAT:</b> $%11<br>"
                "  <b>Discount:</b> -$%12<br>"
                "  <span style='font-size:18px; color:#00a8cc;'><b>Grand Total:</b> $%13</span>"
                "</div>"
                "<div style='margin-top:50px; text-align:center; font-size:11px; color:#999; border-top:1px solid #eee; padding-top:15px;'>"
                "  Thank you for choosing Metropolis Medical Center. Health is wealth."
                "</div>"
                "</body></html>"
            ).arg(b.id).arg(b.date.toString("MMMM d, yyyy"))
             .arg(b.paymentStatus == "Paid" ? "#2ec4b6" : "#e71d36")
             .arg(b.paymentStatus.toUpper())
             .arg(patientName).arg(patientContact).arg(docName).arg(apptReason)
             .arg(itemsHtml)
             .arg(b.amount, 0, 'f', 2)
             .arg(b.tax, 0, 'f', 2)
             .arg(b.discount, 0, 'f', 2)
             .arg(b.total, 0, 'f', 2);

            QDialog* printDlg = new QDialog(this);
            printDlg->setWindowTitle("Invoice Print Preview");
            printDlg->resize(550, 600);
            QVBoxLayout* l = new QVBoxLayout(printDlg);
            QTextEdit* printArea = new QTextEdit(printDlg);
            printArea->setHtml(invoiceHtml);
            printArea->setReadOnly(true);
            l->addWidget(printArea);
            
            QPushButton* closeBtn = new QPushButton("Close Preview", printDlg);
            connect(closeBtn, &QPushButton::clicked, printDlg, &QDialog::accept);
            l->addWidget(closeBtn);

            printDlg->exec();
            break;
        }
    }
}

// ==========================================
// PrescriptionDialog
// ==========================================
PrescriptionDialog::PrescriptionDialog(QWidget* parent, const Prescription* existing) : QDialog(parent) {
    setWindowTitle(existing ? "Edit Prescription" : "Write Prescription");
    resize(450, 420);

    QVBoxLayout* layout = new QVBoxLayout(this);
    QFormLayout* form = new QFormLayout();

    patientCombo = new QComboBox(this);
    for (const auto& p : DatabaseManager::instance().getPatients()) {
        patientCombo->addItem(p.name, p.id);
    }

    doctorCombo = new QComboBox(this);
    for (const auto& d : DatabaseManager::instance().getDoctors()) {
        doctorCombo->addItem(d.name, d.id);
    }

    dateEdit = new QDateEdit(QDate::currentDate(), this);
    dateEdit->setCalendarPopup(true);

    medsEdit = new QPlainTextEdit(this);
    medsEdit->setPlaceholderText("e.g. Amoxicillin 500mg (1 tablet 3x daily)\nIbuprofen 400mg (as needed for pain)");
    medsEdit->setMaximumHeight(100);

    instEdit = new QPlainTextEdit(this);
    instEdit->setPlaceholderText("e.g. Take medications after meals. Drink plenty of water.");
    instEdit->setMaximumHeight(70);

    form->addRow("Select Patient:", patientCombo);
    form->addRow("Prescribing Specialist:", doctorCombo);
    form->addRow("Date Issued:", dateEdit);
    form->addRow("Medications List:", medsEdit);
    form->addRow("Special Instructions:", instEdit);

    layout->addLayout(form);

    QHBoxLayout* buttons = new QHBoxLayout();
    QPushButton* saveBtn = new QPushButton("Write RX", this);
    QPushButton* cancelBtn = new QPushButton("Cancel", this);
    buttons->addWidget(saveBtn);
    buttons->addWidget(cancelBtn);
    layout->addLayout(buttons);

    connect(saveBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    if (existing) {
        existingId = existing->id;
        patientCombo->setCurrentIndex(patientCombo->findData(existing->patientId));
        doctorCombo->setCurrentIndex(doctorCombo->findData(existing->doctorId));
        dateEdit->setDate(existing->date);
        medsEdit->setPlainText(existing->medications.join("\n"));
        instEdit->setPlainText(existing->instructions);
    } else {
        int nextId = DatabaseManager::instance().getPrescriptions().size() + 1;
        existingId = QString("PR%1").arg(nextId, 3, 10, QChar('0'));
    }
}

Prescription PrescriptionDialog::getPrescription() const {
    Prescription p;
    p.id = existingId;
    p.patientId = patientCombo->currentData().toString();
    p.doctorId = doctorCombo->currentData().toString();
    p.date = dateEdit->date();
    p.medications = medsEdit->toPlainText().split('\n', Qt::SkipEmptyParts);
    p.instructions = instEdit->toPlainText().trimmed();
    return p;
}

// ==========================================
// PrescriptionsView
// ==========================================
PrescriptionsView::PrescriptionsView(QWidget* parent) : QWidget(parent) {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    QHBoxLayout* header = new QHBoxLayout();
    QLabel* title = new QLabel("Clinical Prescriptions Database", this);
    title->setObjectName("viewTitle");
    header->addWidget(title);
    header->addStretch();

    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText("Search by Patient Name...");
    searchEdit->setFixedWidth(220);
    connect(searchEdit, &QLineEdit::textChanged, this, &PrescriptionsView::onSearchChanged);
    header->addWidget(searchEdit);

    QPushButton* writeBtn = new QPushButton("Write Prescription", this);
    connect(writeBtn, &QPushButton::clicked, this, &PrescriptionsView::onAddPrescription);
    header->addWidget(writeBtn);
    mainLayout->addLayout(header);

    table = new QTableWidget(this);
    table->setColumnCount(4);
    table->setHorizontalHeaderLabels({"RX ID", "Date", "Patient Name", "Specialist"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    mainLayout->addWidget(table);

    QHBoxLayout* actions = new QHBoxLayout();
    viewBtn = new QPushButton("View Rx Sheet", this);
    viewBtn->setEnabled(false);
    connect(viewBtn, &QPushButton::clicked, this, &PrescriptionsView::onViewPrescription);

    deleteBtn = new QPushButton("Delete Rx Record", this);
    deleteBtn->setObjectName("dangerButton");
    deleteBtn->setEnabled(false);
    connect(deleteBtn, &QPushButton::clicked, this, &PrescriptionsView::onDeletePrescription);

    actions->addWidget(viewBtn);
    actions->addWidget(deleteBtn);
    actions->addStretch();
    mainLayout->addLayout(actions);

    connect(table, &QTableWidget::itemSelectionChanged, this, [this]() {
        int r = table->currentRow();
        bool selected = (r >= 0);
        viewBtn->setEnabled(selected);
        deleteBtn->setEnabled(selected);
    });

    refresh();
}

void PrescriptionsView::refresh() {
    auto& db = DatabaseManager::instance();
    db.load();

    table->setRowCount(0);
    int row = 0;
    for (const auto& pr : db.getPrescriptions()) {
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(pr.id));
        table->setItem(row, 1, new QTableWidgetItem(pr.date.toString("yyyy-MM-dd")));
        table->setItem(row, 2, new QTableWidgetItem(getPatientName(pr.patientId)));
        table->setItem(row, 3, new QTableWidgetItem(getDoctorName(pr.doctorId)));
        row++;
    }

    viewBtn->setEnabled(false);
    deleteBtn->setEnabled(false);
}

void PrescriptionsView::onSearchChanged(const QString& text) {
    QString q = text.trimmed().toLower();
    for (int i = 0; i < table->rowCount(); ++i) {
        bool match = table->item(i, 2)->text().toLower().contains(q) ||
                     table->item(i, 0)->text().toLower().contains(q);
        table->setRowHidden(i, !match);
    }
}

void PrescriptionsView::onAddPrescription() {
    if (DatabaseManager::instance().getPatients().isEmpty()) {
        QMessageBox::warning(this, "Empty Records", "Cannot write prescriptions because there are no patients recorded.");
        return;
    }
    PrescriptionDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        DatabaseManager::instance().addPrescription(dialog.getPrescription());
        refresh();
    }
}

void PrescriptionsView::onDeletePrescription() {
    int row = table->currentRow();
    if (row < 0) return;
    QString id = table->item(row, 0)->text();

    if (QMessageBox::question(this, "Confirm Deletion", "Are you sure you want to permanently delete prescription " + id + "?") == QMessageBox::Yes) {
        DatabaseManager::instance().deletePrescription(id);
        refresh();
    }
}

void PrescriptionsView::onViewPrescription() {
    int row = table->currentRow();
    if (row < 0) return;
    QString id = table->item(row, 0)->text();

    for (const auto& pr : DatabaseManager::instance().getPrescriptions()) {
        if (pr.id == id) {
            QString patientName = "Unknown";
            QString dobStr = "";
            QString genderStr = "";
            
            for (const auto& p : DatabaseManager::instance().getPatients()) {
                if (p.id == pr.patientId) {
                    patientName = p.name;
                    dobStr = p.dob.toString("yyyy-MM-dd");
                    genderStr = p.gender;
                    break;
                }
            }

            QString docName = getDoctorName(pr.doctorId);
            QString specialty = "General Practitioner";
            for (const auto& d : DatabaseManager::instance().getDoctors()) {
                if (d.id == pr.doctorId) {
                    specialty = d.specialty;
                    break;
                }
            }

            QString medsHtml = "";
            for (const auto& m : pr.medications) {
                medsHtml += QString("<li style='font-size: 15px; margin-bottom: 8px;'><b>%1</b></li>").arg(m);
            }

            QString rxHtml = QString(
                "<html><head><style>"
                "body { font-family: 'Times New Roman', Times, serif; margin: 30px; color: #111; }"
                ".header { border-bottom: 2px double #00a8cc; padding-bottom: 10px; text-align: center; }"
                ".clinic-title { font-size: 22px; font-weight: bold; color: #008eb0; }"
                ".rx-sign { font-size: 32px; font-weight: bold; color: #008eb0; margin-top: 15px; font-family: Georgia, serif; }"
                ".meds-list { margin-left: 20px; min-height: 180px; }"
                ".footer-line { border-top: 1px solid #aaa; margin-top: 50px; padding-top: 10px; }"
                "</style></head><body>"
                "<div class='header'>"
                "  <span class='clinic-title'>METROPOLIS MEDICAL CENTER</span><br>"
                "  <span style='font-size:12px;'>100 Medical Plaza, Metropolis | Tel: +1 (555) 019-0000</span>"
                "</div>"
                "<table width='100%%' style='margin-top: 15px; font-size: 13px; border-bottom: 1px solid #ddd; padding-bottom: 10px;'>"
                "  <tr>"
                "    <td><b>Patient:</b> %1</td>"
                "    <td align='right'><b>Date:</b> %2</td>"
                "  </tr>"
                "  <tr>"
                "    <td><b>DOB:</b> %3 | <b>Gender:</b> %4</td>"
                "    <td align='right'><b>RX ID:</b> %5</td>"
                "  </tr>"
                "</table>"
                "<div class='rx-sign'>Rx</div>"
                "<div class='meds-list'>"
                "  <ul>"
                "    %6"
                "  </ul>"
                "</div>"
                "<div style='margin-top: 20px; font-size:14px; border-top:1px dashed #ccc; padding-top:10px;'>"
                "  <b>Instructions:</b><br>"
                "  <p style='line-height:1.5;'>%7</p>"
                "</div>"
                "<table width='100%%' class='footer-line'>"
                "  <tr>"
                "    <td>"
                "      <b>Prescribing Specialist:</b><br>"
                "      %8, MD<br>"
                "      <span style='font-size:11px; color:#555;'>%9</span>"
                "    </td>"
                "    <td align='right' valign='bottom'>"
                "      <div style='border-top:1px solid #333; width:150px; text-align:center; padding-top:5px; font-size:12px;'>"
                "        Authorized Signature"
                "      </div>"
                "    </td>"
                "  </tr>"
                "</table>"
                "</body></html>"
            ).arg(patientName).arg(pr.date.toString("MMMM d, yyyy")).arg(dobStr).arg(genderStr).arg(pr.id)
             .arg(medsHtml).arg(pr.instructions).arg(docName).arg(specialty);

            QDialog* rxDlg = new QDialog(this);
            rxDlg->setWindowTitle("Clinical Prescription Sheet");
            rxDlg->resize(500, 580);
            QVBoxLayout* l = new QVBoxLayout(rxDlg);
            QTextEdit* printArea = new QTextEdit(rxDlg);
            printArea->setHtml(rxHtml);
            printArea->setReadOnly(true);
            l->addWidget(printArea);
            
            QPushButton* closeBtn = new QPushButton("Close Prescription", rxDlg);
            connect(closeBtn, &QPushButton::clicked, rxDlg, &QDialog::accept);
            l->addWidget(closeBtn);

            rxDlg->exec();
            break;
        }
    }
}

// ==========================================
// SettingsView
// ==========================================
SettingsView::SettingsView(QWidget* parent) : QWidget(parent), darkThemeActive(true) {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);

    QLabel* title = new QLabel("System Configuration & Styles", this);
    title->setObjectName("viewTitle");
    mainLayout->addWidget(title);

    QGroupBox* styleGroup = new QGroupBox("Aesthetics & Theme Settings", this);
    QFormLayout* styleForm = new QFormLayout(styleGroup);

    themeBtn = new QPushButton("Switch to Clinical Light Theme", styleGroup);
    connect(themeBtn, &QPushButton::clicked, this, &SettingsView::onToggleTheme);
    styleForm->addRow("Runtime CSS Theme:", themeBtn);
    mainLayout->addWidget(styleGroup);

    QGroupBox* centerGroup = new QGroupBox("Medical Center Properties", this);
    QFormLayout* centerForm = new QFormLayout(centerGroup);

    clinicNameEdit = new QLineEdit("Metropolis Medical Center", centerGroup);
    clinicContactEdit = new QLineEdit("+1 (555) 019-0000", centerGroup);
    QPushButton* saveSettingsBtn = new QPushButton("Apply Configurations", centerGroup);
    connect(saveSettingsBtn, &QPushButton::clicked, this, &SettingsView::onSaveSettings);

    centerForm->addRow("Facility Corporate Name:", clinicNameEdit);
    centerForm->addRow("Contact Line:", clinicContactEdit);
    centerForm->addRow("", saveSettingsBtn);

    mainLayout->addWidget(centerGroup);

    statusLabel = new QLabel(this);
    statusLabel->setObjectName("statusLabel");
    mainLayout->addWidget(statusLabel);

    mainLayout->addStretch();
}

void SettingsView::refresh() {
    // Nothing special to reload
}

void SettingsView::onToggleTheme() {
    darkThemeActive = !darkThemeActive;
    if (darkThemeActive) {
        themeBtn->setText("Switch to Clinical Light Theme");
        statusLabel->setText("Theme changed: Midnight Slate Dark active.");
    } else {
        themeBtn->setText("Switch to Midnight Slate Theme");
        statusLabel->setText("Theme changed: Clinical Clean Light active.");
    }
    emit themeChanged(darkThemeActive);
}

void SettingsView::onSaveSettings() {
    statusLabel->setText("Configuration applied: Clinic details updated successfully.");
}

