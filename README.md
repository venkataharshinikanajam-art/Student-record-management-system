# Student Record Management System 

A console-based **Student Record Management System** developed in C for managing academic records of B.Tech students with role-based access control, attendance tracking, and exam eligibility verification.

[![Language](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

---

## 📋 Table of Contents
- [Features](#features)
- [System Requirements](#system-requirements)
- [Installation](#installation)
- [Usage](#usage)
- [Project Structure](#project-structure)
- [Default Credentials](#default-credentials)
- [Screenshots](#screenshots)
- [Contributing](#contributing)
- [License](#license)

---

## ✨ Features

### Core Functionality
- **Multi-Role Authentication**: Admin, Staff, and Student login with role-specific menus
- **Student Record Management**: Complete CRUD operations (Create, Read, Update, Delete)
- **Academic Tracking**: Subject-wise marks for 6 core B.Tech subjects
- **Attendance Monitoring**: Real-time attendance percentage tracking
- **Exam Eligibility**: Automatic check based on 75% attendance criteria
- **Result Calculation**: Auto-compute total, percentage, and pass/fail status

### Technical Features
- **Binary File Storage**: Efficient data persistence using `students.dat`
- **Linked Student Accounts**: Students can view only their own records
- **Activity Logging**: Timestamped audit trail in `activity.log`
- **Input Validation**: Marks range, duplicate roll prevention
- **Modular Design**: Clean, maintainable code structure

---

## 💻 System Requirements

### Hardware
- Processor: Pentium IV or above
- RAM: 512 MB minimum
- Storage: 10 MB free space

### Software
- **Operating System**: Windows 7/8/10/11, Linux, macOS
- **Compiler**: GCC (MinGW for Windows), Clang, or any C99-compatible compiler
- **Terminal**: Command Prompt, PowerShell, Terminal, or any console emulator

---

## 🚀 Installation

### Step 1: Clone the Repository
