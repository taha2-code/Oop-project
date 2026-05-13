#define _CRT_SECURE_NO_WARNINGS
#include "System.h"
#include "FileHandler.h"
#include "Validator.h"
#include "StringUtils.h"
#include "HospitalException.h"
#include <iostream>
#include <ctime>
#include <fstream>
#include <optional>

System::System() : currentUser(nullptr), currentState(AppState::MainMenu), currentLoginRole(0), window(nullptr), loginAttempts(0) {
    loginErrorMessage[0] = '\0';
}

System::~System() {
    cleanupGUI();
    if (window != nullptr) {
        delete window;
    }
}

void System::initGUI() {
    window = new sf::RenderWindow(sf::VideoMode({1100, 720}), "MediCore Hospital Management System");

    if (!font.openFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
        std::cout << "Warning: arial.ttf not found.\n";
    }

    // Main Menu Buttons — centered in 1100px wide window
    btnLoginPatient = new UIButton({425.f, 220.f}, {250.f, 55.f}, "Login as Patient", font);
    btnLoginDoctor  = new UIButton({425.f, 295.f}, {250.f, 55.f}, "Login as Doctor",  font);
    btnLoginAdmin   = new UIButton({425.f, 370.f}, {250.f, 55.f}, "Login as Admin",   font);
    btnExit         = new UIButton({425.f, 445.f}, {250.f, 55.f}, "Exit",              font);

    // Login Menu Elements
    inputId        = new UIInputBox({380.f, 240.f}, {340.f, 45.f}, font);
    inputPassword  = new UIInputBox({380.f, 320.f}, {340.f, 45.f}, font);
    btnSubmitLogin = new UIButton({380.f, 400.f}, {155.f, 50.f}, "Submit", font);
    btnBackToMain  = new UIButton({555.f, 400.f}, {155.f, 50.f}, "Back",   font);

    // Patient Dashboard — left sidebar
    const char* patLabels[] = {"Book Appointment", "Cancel Appointment", "View Appointments",
                                "View Records", "View Bills", "Pay Bill", "Top Up Balance", "Logout"};
    for (int i = 0; i < 8; ++i) {
        btnPatientMenu[i] = new UIButton({20.f, 80.f + (i * 70.f)}, {280.f, 52.f}, patLabels[i], font);
    }

    // Doctor Dashboard — left sidebar
    const char* docLabels[] = {"View Today's Appts", "Mark Appt Complete", "Mark Appt No-Show",
                                "Write Prescription", "View Patient History", "Logout"};
    for (int i = 0; i < 6; ++i) {
        btnDoctorMenu[i] = new UIButton({20.f, 80.f + (i * 90.f)}, {280.f, 65.f}, docLabels[i], font);
    }

    // Admin Dashboard — left sidebar (10 buttons)
    const char* admLabels[] = {"Add Doctor", "Remove Doctor", "View All Patients", "View All Doctors",
                                "View All Appts", "View Unpaid Bills", "Discharge Patient",
                                "Security Log", "Daily Report", "Logout"};
    for (int i = 0; i < 10; ++i) {
        btnAdminMenu[i] = new UIButton({20.f, 60.f + (i * 60.f)}, {280.f, 48.f}, admLabels[i], font);
    }

    // Shared Action Elements (content area: x=320 onward)
    actionInput1 = new UIInputBox({450.f, 155.f}, {500.f, 45.f}, font);
    actionInput2 = new UIInputBox({450.f, 245.f}, {500.f, 45.f}, font);
    actionInput3 = new UIInputBox({450.f, 335.f}, {500.f, 45.f}, font);
    actionInput4 = new UIInputBox({450.f, 425.f}, {500.f, 45.f}, font);
    actionInput5 = new UIInputBox({450.f, 515.f}, {500.f, 45.f}, font);
    btnActionSubmit = new UIButton({450.f, 585.f}, {160.f, 52.f}, "Submit", font);
    btnActionBack   = new UIButton({630.f, 585.f}, {160.f, 52.f}, "Back",   font);
    actionMessage[0] = '\0';
}

void System::cleanupGUI() {
    delete btnLoginPatient;
    delete btnLoginDoctor;
    delete btnLoginAdmin;
    delete btnExit;
    delete inputId;
    delete inputPassword;
    delete btnSubmitLogin;
    delete btnBackToMain;
    
    for (int i = 0; i < 8; ++i) delete btnPatientMenu[i];
    for (int i = 0; i < 6; ++i) delete btnDoctorMenu[i];
    for (int i = 0; i < 10; ++i) delete btnAdminMenu[i];

    delete actionInput1;
    delete actionInput2;
    delete actionInput3;
    delete actionInput4;
    delete actionInput5;
    delete btnActionSubmit;
    delete btnActionBack;
}

void System::getCurrentDate(char* dest) {
    time_t t = time(0);
    struct tm* now = localtime(&t);
    
    int day = now->tm_mday;
    int month = now->tm_mon + 1;
    int year = now->tm_year + 1900;
    
    char dStr[5], mStr[5], yStr[10];
    StringUtils::intToString(day, dStr);
    StringUtils::intToString(month, mStr);
    StringUtils::intToString(year, yStr);
    
    dest[0] = '\0';
    if (day < 10) StringUtils::stringConcat(dest, "0");
    StringUtils::stringConcat(dest, dStr);
    StringUtils::stringConcat(dest, "-");
    
    if (month < 10) StringUtils::stringConcat(dest, "0");
    StringUtils::stringConcat(dest, mStr);
    StringUtils::stringConcat(dest, "-");
    
    StringUtils::stringConcat(dest, yStr);
}

void System::start() {
    FileHandler::loadPatients(patients);
    FileHandler::loadDoctors(doctors);
    try {
        FileHandler::loadAdmins(admins);
    } catch (const FileNotFoundException& e) {
        std::cout << "Warning: " << e.what() << " Defaulting admin setup.\n";
        Admin* defaultAdmin = new Admin(1, "Admin", "admin123");
        admins.add(defaultAdmin);
        std::ofstream file("admin.txt");
        file << "1,Admin,admin123\n";
        file.close();
    }
    FileHandler::loadAppointments(appointments);
    FileHandler::loadBills(bills);
    FileHandler::loadPrescriptions(prescriptions);

    initGUI();

    // Main Event Loop
    while (window->isOpen()) {
        // Event processing
        while (const std::optional eventOpt = window->pollEvent()) {
            const sf::Event& event = *eventOpt;
            if (event.is<sf::Event::Closed>()) {
                window->close();
            }

            if (currentState == AppState::LoginMenu) {
                inputId->handleEvent(event, *window);
                inputPassword->handleEvent(event, *window);
            } else if (currentState >= AppState::PatientTopUp && currentState <= AppState::AdminDailyReport) {
                actionInput1->handleEvent(event, *window);
                actionInput2->handleEvent(event, *window);
                actionInput3->handleEvent(event, *window);
                actionInput4->handleEvent(event, *window);
                actionInput5->handleEvent(event, *window);
            }
        }

        // Updating
        if (currentState == AppState::MainMenu) updateMainMenu();
        else if (currentState == AppState::LoginMenu) updateLoginMenu();
        else if (currentState == AppState::PatientDashboard) updatePatientDashboard();
        else if (currentState == AppState::DoctorDashboard) updateDoctorDashboard();
        else if (currentState == AppState::AdminDashboard) updateAdminDashboard();
        else if (currentState >= AppState::PatientTopUp && currentState <= AppState::PatientViewBills) updatePatientAction();
        else if (currentState >= AppState::DoctorViewAppts && currentState <= AppState::DoctorViewHistory) updateDoctorAction();
        else if (currentState >= AppState::AdminAddDoctor && currentState <= AppState::AdminDailyReport) updateAdminAction();

        // Rendering
        window->clear(sf::Color(20, 20, 25)); // Dark background
        
        if (currentState == AppState::MainMenu) renderMainMenu();
        else if (currentState == AppState::LoginMenu) renderLoginMenu();
        else if (currentState == AppState::PatientDashboard) renderPatientDashboard();
        else if (currentState == AppState::DoctorDashboard) renderDoctorDashboard();
        else if (currentState == AppState::AdminDashboard) renderAdminDashboard();
        else if (currentState >= AppState::PatientTopUp && currentState <= AppState::PatientViewBills) renderPatientAction();
        else if (currentState >= AppState::DoctorViewAppts && currentState <= AppState::DoctorViewHistory) renderDoctorAction();
        else if (currentState >= AppState::AdminAddDoctor && currentState <= AppState::AdminDailyReport) renderAdminAction();
        
        window->display();
    }
}

void System::updateMainMenu() {
    btnLoginPatient->update(*window);
    btnLoginDoctor->update(*window);
    btnLoginAdmin->update(*window);
    btnExit->update(*window);

    if (btnLoginPatient->checkClick()) {
        currentState = AppState::LoginMenu;
        currentLoginRole = 1;
        loginErrorMessage[0] = '\0';
        inputId->clear();
        inputPassword->clear();
        loginAttempts = 0;
    } else if (btnLoginDoctor->checkClick()) {
        currentState = AppState::LoginMenu;
        currentLoginRole = 2;
        loginErrorMessage[0] = '\0';
        inputId->clear();
        inputPassword->clear();
        loginAttempts = 0;
    } else if (btnLoginAdmin->checkClick()) {
        currentState = AppState::LoginMenu;
        currentLoginRole = 3;
        loginErrorMessage[0] = '\0';
        inputId->clear();
        inputPassword->clear();
        loginAttempts = 0;
    } else if (btnExit->checkClick()) {
        window->close();
    }
}

void System::renderMainMenu() {
    // Header bar
    sf::RectangleShape header({1100.f, 140.f});
    header.setFillColor(sf::Color(35, 35, 45)); // Dark Header
    header.setPosition({0.f, 0.f});
    window->draw(header);

    sf::Text appName(font);
    appName.setString("MediCore");
    appName.setCharacterSize(52);
    appName.setFillColor(sf::Color::White);
    appName.setStyle(sf::Text::Bold);
    appName.setPosition({380.f, 20.f});
    window->draw(appName);

    sf::Text sub(font);
    sub.setString("Hospital Management System");
    sub.setCharacterSize(22);
    sub.setFillColor(sf::Color(140, 160, 190)); // Muted blue-gray
    sub.setPosition({355.f, 88.f});
    window->draw(sub);

    sf::Text prompt(font);
    prompt.setString("Please select your role to continue");
    prompt.setCharacterSize(18);
    prompt.setFillColor(sf::Color(160, 170, 190)); // Light gray
    prompt.setPosition({390.f, 170.f});
    window->draw(prompt);

    btnLoginPatient->render(*window);
    btnLoginDoctor->render(*window);
    btnLoginAdmin->render(*window);
    btnExit->render(*window);
}

void System::updateLoginMenu() {
    inputId->update(*window);
    inputPassword->update(*window);
    btnSubmitLogin->update(*window);
    btnBackToMain->update(*window);

    if (btnBackToMain->checkClick()) {
        currentState = AppState::MainMenu;
        loginAttempts = 0;
    } else if (btnSubmitLogin->checkClick()) {
        if (attemptLogin()) {
            if (currentLoginRole == 1) currentState = AppState::PatientDashboard;
            else if (currentLoginRole == 2) currentState = AppState::DoctorDashboard;
            else currentState = AppState::AdminDashboard;
        }
    }
}

void System::renderLoginMenu() {
    // Header
    sf::RectangleShape header({1100.f, 140.f});
    header.setFillColor(sf::Color(35, 35, 45));
    header.setPosition({0.f, 0.f});
    window->draw(header);

    sf::Text appName(font);
    appName.setString("MediCore");
    appName.setCharacterSize(46);
    appName.setFillColor(sf::Color::White);
    appName.setStyle(sf::Text::Bold);
    appName.setPosition({395.f, 18.f});
    window->draw(appName);

    sf::Text sub(font);
    sub.setString("Hospital Management System");
    sub.setCharacterSize(20);
    sub.setFillColor(sf::Color(140, 160, 190));
    sub.setPosition({365.f, 80.f});
    window->draw(sub);

    // Login card background
    sf::RectangleShape card({420.f, 340.f});
    card.setFillColor(sf::Color(30, 30, 38)); // Dark Card
    card.setOutlineThickness(1.f);
    card.setOutlineColor(sf::Color(60, 60, 80));
    card.setPosition({340.f, 155.f});
    window->draw(card);

    // Card title bar
    sf::RectangleShape cardTitle({420.f, 48.f});
    cardTitle.setFillColor(sf::Color(45, 75, 130)); // Header of card
    cardTitle.setPosition({340.f, 155.f});
    window->draw(cardTitle);

    sf::Text title(font);
    if (currentLoginRole == 1) title.setString("Patient Login");
    else if (currentLoginRole == 2) title.setString("Doctor Login");
    else title.setString("Admin Login");
    title.setCharacterSize(22);
    title.setFillColor(sf::Color::White);
    title.setPosition({430.f, 163.f});
    window->draw(title);

    sf::Text idLabel(font);
    idLabel.setString("ID:");
    idLabel.setCharacterSize(18);
    idLabel.setFillColor(sf::Color(200, 200, 220));
    idLabel.setPosition({360.f, 215.f});
    window->draw(idLabel);

    sf::Text passLabel(font);
    passLabel.setString("Password:");
    passLabel.setCharacterSize(18);
    passLabel.setFillColor(sf::Color(200, 200, 220));
    passLabel.setPosition({360.f, 295.f});
    window->draw(passLabel);

    if (StringUtils::stringLength(loginErrorMessage) > 0) {
        sf::Text errText(font);
        errText.setString(loginErrorMessage);
        errText.setCharacterSize(16);
        errText.setFillColor(sf::Color(255, 100, 100)); // Brighter red for error
        errText.setPosition({360.f, 375.f});
        window->draw(errText);
    }

    inputId->render(*window);
    inputPassword->render(*window);
    btnSubmitLogin->render(*window);
    btnBackToMain->render(*window);
}

bool System::attemptLogin() {
    // Removed loginAttempts lockout logic per user request


    int id = StringUtils::stringToInt(inputId->getText());
    const char* password = inputPassword->getText();
    char roleStr[20];

    bool success = false;
    if (currentLoginRole == 1) {
        StringUtils::stringCopy(roleStr, "Patient");
        Patient* p = patients.findById(id);
        if (p != nullptr && StringUtils::stringCompare(p->getPassword(), password) == 0) {
            currentUser = p;
            success = true;
        }
    } else if (currentLoginRole == 2) {
        StringUtils::stringCopy(roleStr, "Doctor");
        Doctor* d = doctors.findById(id);
        if (d != nullptr && StringUtils::stringCompare(d->getPassword(), password) == 0) {
            currentUser = d;
            success = true;
        }
    } else if (currentLoginRole == 3) {
        StringUtils::stringCopy(roleStr, "Admin");
        Admin* a = admins.findById(id);
        if (a != nullptr && StringUtils::stringCompare(a->getPassword(), password) == 0) {
            currentUser = a;
            success = true;
        }
    }

    if (success) {
        FileHandler::logSecurityEvent(roleStr, id, "SUCCESS");
        loginAttempts = 0;
        return true;
    } else {
        FileHandler::logSecurityEvent(roleStr, id, "FAILED");
        StringUtils::stringCopy(loginErrorMessage, "Invalid ID or Password.");
        // debug info:
        if ((currentLoginRole == 2 && doctors.findById(id) == nullptr) || (currentLoginRole == 3 && admins.findById(id) == nullptr) || (currentLoginRole == 1 && patients.findById(id) == nullptr)) {
            StringUtils::stringConcat(loginErrorMessage, " (ID not found)");
        }
        return false;
    }
}

// Dashboard Updates and Renders
void System::updatePatientDashboard() {
    for (int i = 0; i < 8; ++i) {
        btnPatientMenu[i]->update(*window);
        if (btnPatientMenu[i]->checkClick()) {
            actionMessage[0] = '\0';
            actionInput1->clear();
            actionInput2->clear();
            actionInput3->clear();
            
            if (i == 0) currentState = AppState::PatientBookAppt;
            else if (i == 1) currentState = AppState::PatientCancelAppt;
            else if (i == 2) currentState = AppState::PatientViewAppts;
            else if (i == 3) currentState = AppState::PatientViewRecords;
            else if (i == 4) currentState = AppState::PatientViewBills;
            else if (i == 5) currentState = AppState::PatientPayBill;
            else if (i == 6) currentState = AppState::PatientTopUp;
            else if (i == 7) { // Logout
                currentUser = nullptr;
                currentState = AppState::MainMenu;
            }
        }
    }
}

void System::renderPatientDashboard() {
    // Sidebar
    sf::RectangleShape sidebar({310.f, 720.f});
    sidebar.setFillColor(sf::Color(35, 35, 45)); // Dark sidebar
    sidebar.setPosition({0.f, 0.f});
    window->draw(sidebar);

    sf::Text nameText(font);
    nameText.setString("MEDICORE");
    nameText.setCharacterSize(26);
    nameText.setFillColor(sf::Color::White);
    nameText.setStyle(sf::Text::Bold);
    nameText.setPosition({50.f, 18.f});
    window->draw(nameText);

    sf::Text roleTag(font);
    roleTag.setString("Patient Portal");
    roleTag.setCharacterSize(14);
    roleTag.setFillColor(sf::Color(140, 160, 190));
    roleTag.setPosition({50.f, 50.f});
    window->draw(roleTag);

    sf::Text userText(font);
    char buffer[100];
    StringUtils::stringCopy(buffer, "Hello, ");
    if (currentUser) StringUtils::stringConcat(buffer, currentUser->getName());
    userText.setString(buffer);
    userText.setCharacterSize(15);
    userText.setFillColor(sf::Color(200, 230, 255));
    userText.setPosition({20.f, 670.f});
    window->draw(userText);

    for (int i = 0; i < 8; ++i) btnPatientMenu[i]->render(*window);
}

void System::updatePatientAction() {
    // Dynamic Positioning
    actionInput1->setPosition({300.f, 150.f});
    actionInput2->setPosition({300.f, 230.f});
    actionInput3->setPosition({300.f, 310.f});
    btnActionSubmit->setPosition({300.f, 390.f});
    btnActionBack->setPosition({470.f, 390.f});

    if (currentState == AppState::PatientBookAppt) {
        int yPos = 160 + (doctors.size() * 28);
        actionInput1->setPosition({500.f, (float)(yPos + 10)});
        actionInput2->setPosition({500.f, (float)(yPos + 75)});
        btnActionSubmit->setPosition({500.f, (float)(yPos + 145)});
        btnActionBack->setPosition({680.f, (float)(yPos + 145)});
    } else if (currentState == AppState::PatientCancelAppt) {
        actionInput1->setPosition({500.f, 220.f});
        btnActionSubmit->setPosition({500.f, 300.f});
        btnActionBack->setPosition({680.f, 300.f});
    }

    actionInput1->update(*window);
    actionInput2->update(*window);
    actionInput3->update(*window);
    btnActionSubmit->update(*window);
    btnActionBack->update(*window);

    if (btnActionBack->checkClick()) {
        currentState = AppState::PatientDashboard;
        return;
    }

    if (btnActionSubmit->checkClick()) {
        if (currentState == AppState::PatientTopUp) {
            float amount = StringUtils::stringToFloat(actionInput1->getText());
            if (amount > 0) {
                Patient* p = static_cast<Patient*>(currentUser);
                *p += amount;
                FileHandler::saveAllPatients(patients);
                StringUtils::stringCopy(actionMessage, "Balance topped up successfully!");
            } else {
                StringUtils::stringCopy(actionMessage, "Invalid amount.");
            }
        } else if (currentState == AppState::PatientPayBill) {
            int billId = StringUtils::stringToInt(actionInput1->getText());
            Bill* b = bills.findById(billId);
            if (b && b->getPatientId() == currentUser->getId()) {
                if (StringUtils::stringCompare(b->getStatus(), "Paid") == 0) {
                    StringUtils::stringCopy(actionMessage, "This bill is already paid.");
                } else {
                    Patient* p = static_cast<Patient*>(currentUser);
                    if (p->getBalance() >= b->getAmount()) {
                        *p -= b->getAmount();
                        b->setStatus("Paid");
                        FileHandler::saveAllPatients(patients);
                        FileHandler::saveAllBills(bills);
                        StringUtils::stringCopy(actionMessage, "Bill paid successfully!");
                    } else {
                        StringUtils::stringCopy(actionMessage, "Insufficient balance.");
                    }
                }
            } else {
                StringUtils::stringCopy(actionMessage, "Invalid Bill ID or you don't own this bill.");
            }
        } else if (currentState == AppState::PatientBookAppt) {
            int docId = StringUtils::stringToInt(actionInput1->getText());
            const char* time = actionInput2->getText();
            
            Doctor* doc = doctors.findById(docId);
            if (doc) {
                Patient* p = static_cast<Patient*>(currentUser);
                // Instead of deducting immediately, we create an Unpaid Bill
                int apptId = generateAppointmentId();
                char dateBuf[20];
                getCurrentDate(dateBuf);
                
                Appointment* appt = new Appointment(apptId, p->getId(), doc->getId(), dateBuf, time, "Scheduled");
                appointments.add(appt);
                
                // Create associated Unpaid Bill
                int billId = generateBillId();
                Bill* b = new Bill(billId, p->getId(), apptId, doc->getFee(), "Unpaid", dateBuf);
                bills.add(b);
                
                FileHandler::saveAllAppointments(appointments);
                FileHandler::saveAllBills(bills);
                
                StringUtils::stringCopy(actionMessage, "Appointment booked! Please pay your bill in 'Pay Bill'.");
            } else {
                StringUtils::stringCopy(actionMessage, "Invalid Doctor ID.");
            }
        } else if (currentState == AppState::PatientCancelAppt) {
            int apptId = StringUtils::stringToInt(actionInput1->getText());
            Appointment* appt = appointments.findById(apptId);
            if (appt && appt->getPatientId() == currentUser->getId()) {
                if (StringUtils::stringCompare(appt->getStatus(), "Cancelled") != 0) {
                    appt->setStatus("Cancelled");
                    
                    // Handle Refund if Paid, or just Cancel Bill if Unpaid
                    Bill** allBills = bills.getAll();
                    for (int i = 0; i < bills.size(); ++i) {
                        if (allBills[i] && allBills[i]->getAppointmentId() == apptId) {
                            if (StringUtils::stringCompare(allBills[i]->getStatus(), "Paid") == 0) {
                                // Refund
                                Patient* p = static_cast<Patient*>(currentUser);
                                *p += allBills[i]->getAmount();
                                FileHandler::saveAllPatients(patients);
                            }
                            allBills[i]->setStatus("Cancelled");
                            break;
                        }
                    }
                    
                    FileHandler::saveAllAppointments(appointments);
                    FileHandler::saveAllBills(bills);
                    StringUtils::stringCopy(actionMessage, "Appointment cancelled.");
                } else {
                    StringUtils::stringCopy(actionMessage, "Already cancelled.");
                }
            } else {
                StringUtils::stringCopy(actionMessage, "Invalid Appointment ID.");
            }
        }
    }
}

void System::renderPatientAction() {
    // Sidebar
    sf::RectangleShape sidebar({310.f, 720.f});
    sidebar.setFillColor(sf::Color(35, 35, 45));
    sidebar.setPosition({0.f, 0.f});
    window->draw(sidebar);

    sf::Text nameText(font);
    nameText.setString("MEDICORE");
    nameText.setCharacterSize(26);
    nameText.setFillColor(sf::Color::White);
    nameText.setStyle(sf::Text::Bold);
    nameText.setPosition({50.f, 18.f});
    window->draw(nameText);

    sf::Text roleTag(font);
    roleTag.setString("Patient Portal");
    roleTag.setCharacterSize(14);
    roleTag.setFillColor(sf::Color(140, 160, 190));
    roleTag.setPosition({50.f, 50.f});
    window->draw(roleTag);

    sf::Text title(font);
    title.setCharacterSize(28);
    title.setFillColor(sf::Color(220, 220, 240)); // Light title
    title.setPosition({330.f, 20.f});

    if (currentState == AppState::PatientTopUp) {
        title.setString("Top Up Balance");
        window->draw(title);
        
        sf::Text label1(font);
        label1.setString("Enter Amount (PKR):");
        label1.setCharacterSize(20);
        label1.setFillColor(sf::Color(200, 200, 220));
        label1.setPosition({330.f, 125.f});
        window->draw(label1);
        
        actionInput1->render(*window);
        btnActionSubmit->render(*window);
    } else if (currentState == AppState::PatientPayBill) {
        title.setString("Pay Bill");
        window->draw(title);
        
        sf::Text label1(font);
        label1.setString("Enter Bill ID to Pay:");
        label1.setCharacterSize(20);
        label1.setFillColor(sf::Color(200, 200, 220));
        label1.setPosition({330.f, 125.f});
        window->draw(label1);
        
        actionInput1->render(*window);
        btnActionSubmit->render(*window);
    } else if (currentState == AppState::PatientBookAppt) {
        title.setString("Book Appointment");
        window->draw(title);

        sf::Text docTitle(font);
        docTitle.setString("Available Doctors:");
        docTitle.setCharacterSize(18);
        docTitle.setFillColor(sf::Color(140, 160, 210)); // Muted blue
        docTitle.setPosition({330.f, 70.f});
        window->draw(docTitle);

        int yPos = 100;
        Doctor** allDocs = doctors.getAll();
        for (int i = 0; i < doctors.size(); ++i) {
            Doctor* d = allDocs[i];
            if (d) {
                char buf[200];
                char idStr[20], feeStr[20];
                StringUtils::intToString(d->getId(), idStr);
                StringUtils::floatToString(d->getFee(), feeStr);
                
                StringUtils::stringCopy(buf, "ID: ");
                StringUtils::stringConcat(buf, idStr);
                StringUtils::stringConcat(buf, " | Dr. ");
                StringUtils::stringConcat(buf, d->getName());
                StringUtils::stringConcat(buf, " (");
                StringUtils::stringConcat(buf, d->getSpecialization());
                StringUtils::stringConcat(buf, ") | Fee: PKR ");
                StringUtils::stringConcat(buf, feeStr);

                sf::Text row(font);
                row.setString(buf);
                row.setCharacterSize(16);
                row.setFillColor(sf::Color(210, 210, 230)); // Light row text
                row.setPosition({330.f, (float)yPos});
                window->draw(row);
                yPos += 26;
            }
        }

        sf::Text label1(font);
        label1.setString("Doctor ID:");
        label1.setCharacterSize(18);
        label1.setFillColor(sf::Color(200, 200, 220));
        label1.setPosition({330.f, (float)(yPos + 15)});
        window->draw(label1);

        sf::Text label2(font);
        label2.setString("Time (HH:MM):");
        label2.setCharacterSize(18);
        label2.setFillColor(sf::Color(200, 200, 220));
        label2.setPosition({330.f, (float)(yPos + 80)});
        window->draw(label2);

        actionInput1->render(*window);
        actionInput2->render(*window);
        btnActionSubmit->render(*window);
    } else if (currentState == AppState::PatientCancelAppt) {
        title.setString("Cancel Appointment");
        window->draw(title);
        
        sf::Text label1(font);
        label1.setString("Enter Appointment ID:");
        label1.setCharacterSize(20);
        label1.setFillColor(sf::Color(200, 200, 220));
        label1.setPosition({330.f, 190.f});
        window->draw(label1);
        
        actionInput1->render(*window);
        btnActionSubmit->render(*window);
    } else if (currentState == AppState::PatientViewBills) {
        title.setString("My Bills");
        window->draw(title);
        
        int yPos = 80;
        Bill** allBills = bills.getAll();
        for (int i = 0; i < bills.size(); ++i) {
            Bill* b = allBills[i];
            if (b && b->getPatientId() == currentUser->getId()) {
                char buf[200];
                char idStr[20], amtStr[20];
                StringUtils::intToString(b->getId(), idStr);
                StringUtils::floatToString(b->getAmount(), amtStr);
                
                StringUtils::stringCopy(buf, "Bill ID: ");
                StringUtils::stringConcat(buf, idStr);
                StringUtils::stringConcat(buf, " | Amount: PKR ");
                StringUtils::stringConcat(buf, amtStr);
                StringUtils::stringConcat(buf, " | Status: ");
                StringUtils::stringConcat(buf, b->getStatus());
                
                sf::Text row(font);
                row.setString(buf);
                row.setCharacterSize(18);
                row.setFillColor(sf::Color(210, 210, 230)); // Light row text
                row.setPosition({330.f, (float)yPos});
                window->draw(row);
                yPos += 34;
            }
        }
    } else if (currentState == AppState::PatientViewAppts) {
        title.setString("My Appointments");
        window->draw(title);
        
        int yPos = 80;
        Appointment** allAppts = appointments.getAll();
        for (int i = 0; i < appointments.size(); ++i) {
            Appointment* a = allAppts[i];
            if (a && a->getPatientId() == currentUser->getId()) {
                char buf[300];
                char idStr[20], docStr[20];
                StringUtils::intToString(a->getId(), idStr);
                StringUtils::intToString(a->getDoctorId(), docStr);
                
                StringUtils::stringCopy(buf, "ID: ");
                StringUtils::stringConcat(buf, idStr);
                StringUtils::stringConcat(buf, " | Doc ID: ");
                StringUtils::stringConcat(buf, docStr);
                StringUtils::stringConcat(buf, " | Date: ");
                StringUtils::stringConcat(buf, a->getDate());
                StringUtils::stringConcat(buf, " | Time: ");
                StringUtils::stringConcat(buf, a->getTimeSlot());
                StringUtils::stringConcat(buf, " | Status: ");
                StringUtils::stringConcat(buf, a->getStatus());
                
                sf::Text row(font);
                row.setString(buf);
                row.setCharacterSize(17);
                row.setFillColor(sf::Color(210, 210, 230)); // Light row text
                row.setPosition({330.f, (float)yPos});
                window->draw(row);
                yPos += 34;
            }
        }
    } else if (currentState == AppState::PatientViewRecords) {
        title.setString("My Medical Records");
        window->draw(title);
        
        int yPos = 80;
        Prescription** allRx = prescriptions.getAll();
        for (int i = 0; i < prescriptions.size(); ++i) {
            Prescription* p = allRx[i];
            if (p && p->getPatientId() == currentUser->getId()) {
                char buf[300];
                char idStr[20];
                StringUtils::intToString(p->getId(), idStr);
                
                StringUtils::stringCopy(buf, "Rx ID: ");
                StringUtils::stringConcat(buf, idStr);
                StringUtils::stringConcat(buf, " | Medicines: ");
                StringUtils::stringConcat(buf, p->getMedicines());
                StringUtils::stringConcat(buf, " | Notes: ");
                StringUtils::stringConcat(buf, p->getNotes());
                
                sf::Text row(font);
                row.setString(buf);
                row.setCharacterSize(16);
                row.setFillColor(sf::Color(210, 210, 230)); // Light row text
                row.setPosition({330.f, (float)yPos});
                window->draw(row);
                yPos += 34;
            }
        }
    }
    
    if (StringUtils::stringLength(actionMessage) > 0) {
        sf::Text msg(font);
        msg.setString(actionMessage);
        msg.setCharacterSize(20);
        msg.setFillColor(sf::Color(255, 120, 120)); // Brighter feedback red
        msg.setPosition({330.f, 640.f});
        window->draw(msg);
    }
    
    btnActionBack->render(*window);
}

void System::updateDoctorDashboard() {
    for (int i = 0; i < 6; ++i) {
        btnDoctorMenu[i]->update(*window);
        if (btnDoctorMenu[i]->checkClick()) {
            actionMessage[0] = '\0';
            actionInput1->clear();
            actionInput2->clear();
            actionInput3->clear();
            
            if (i == 0) currentState = AppState::DoctorViewAppts;
            else if (i == 1) currentState = AppState::DoctorMarkComplete;
            else if (i == 2) currentState = AppState::DoctorMarkNoShow;
            else if (i == 3) currentState = AppState::DoctorWritePrescription;
            else if (i == 4) currentState = AppState::DoctorViewHistory;
            else if (i == 5) { // Logout
                currentUser = nullptr;
                currentState = AppState::MainMenu;
            }
        }
    }
}

void System::renderDoctorDashboard() {
    sf::RectangleShape sidebar({310.f, 720.f});
    sidebar.setFillColor(sf::Color(35, 35, 45)); // Dark sidebar
    sidebar.setPosition({0.f, 0.f});
    window->draw(sidebar);

    sf::Text nameText(font);
    nameText.setString("MEDICORE");
    nameText.setCharacterSize(26);
    nameText.setFillColor(sf::Color::White);
    nameText.setStyle(sf::Text::Bold);
    nameText.setPosition({50.f, 18.f});
    window->draw(nameText);

    sf::Text roleTag(font);
    roleTag.setString("Doctor Portal");
    roleTag.setCharacterSize(14);
    roleTag.setFillColor(sf::Color(140, 160, 190));
    roleTag.setPosition({50.f, 50.f});
    window->draw(roleTag);

    sf::Text userText(font);
    char buffer[100];
    StringUtils::stringCopy(buffer, "Dr. ");
    if (currentUser) StringUtils::stringConcat(buffer, currentUser->getName());
    userText.setString(buffer);
    userText.setCharacterSize(15);
    userText.setFillColor(sf::Color(200, 230, 255));
    userText.setPosition({20.f, 670.f});
    window->draw(userText);

    for (int i = 0; i < 6; ++i) btnDoctorMenu[i]->render(*window);
}

void System::updateDoctorAction() {
    actionInput1->setPosition({300.f, 150.f});
    actionInput2->setPosition({300.f, 230.f});
    actionInput3->setPosition({300.f, 310.f});
    btnActionSubmit->setPosition({300.f, 390.f});
    btnActionBack->setPosition({470.f, 390.f});

    if (currentState == AppState::DoctorMarkComplete || currentState == AppState::DoctorMarkNoShow || currentState == AppState::DoctorViewHistory) {
        btnActionSubmit->setPosition({500.f, 300.f});
        btnActionBack->setPosition({680.f, 300.f});
        actionInput1->setPosition({500.f, 220.f});
    }

    actionInput1->update(*window);
    actionInput2->update(*window);
    actionInput3->update(*window);
    btnActionSubmit->update(*window);
    btnActionBack->update(*window);

    if (btnActionBack->checkClick()) {
        currentState = AppState::DoctorDashboard;
        return;
    }

    if (btnActionSubmit->checkClick()) {
        if (currentState == AppState::DoctorMarkComplete || currentState == AppState::DoctorMarkNoShow) {
            int apptId = StringUtils::stringToInt(actionInput1->getText());
            Appointment* a = appointments.findById(apptId);
            if (a && a->getDoctorId() == currentUser->getId()) {
                if (currentState == AppState::DoctorMarkComplete) {
                    a->setStatus("Completed");
                    StringUtils::stringCopy(actionMessage, "Appointment marked Completed.");
                } else {
                    a->setStatus("No-Show");
                    StringUtils::stringCopy(actionMessage, "Appointment marked No-Show.");
                }
                FileHandler::saveAllAppointments(appointments);
            } else {
                StringUtils::stringCopy(actionMessage, "Invalid Appointment ID.");
            }
        } else if (currentState == AppState::DoctorWritePrescription) {
            int apptId = StringUtils::stringToInt(actionInput1->getText());
            Appointment* a = appointments.findById(apptId);
            if (a && a->getDoctorId() == currentUser->getId()) {
                const char* meds = actionInput2->getText();
                const char* notes = actionInput3->getText();
                
                int rxId = generatePrescriptionId();
                char dateBuf[20];
                getCurrentDate(dateBuf);
                
                Prescription* rx = new Prescription(rxId, apptId, a->getPatientId(), currentUser->getId(), dateBuf, meds, notes);
                prescriptions.add(rx);
                FileHandler::saveAllPrescriptions(prescriptions);
                StringUtils::stringCopy(actionMessage, "Prescription saved successfully!");
            } else {
                StringUtils::stringCopy(actionMessage, "Invalid Appointment ID.");
            }
        } else if (currentState == AppState::DoctorViewHistory) {
            int patId = StringUtils::stringToInt(actionInput1->getText());
            Patient* p = patients.findById(patId);
            if (!p) {
                StringUtils::stringCopy(actionMessage, "Patient ID not found.");
            } else {
                StringUtils::stringCopy(actionMessage, "Showing records below.");
            }
        }
    }
}

void System::renderDoctorAction() {
    sf::Text title(font);
    title.setCharacterSize(30);
    title.setFillColor(sf::Color::White);
    title.setPosition({50.f, 30.f});

    if (currentState == AppState::DoctorViewAppts) {
        title.setString("Today's Appointments");
        window->draw(title);
        
        int yPos = 100;
        Appointment** allAppts = appointments.getAll();
        for (int i = 0; i < appointments.size(); ++i) {
            Appointment* a = allAppts[i];
            if (a && a->getDoctorId() == currentUser->getId()) {
                char buf[300];
                char idStr[20], patStr[20];
                StringUtils::intToString(a->getId(), idStr);
                StringUtils::intToString(a->getPatientId(), patStr);
                
                StringUtils::stringCopy(buf, "ID: ");
                StringUtils::stringConcat(buf, idStr);
                StringUtils::stringConcat(buf, " | Patient ID: ");
                StringUtils::stringConcat(buf, patStr);
                StringUtils::stringConcat(buf, " | Date: ");
                StringUtils::stringConcat(buf, a->getDate());
                StringUtils::stringConcat(buf, " | Time: ");
                StringUtils::stringConcat(buf, a->getTimeSlot());
                StringUtils::stringConcat(buf, " | Status: ");
                StringUtils::stringConcat(buf, a->getStatus());
                
                sf::Text row(font);
                row.setString(buf);
                row.setCharacterSize(18);
                row.setFillColor(sf::Color::White);
                row.setPosition({50.f, (float)yPos});
                window->draw(row);
                yPos += 30;
            }
        }
    } else if (currentState == AppState::DoctorMarkComplete || currentState == AppState::DoctorMarkNoShow) {
        title.setString(currentState == AppState::DoctorMarkComplete ? "Mark Complete" : "Mark No-Show");
        window->draw(title);
        
        sf::Text label1(font);
        label1.setString("Enter Appt ID:");
        label1.setCharacterSize(20);
        label1.setFillColor(sf::Color::White);
        label1.setPosition({50.f, 160.f});
        window->draw(label1);
        
        actionInput1->render(*window);
        btnActionSubmit->render(*window);
    } else if (currentState == AppState::DoctorWritePrescription) {
        title.setString("Write Prescription");
        window->draw(title);
        
        sf::Text label1(font);
        label1.setString("Appt ID:");
        label1.setCharacterSize(20);
        label1.setFillColor(sf::Color::White);
        label1.setPosition({50.f, 160.f});
        window->draw(label1);
        
        sf::Text label2(font);
        label2.setString("Medicines:");
        label2.setCharacterSize(20);
        label2.setFillColor(sf::Color::White);
        label2.setPosition({50.f, 240.f});
        window->draw(label2);
        
        sf::Text label3(font);
        label3.setString("Notes:");
        label3.setCharacterSize(20);
        label3.setFillColor(sf::Color::White);
        label3.setPosition({50.f, 320.f});
        window->draw(label3);
        
        actionInput1->render(*window);
        actionInput2->render(*window);
        actionInput3->render(*window);
        btnActionSubmit->render(*window);
    } else if (currentState == AppState::DoctorViewHistory) {
        title.setString("View Patient History");
        window->draw(title);
        
        sf::Text label1(font);
        label1.setString("Enter Patient ID:");
        label1.setCharacterSize(20);
        label1.setFillColor(sf::Color::White);
        label1.setPosition({50.f, 160.f});
        window->draw(label1);
        
        actionInput1->render(*window);
        btnActionSubmit->render(*window);
        
        int patId = StringUtils::stringToInt(actionInput1->getText());
        if (patId > 0 && StringUtils::stringLength(actionMessage) > 0 && StringUtils::stringCompare(actionMessage, "Showing records below.") == 0) {
            int yPos = 300;
            Prescription** allRx = prescriptions.getAll();
            for (int i = 0; i < prescriptions.size(); ++i) {
                Prescription* p = allRx[i];
                if (p && p->getPatientId() == patId) {
                    char buf[300];
                    char idStr[20];
                    StringUtils::intToString(p->getId(), idStr);
                    
                    StringUtils::stringCopy(buf, "Rx ID: ");
                    StringUtils::stringConcat(buf, idStr);
                    StringUtils::stringConcat(buf, " | Meds: ");
                    StringUtils::stringConcat(buf, p->getMedicines());
                    StringUtils::stringConcat(buf, " | Notes: ");
                    StringUtils::stringConcat(buf, p->getNotes());
                    
                    sf::Text row(font);
                    row.setString(buf);
                    row.setCharacterSize(16);
                    row.setFillColor(sf::Color::White);
                    row.setPosition({50.f, (float)yPos});
                    window->draw(row);
                    yPos += 30;
                }
            }
        }
    }
    
    if (StringUtils::stringLength(actionMessage) > 0) {
        sf::Text msg(font);
        msg.setString(actionMessage);
        msg.setCharacterSize(20);
        msg.setFillColor(sf::Color::Yellow);
        msg.setPosition({50.f, 480.f});
        window->draw(msg);
    }
    
    btnActionBack->render(*window);
}

void System::updateAdminDashboard() {
    for (int i = 0; i < 10; ++i) {
        btnAdminMenu[i]->update(*window);
        if (btnAdminMenu[i]->checkClick()) {
            actionMessage[0] = '\0';
            actionInput1->clear();
            actionInput2->clear();
            actionInput3->clear();
            actionInput4->clear();
            actionInput5->clear();
            
            if (i == 0) currentState = AppState::AdminAddDoctor;
            else if (i == 1) currentState = AppState::AdminRemoveDoctor;
            else if (i == 2) currentState = AppState::AdminViewPatients;
            else if (i == 3) currentState = AppState::AdminViewDoctors;
            else if (i == 4) currentState = AppState::AdminViewAppts;
            else if (i == 5) currentState = AppState::AdminViewUnpaidBills;
            else if (i == 6) currentState = AppState::AdminDischargePatient;
            else if (i == 7) currentState = AppState::AdminSecurityLog;
            else if (i == 8) currentState = AppState::AdminDailyReport;
            else if (i == 9) { // Logout
                currentUser = nullptr;
                currentState = AppState::MainMenu;
            }
        }
    }
}

void System::renderAdminDashboard() {
    sf::RectangleShape sidebar({310.f, 720.f});
    sidebar.setFillColor(sf::Color(35, 35, 45)); // Dark sidebar
    sidebar.setPosition({0.f, 0.f});
    window->draw(sidebar);

    sf::Text nameText(font);
    nameText.setString("MEDICORE");
    nameText.setCharacterSize(26);
    nameText.setFillColor(sf::Color::White);
    nameText.setStyle(sf::Text::Bold);
    nameText.setPosition({50.f, 18.f});
    window->draw(nameText);

    sf::Text roleTag(font);
    roleTag.setString("Admin Portal");
    roleTag.setCharacterSize(14);
    roleTag.setFillColor(sf::Color(140, 160, 190));
    roleTag.setPosition({50.f, 50.f});
    window->draw(roleTag);

    sf::Text userText(font);
    char buffer[100];
    if (currentUser) StringUtils::stringCopy(buffer, currentUser->getName());
    userText.setString(buffer);
    userText.setCharacterSize(15);
    userText.setFillColor(sf::Color(200, 230, 255));
    userText.setPosition({20.f, 670.f});
    window->draw(userText);

    for (int i = 0; i < 10; ++i) btnAdminMenu[i]->render(*window);
}

void System::updateAdminAction() {
    actionInput1->setPosition({300.f, 150.f});
    actionInput2->setPosition({300.f, 230.f});
    actionInput3->setPosition({300.f, 310.f});
    actionInput4->setPosition({300.f, 390.f});
    actionInput5->setPosition({300.f, 470.f});
    
    btnActionSubmit->setPosition({300.f, 550.f});
    btnActionBack->setPosition({470.f, 550.f});

    if (currentState == AppState::AdminRemoveDoctor || currentState == AppState::AdminDischargePatient) {
        btnActionSubmit->setPosition({300.f, 230.f});
        btnActionBack->setPosition({470.f, 230.f});
    } else if (currentState >= AppState::AdminViewPatients && currentState <= AppState::AdminDailyReport && currentState != AppState::AdminDischargePatient) {
        btnActionBack->setPosition({470.f, 50.f});
    }

    if (currentState == AppState::AdminAddDoctor) {
        actionInput1->update(*window);
        actionInput2->update(*window);
        actionInput3->update(*window);
        actionInput4->update(*window);
        actionInput5->update(*window);
    } else if (currentState == AppState::AdminRemoveDoctor || currentState == AppState::AdminDischargePatient) {
        actionInput1->update(*window);
    }

    if (currentState == AppState::AdminAddDoctor || currentState == AppState::AdminRemoveDoctor || currentState == AppState::AdminDischargePatient) {
        btnActionSubmit->update(*window);
    }
    btnActionBack->update(*window);

    if (btnActionBack->checkClick()) {
        currentState = AppState::AdminDashboard;
        return;
    }

    if (btnActionSubmit->checkClick()) {
        if (currentState == AppState::AdminAddDoctor) {
            int newId = generateDoctorId();
            float fee = StringUtils::stringToFloat(actionInput5->getText());
            Doctor* d = new Doctor(newId, actionInput1->getText(), actionInput2->getText(), actionInput3->getText(), actionInput4->getText(), fee);
            doctors.add(d);
            FileHandler::saveAllDoctors(doctors);
            StringUtils::stringCopy(actionMessage, "Doctor added successfully.");
        } else if (currentState == AppState::AdminRemoveDoctor) {
            int docId = StringUtils::stringToInt(actionInput1->getText());
            if (doctors.findById(docId)) {
                doctors.removeById(docId);
                FileHandler::saveAllDoctors(doctors);
                StringUtils::stringCopy(actionMessage, "Doctor removed.");
            } else {
                StringUtils::stringCopy(actionMessage, "Doctor not found.");
            }
        } else if (currentState == AppState::AdminDischargePatient) {
            int patId = StringUtils::stringToInt(actionInput1->getText());
            if (patients.findById(patId)) {
                FileHandler::dischargePatientRecords(patId, patients, appointments, prescriptions, bills);
                StringUtils::stringCopy(actionMessage, "Patient discharged and records archived.");
            } else {
                StringUtils::stringCopy(actionMessage, "Patient not found.");
            }
        }
    }
}

void System::renderAdminAction() {
    sf::Text title(font);
    title.setCharacterSize(30);
    title.setFillColor(sf::Color::White);
    title.setPosition({50.f, 30.f});

    if (currentState == AppState::AdminAddDoctor) {
        title.setString("Add Doctor");
        window->draw(title);
        
        const char* labels[] = {"Name:", "Specialization:", "Contact:", "Password:", "Fee:"};
        for (int i = 0; i < 5; ++i) {
            sf::Text label(font);
            label.setString(labels[i]);
            label.setCharacterSize(20);
            label.setFillColor(sf::Color::White);
            label.setPosition({50.f, 160.f + (i * 80.f)});
            window->draw(label);
        }
        
        actionInput1->render(*window);
        actionInput2->render(*window);
        actionInput3->render(*window);
        actionInput4->render(*window);
        actionInput5->render(*window);
        btnActionSubmit->render(*window);
    } else if (currentState == AppState::AdminRemoveDoctor || currentState == AppState::AdminDischargePatient) {
        title.setString(currentState == AppState::AdminRemoveDoctor ? "Remove Doctor" : "Discharge Patient");
        window->draw(title);
        
        sf::Text label1(font);
        label1.setString("Enter ID:");
        label1.setCharacterSize(20);
        label1.setFillColor(sf::Color::White);
        label1.setPosition({50.f, 160.f});
        window->draw(label1);
        
        actionInput1->render(*window);
        btnActionSubmit->render(*window);
    } else if (currentState == AppState::AdminViewPatients) {
        title.setString("All Patients");
        window->draw(title);
        
        int yPos = 100;
        Patient** allPat = patients.getAll();
        for (int i = 0; i < patients.size(); ++i) {
            if (allPat[i]) {
                char buf[300];
                char idStr[20];
                StringUtils::intToString(allPat[i]->getId(), idStr);
                StringUtils::stringCopy(buf, "ID: ");
                StringUtils::stringConcat(buf, idStr);
                StringUtils::stringConcat(buf, " | ");
                StringUtils::stringConcat(buf, allPat[i]->getName());
                
                sf::Text row(font);
                row.setString(buf);
                row.setCharacterSize(16);
                row.setFillColor(sf::Color::White);
                row.setPosition({50.f, (float)yPos});
                window->draw(row);
                yPos += 30;
            }
        }
    } else if (currentState == AppState::AdminViewDoctors) {
        title.setString("All Doctors");
        window->draw(title);
        
        int yPos = 100;
        Doctor** allDoc = doctors.getAll();
        for (int i = 0; i < doctors.size(); ++i) {
            if (allDoc[i]) {
                char buf[300];
                char idStr[20];
                StringUtils::intToString(allDoc[i]->getId(), idStr);
                StringUtils::stringCopy(buf, "ID: ");
                StringUtils::stringConcat(buf, idStr);
                StringUtils::stringConcat(buf, " | ");
                StringUtils::stringConcat(buf, allDoc[i]->getName());
                StringUtils::stringConcat(buf, " | ");
                StringUtils::stringConcat(buf, allDoc[i]->getSpecialization());
                
                sf::Text row(font);
                row.setString(buf);
                row.setCharacterSize(16);
                row.setFillColor(sf::Color::White);
                row.setPosition({50.f, (float)yPos});
                window->draw(row);
                yPos += 30;
            }
        }
    } else if (currentState == AppState::AdminViewAppts) {
        title.setString("All Appointments");
        window->draw(title);
        
        int yPos = 100;
        Appointment** allAppts = appointments.getAll();
        for (int i = 0; i < appointments.size(); ++i) {
            if (allAppts[i]) {
                char buf[300];
                char idStr[20], pStr[20], dStr[20];
                StringUtils::intToString(allAppts[i]->getId(), idStr);
                StringUtils::intToString(allAppts[i]->getPatientId(), pStr);
                StringUtils::intToString(allAppts[i]->getDoctorId(), dStr);
                
                StringUtils::stringCopy(buf, "ID: ");
                StringUtils::stringConcat(buf, idStr);
                StringUtils::stringConcat(buf, " | Pat: ");
                StringUtils::stringConcat(buf, pStr);
                StringUtils::stringConcat(buf, " | Doc: ");
                StringUtils::stringConcat(buf, dStr);
                StringUtils::stringConcat(buf, " | Status: ");
                StringUtils::stringConcat(buf, allAppts[i]->getStatus());
                
                sf::Text row(font);
                row.setString(buf);
                row.setCharacterSize(16);
                row.setFillColor(sf::Color::White);
                row.setPosition({50.f, (float)yPos});
                window->draw(row);
                yPos += 30;
            }
        }
    } else if (currentState == AppState::AdminViewUnpaidBills) {
        title.setString("Unpaid Bills");
        window->draw(title);
        
        int yPos = 100;
        Bill** allBills = bills.getAll();
        for (int i = 0; i < bills.size(); ++i) {
            if (allBills[i] && StringUtils::stringCompare(allBills[i]->getStatus(), "Unpaid") == 0) {
                char buf[300];
                char idStr[20], pStr[20], amtStr[20];
                StringUtils::intToString(allBills[i]->getId(), idStr);
                StringUtils::intToString(allBills[i]->getPatientId(), pStr);
                StringUtils::floatToString(allBills[i]->getAmount(), amtStr);
                
                StringUtils::stringCopy(buf, "Bill ID: ");
                StringUtils::stringConcat(buf, idStr);
                StringUtils::stringConcat(buf, " | Pat ID: ");
                StringUtils::stringConcat(buf, pStr);
                StringUtils::stringConcat(buf, " | Amt: PKR ");
                StringUtils::stringConcat(buf, amtStr);
                
                sf::Text row(font);
                row.setString(buf);
                row.setCharacterSize(16);
                row.setFillColor(sf::Color::White);
                row.setPosition({50.f, (float)yPos});
                window->draw(row);
                yPos += 30;
            }
        }
    } else if (currentState == AppState::AdminSecurityLog) {
        title.setString("Security Log");
        window->draw(title);
        
        std::ifstream file("security_log.txt");
        if (file.is_open()) {
            char buf[1000];
            buf[0] = '\0';
            char line[100];
            int count = 0;
            while (file.getline(line, 100) && count < 15) {
                StringUtils::stringConcat(buf, line);
                StringUtils::stringConcat(buf, "\n");
                count++;
            }
            file.close();
            
            sf::Text row(font);
            row.setString(buf);
            row.setCharacterSize(16);
            row.setFillColor(sf::Color::White);
            row.setPosition({50.f, 100.f});
            window->draw(row);
        }
    } else if (currentState == AppState::AdminDailyReport) {
        title.setString("Daily Report");
        window->draw(title);
        
        char buf[500];
        char pStr[20], dStr[20], aStr[20], bStr[20];
        StringUtils::intToString(patients.size(), pStr);
        StringUtils::intToString(doctors.size(), dStr);
        StringUtils::intToString(appointments.size(), aStr);
        StringUtils::intToString(bills.size(), bStr);
        
        StringUtils::stringCopy(buf, "Total Patients: ");
        StringUtils::stringConcat(buf, pStr);
        StringUtils::stringConcat(buf, "\nTotal Doctors: ");
        StringUtils::stringConcat(buf, dStr);
        StringUtils::stringConcat(buf, "\nTotal Appointments: ");
        StringUtils::stringConcat(buf, aStr);
        StringUtils::stringConcat(buf, "\nTotal Bills: ");
        StringUtils::stringConcat(buf, bStr);
        
        sf::Text row(font);
        row.setString(buf);
        row.setCharacterSize(24);
        row.setFillColor(sf::Color::White);
        row.setPosition({50.f, 150.f});
        window->draw(row);
    }
    
    if (StringUtils::stringLength(actionMessage) > 0) {
        sf::Text msg(font);
        msg.setString(actionMessage);
        msg.setCharacterSize(20);
        msg.setFillColor(sf::Color::Yellow);
        msg.setPosition({50.f, 620.f});
        window->draw(msg);
    }
    
    btnActionBack->render(*window);
}

int System::generateAppointmentId() {
    int max = 0;
    Appointment** all = appointments.getAll();
    for (int i = 0; i < appointments.size(); ++i) {
        if (all[i] && all[i]->getId() > max) max = all[i]->getId();
    }
    return max + 1;
}

int System::generateBillId() {
    int max = 0;
    Bill** all = bills.getAll();
    for (int i = 0; i < bills.size(); ++i) {
        if (all[i] && all[i]->getId() > max) max = all[i]->getId();
    }
    return max + 1;
}

int System::generatePrescriptionId() {
    int max = 0;
    Prescription** all = prescriptions.getAll();
    for (int i = 0; i < prescriptions.size(); ++i) {
        if (all[i] && all[i]->getId() > max) max = all[i]->getId();
    }
    return max + 1;
}

int System::generateDoctorId() {
    int max = 0;
    Doctor** all = doctors.getAll();
    for (int i = 0; i < doctors.size(); ++i) {
        if (all[i] && all[i]->getId() > max) max = all[i]->getId();
    }
    return max + 1;
}
