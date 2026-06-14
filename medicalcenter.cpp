#include "medicalcenter.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>

MedicalCenter::MedicalCenter(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    applyStylesheet(true); // Default to dark theme
}

void MedicalCenter::setupUI()
{
    setWindowTitle("Metropolis Medical Center System");
    resize(1200, 750);

    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Left Panel (Sidebar Container)
    QWidget* sidebarContainer = new QWidget(centralWidget);
    sidebarContainer->setFixedWidth(240);
    sidebarContainer->setObjectName("sidebarContainer");
    
    QVBoxLayout* sidebarLayout = new QVBoxLayout(sidebarContainer);
    sidebarLayout->setContentsMargins(0, 0, 0, 0);
    sidebarLayout->setSpacing(0);

    // Sidebar Logo Header
    QLabel* logoLabel = new QLabel("🏥 METROPOLIS\n   MEDICAL CENTER", sidebarContainer);
    logoLabel->setObjectName("logoLabel");
    logoLabel->setStyleSheet(
        "font-size: 16px;"
        "font-weight: bold;"
        "padding: 20px;"
        "border-bottom: 1px solid #1f1f2a;"
    );
    sidebarLayout->addWidget(logoLabel);

    // Navigation List
    sidebar = new QListWidget(sidebarContainer);
    sidebar->addItem("   Dashboard");
    sidebar->addItem("   Patients");
    sidebar->addItem("   Doctors");
    sidebar->addItem("   Appointments");
    sidebar->addItem("   Billing");
    sidebar->addItem("   Prescriptions");
    sidebar->addItem("   Settings");
    sidebarLayout->addWidget(sidebar);

    // Footer info
    QLabel* footerLabel = new QLabel("v1.0.0 Stable", sidebarContainer);
    footerLabel->setObjectName("footerLabel");
    footerLabel->setStyleSheet("padding: 15px; font-size: 11px;");
    sidebarLayout->addWidget(footerLabel, 0, Qt::AlignCenter);

    mainLayout->addWidget(sidebarContainer);

    // Right Panel (Stack)
    stack = new QStackedWidget(centralWidget);
    
    dashboardView = new DashboardView(stack);
    patientsView = new PatientsView(stack);
    doctorsView = new DoctorsView(stack);
    appointmentsView = new AppointmentsView(stack);
    billingView = new BillingView(stack);
    prescriptionsView = new PrescriptionsView(stack);
    settingsView = new SettingsView(stack);

    stack->addWidget(dashboardView);      // Index 0
    stack->addWidget(patientsView);       // Index 1
    stack->addWidget(doctorsView);        // Index 2
    stack->addWidget(appointmentsView);   // Index 3
    stack->addWidget(billingView);        // Index 4
    stack->addWidget(prescriptionsView);  // Index 5
    stack->addWidget(settingsView);       // Index 6

    mainLayout->addWidget(stack);

    // Connect Navigation Signal
    connect(sidebar, &QListWidget::currentRowChanged, this, &MedicalCenter::onSidebarNavigation);
    
    // Connect Theme Switcher Signal
    connect(settingsView, &SettingsView::themeChanged, this, &MedicalCenter::onThemeChanged);

    // Set Default Page
    sidebar->setCurrentRow(0);
}

void MedicalCenter::onSidebarNavigation(int index)
{
    stack->setCurrentIndex(index);
    // Refresh the corresponding view
    switch(index) {
        case 0: dashboardView->refresh(); break;
        case 1: patientsView->refresh(); break;
        case 2: doctorsView->refresh(); break;
        case 3: appointmentsView->refresh(); break;
        case 4: billingView->refresh(); break;
        case 5: prescriptionsView->refresh(); break;
        case 6: settingsView->refresh(); break;
        default: break;
    }
}

void MedicalCenter::onThemeChanged(bool isDarkMode)
{
    applyStylesheet(isDarkMode);
}

void MedicalCenter::applyStylesheet(bool isDarkMode)
{
    if (isDarkMode) {
        // Midnight Slate Dark Theme (Deep, cool contrast)
        setStyleSheet(
            "QMainWindow { background-color: #1a1a24; }"
            "QWidget { font-family: 'Segoe UI', Arial, sans-serif; color: #ffffff; }"
            
            "QWidget#sidebarContainer { background-color: #111119; }"
            "QLabel#logoLabel { color: #ffffff; background-color: #0b0b10; border-bottom: 1px solid #1f1f2a; }"
            "QLabel#footerLabel { color: #49495c; }"
            
            "QListWidget { background-color: #111119; border: none; outline: 0; padding-top: 15px; }"
            "QListWidget::item { height: 45px; padding-left: 10px; margin: 4px 10px; border-radius: 6px; color: #a0a5c0; font-size: 13px; font-weight: 500; }"
            "QListWidget::item:hover { background-color: #242432; color: #ffffff; }"
            "QListWidget::item:selected { background-color: #00a8cc; color: #ffffff; font-weight: bold; }"
            
            "QTableWidget { background-color: #242432; border: 1px solid #2f2f3f; border-radius: 6px; gridline-color: #2f2f3f; selection-background-color: #00a8cc; selection-color: white; }"
            "QTableWidget::item { padding: 8px; color: #ffffff; }"
            "QHeaderView::section { background-color: #111119; color: #a0a5c0; padding: 8px; border: none; border-bottom: 1px solid #2f2f3f; font-weight: bold; font-size: 12px; }"
            
            "QDialog { background-color: #1a1a24; }"
            "QLineEdit, QComboBox, QDateEdit, QDateTimeEdit, QDoubleSpinBox, QPlainTextEdit, QTextEdit { "
            "  background-color: #242432; border: 1px solid #2f2f3f; border-radius: 5px; padding: 6px 12px; color: #ffffff; selection-background-color: #00a8cc; "
            "}"
            "QLineEdit:focus, QComboBox:focus, QDateEdit:focus, QDateTimeEdit:focus, QDoubleSpinBox:focus, QPlainTextEdit:focus { border: 1px solid #00a8cc; }"
            "QComboBox::drop-down { border: none; }"
            
            "QPushButton { background-color: #00a8cc; color: #ffffff; border: none; border-radius: 5px; padding: 8px 16px; font-weight: bold; font-size: 13px; }"
            "QPushButton:hover { background-color: #008eb0; }"
            "QPushButton:pressed { background-color: #007794; }"
            "QPushButton:disabled { background-color: #242432; color: #555566; border: 1px solid #2f2f3f; }"
            
            "QCalendarWidget QWidget { background-color: #242432; color: white; }"
            "QCalendarWidget QAbstractItemView:enabled { color: white; selection-background-color: #00a8cc; selection-color: white; }"
            "QCalendarWidget QMenu { background-color: #242432; color: white; }"
            "QCalendarWidget QSpinBox { background-color: #111119; color: white; }"
            
            "QScrollBar:vertical { border: none; background: #1a1a24; width: 8px; margin: 0; }"
            "QScrollBar::handle:vertical { background: #2f2f3f; min-height: 20px; border-radius: 4px; }"
            "QScrollBar::handle:vertical:hover { background: #00a8cc; }"
            "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { border: none; background: none; }"
            
            "QLabel#viewTitle { font-size: 20px; font-weight: bold; color: #ffffff; }"
            "QFrame#dashboardCard, QFrame#chartFrame, QFrame#tableFrame, QFrame#detailCard, QFrame#doctorCard { background-color: #242432; border: 1px solid #2f2f3f; border-radius: 8px; }"
            "QLabel#cardSubTitle { font-size: 12px; color: #a0a5c0; text-transform: uppercase; letter-spacing: 1px; }"
            "QLabel#cardTitle { font-size: 14px; font-weight: bold; color: #ffffff; }"
            "QLabel#cardTitleLine { font-size: 14px; font-weight: bold; color: #ffffff; border-bottom: 1px solid #2f2f3f; padding-bottom: 5px; }"
            "QLabel#detailsLabel { color: #a0a5c0; font-size: 13px; line-height: 1.5; }"
            "QLabel#docName { font-size: 16px; font-weight: bold; color: #ffffff; border: none; }"
            "QLabel#docSpec { font-size: 13px; color: #00a8cc; font-weight: bold; border: none; }"
            "QLabel#docPhone, QLabel#docEmail { font-size: 12px; color: #a0a5c0; border: none; }"
            "QLabel#docAvail { font-size: 12px; color: #ff9f1c; font-weight: bold; border: none; }"
            "QLabel#calTitle { font-size: 15px; font-weight: bold; color: #ffffff; }"
            "QGroupBox { font-weight: bold; color: #ffffff; border: 1px solid #2f2f3f; border-radius: 8px; margin-top: 10px; padding: 15px; }"
            "QLabel#statusLabel { color: #2ec4b6; font-weight: bold; }"
            
            "QPushButton#dangerButton, QPushButton#dangerButtonCard { background-color: #e71d36; color: #ffffff; }"
            "QPushButton#dangerButton:hover, QPushButton#dangerButtonCard:hover { background-color: #c9172c; }"
            "QPushButton#successButton { background-color: #2ec4b6; color: #ffffff; }"
            "QPushButton#successButton:hover { background-color: #24a195; }"
            "QPushButton#warningButton { background-color: #ff9f1c; color: #ffffff; }"
            "QPushButton#warningButton:hover { background-color: #e08810; }"
        );
    } else {
        // Clinical Clean Light Theme (Bright, clean, trustworthy light mode)
        setStyleSheet(
            "QMainWindow { background-color: #f0f2f5; }"
            "QWidget { font-family: 'Segoe UI', Arial, sans-serif; color: #2c3e50; }"
            
            "QWidget#sidebarContainer { background-color: #ffffff; border-right: 1px solid #dcdfe6; }"
            "QLabel#logoLabel { color: #008eb0; background-color: #eef2f5; border-bottom: 1px solid #dcdfe6; }"
            "QLabel#footerLabel { color: #7f8c8d; }"
            
            "QListWidget { background-color: #ffffff; border: none; outline: 0; padding-top: 15px; }"
            "QListWidget::item { height: 45px; padding-left: 10px; margin: 4px 10px; border-radius: 6px; color: #7f8c8d; font-size: 13px; font-weight: 500; }"
            "QListWidget::item:hover { background-color: #f5f7fa; color: #2c3e50; }"
            "QListWidget::item:selected { background-color: #008eb0; color: #ffffff; font-weight: bold; }"
            
            "QTableWidget { background-color: #ffffff; border: 1px solid #dcdfe6; border-radius: 6px; gridline-color: #e6ebf5; selection-background-color: #008eb0; selection-color: white; }"
            "QTableWidget::item { padding: 8px; color: #2c3e50; }"
            "QHeaderView::section { background-color: #f5f7fa; color: #7f8c8d; padding: 8px; border: none; border-bottom: 1px solid #dcdfe6; font-weight: bold; font-size: 12px; }"
            
            "QDialog { background-color: #f0f2f5; }"
            "QLineEdit, QComboBox, QDateEdit, QDateTimeEdit, QDoubleSpinBox, QPlainTextEdit, QTextEdit { "
            "  background-color: #ffffff; border: 1px solid #dcdfe6; border-radius: 5px; padding: 6px 12px; color: #2c3e50; selection-background-color: #008eb0; "
            "}"
            "QLineEdit:focus, QComboBox:focus, QDateEdit:focus, QDateTimeEdit:focus, QDoubleSpinBox:focus, QPlainTextEdit:focus { border: 1px solid #008eb0; }"
            "QComboBox::drop-down { border: none; }"
            
            "QPushButton { background-color: #008eb0; color: #ffffff; border: none; border-radius: 5px; padding: 8px 16px; font-weight: bold; font-size: 13px; }"
            "QPushButton:hover { background-color: #007794; }"
            "QPushButton:pressed { background-color: #005f77; }"
            "QPushButton:disabled { background-color: #eef2f5; color: #909399; border: 1px solid #dcdfe6; }"
            
            "QCalendarWidget QWidget { background-color: #ffffff; color: #2c3e50; }"
            "QCalendarWidget QAbstractItemView:enabled { color: #2c3e50; selection-background-color: #008eb0; selection-color: white; }"
            "QCalendarWidget QMenu { background-color: #ffffff; color: #2c3e50; }"
            "QCalendarWidget QSpinBox { background-color: #f5f7fa; color: #2c3e50; }"
            
            "QScrollBar:vertical { border: none; background: #f0f2f5; width: 8px; margin: 0; }"
            "QScrollBar::handle:vertical { background: #dcdfe6; min-height: 20px; border-radius: 4px; }"
            "QScrollBar::handle:vertical:hover { background: #008eb0; }"
            "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { border: none; background: none; }"
            
            "QLabel#viewTitle { font-size: 20px; font-weight: bold; color: #1e293b; }"
            "QFrame#dashboardCard, QFrame#chartFrame, QFrame#tableFrame, QFrame#detailCard, QFrame#doctorCard { background-color: #ffffff; border: 1px solid #e2e8f0; border-radius: 8px; }"
            "QLabel#cardSubTitle { font-size: 12px; color: #64748b; text-transform: uppercase; letter-spacing: 1px; }"
            "QLabel#cardTitle { font-size: 14px; font-weight: bold; color: #1e293b; }"
            "QLabel#cardTitleLine { font-size: 14px; font-weight: bold; color: #1e293b; border-bottom: 1px solid #e2e8f0; padding-bottom: 5px; }"
            "QLabel#detailsLabel { color: #475569; font-size: 13px; line-height: 1.5; }"
            "QLabel#docName { font-size: 16px; font-weight: bold; color: #1e293b; border: none; }"
            "QLabel#docSpec { font-size: 13px; color: #008eb0; font-weight: bold; border: none; }"
            "QLabel#docPhone, QLabel#docEmail { font-size: 12px; color: #64748b; border: none; }"
            "QLabel#docAvail { font-size: 12px; color: #d97706; font-weight: bold; border: none; }"
            "QLabel#calTitle { font-size: 15px; font-weight: bold; color: #1e293b; }"
            "QGroupBox { font-weight: bold; color: #1e293b; border: 1px solid #e2e8f0; border-radius: 8px; margin-top: 10px; padding: 15px; }"
            "QLabel#statusLabel { color: #10b981; font-weight: bold; }"
            
            "QPushButton#dangerButton, QPushButton#dangerButtonCard { background-color: #ef4444; color: #ffffff; }"
            "QPushButton#dangerButton:hover, QPushButton#dangerButtonCard:hover { background-color: #dc2626; }"
            "QPushButton#successButton { background-color: #10b981; color: #ffffff; }"
            "QPushButton#successButton:hover { background-color: #059669; }"
            "QPushButton#warningButton { background-color: #f59e0b; color: #ffffff; }"
            "QPushButton#warningButton:hover { background-color: #d97706; }"
        );
    }
}
