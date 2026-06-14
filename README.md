# Metropolis Medical Center System

A professional, high-performance desktop Medical Center Management System built with **C++** and **Qt 6**. The application features an interactive dashboard, clinical records management, scheduling conflict validations, billing printouts, prescriptions database, and a dynamic stylesheet engine supporting runtime Dark and Light modes.

---

## Key Features

### 🏥 1. Analytics Dashboard
* **Real-time Stat Cards**: Visual counts for patients, active doctors, appointments today, and outstanding clinical revenue.
* **Weekly Trend Chart**: A custom-drawn line chart using `QPainter` showing weekly appointment volume trends. Dynamically adjusts its colors, gridlines, and backgrounds to match the active theme.
* **Today's Queue**: A table detailing upcoming appointments for the current day.

### 👥 2. Patient Records Manager
* **Electronic Health Records (EHR)**: Register, search, update, or remove patient profiles.
* **Medical Profile Summaries**: Details panel showing medical histories (chronic conditions), allergies, blood type, age, and contact information.

### 🩺 3. Specialist Directory
* **Physicians Cards Layout**: A scrollable grid of specialist profiles detailing names, medical specialties (e.g. Cardiology, Neurology), contact info, and availability hours.
* **specialist Manager**: Dialogs to add or update physician records.

### 📅 4. Appointment Scheduler
* **Calendar Integration**: Select dates on an interactive calendar to inspect booked appointments.
* **Double-Booking Validation**: The scheduler automatically checks physician availability and blocks bookings that overlap within a 30-minute block of an existing appointment.

### 🧾 5. Billing & Invoices System
* **invoice Generation**: Bind billing items, base fee, tax, and discount to specific patient appointments.
* **HTML Print Sheets**: Generate a premium, styled invoice page inside a print preview dialog, ready for physical printing or receipt creation.
* **Payments Tracker**: Filter paid/unpaid invoices and mark invoices as paid.

### 💊 6. Clinical Prescriptions Database
* **medication Registry**: Write and search patient prescriptions.
* **Rx Sheet Layout**: View prescriptions in a classic double-bordered prescription slip template detailing Patient Info, issued medications, instructions, and authorization signature blocks.

### ⚙️ 7. Dynamic Stylesheet & Theme Switcher
* **Theme Modes**: Easily toggle between themes instantly in the Settings view:
  * **Midnight Slate (Dark Theme)**: Premium dark slate-blue background, silver text, and bright cyan accents.
  * **Clinical Clean (Light Theme)**: Modern crisp white and light grey backgrounds, slate-blue text, and elegant medical blue/teal accents.
* **Corporate Details**: Edit the facility corporate name and contact line directly.

---

## Technology Stack & Architecture

* **Core Language**: C++ (uses C++17/20 features)
* **Framework**: Qt 6 (Qt Core, Qt Widgets)
* **Build System**: CMake (minimum version 3.19)
* **Persistence Layer**: Lightweight flat-file JSON serialization database (`medical_data.json`). Automatically creates and populates rich mock data on the first launch for immediate evaluation.
* **Style Engine**: Programmatic Qt Style Sheets (QSS) separating widget layouts from runtime styling definitions.

---

## Build and Run Instructions

### Prerequisites
Make sure you have a C++ compiler (supporting C++17 or later), CMake, and **Qt 6 (Widgets component)** installed on your machine.

#### On Ubuntu / Debian
```bash
sudo apt update
sudo apt install build-essential cmake qt6-base-dev
```

### Building the Project
Clone the repository and build using CMake:

```bash
# 1. Configure the project and generate build files
cmake -B build -S .

# 2. Compile the executable
cmake --build build
```

### Running the Application
Launch the compiled binary:

```bash
./build/MedicalCenterSystem
```

Upon launching the executable for the first time, a database file named `medical_data.json` will be generated in the build output directory containing preloaded sample records.
