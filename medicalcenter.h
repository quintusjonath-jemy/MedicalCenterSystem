#ifndef MEDICALCENTER_H
#define MEDICALCENTER_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QListWidget>
#include "views.h"

class MedicalCenter : public QMainWindow
{
    Q_OBJECT

public:
    explicit MedicalCenter(QWidget *parent = nullptr);
    ~MedicalCenter() override = default;

private slots:
    void onSidebarNavigation(int index);
    void onThemeChanged(bool isDarkMode);

private:
    void setupUI();
    void applyStylesheet(bool isDarkMode);

    QListWidget* sidebar;
    QStackedWidget* stack;

    DashboardView* dashboardView;
    PatientsView* patientsView;
    DoctorsView* doctorsView;
    AppointmentsView* appointmentsView;
    BillingView* billingView;
    PrescriptionsView* prescriptionsView;
    SettingsView* settingsView;
};
#endif // MEDICALCENTER_H
