#ifndef SYSTEM_H
#define SYSTEM_H

#include "Storage.h"
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "GUIComponents.h"

enum class AppState {
    MainMenu,
    LoginMenu,
    PatientDashboard,
    DoctorDashboard,
    AdminDashboard,
    // Patient Action States
    PatientTopUp,
    PatientBookAppt,
    PatientCancelAppt,
    PatientPayBill,
    PatientViewAppts,
    PatientViewRecords,
    PatientViewBills,
    // Doctor Action States
    DoctorViewAppts,
    DoctorMarkComplete,
    DoctorMarkNoShow,
    DoctorWritePrescription,
    DoctorViewHistory,
    // Admin Action States
    AdminAddDoctor,
    AdminRemoveDoctor,
    AdminViewPatients,
    AdminViewDoctors,
    AdminViewAppts,
    AdminViewUnpaidBills,
    AdminDischargePatient,
    AdminSecurityLog,
    AdminDailyReport
};

class System {
private:
    Storage<Patient*> patients;
    Storage<Doctor*> doctors;
    Storage<Admin*> admins;
    Storage<Appointment*> appointments;
    Storage<Bill*> bills;
    Storage<Prescription*> prescriptions;

    Person* currentUser;
    AppState currentState;
    int currentLoginRole; // 1 = Patient, 2 = Doctor, 3 = Admin

    sf::RenderWindow* window;
    sf::Font font;

    // GUI Elements for Main Menu
    UIButton* btnLoginPatient;
    UIButton* btnLoginDoctor;
    UIButton* btnLoginAdmin;
    UIButton* btnExit;

    // GUI Elements for Login
    UIInputBox* inputId;
    UIInputBox* inputPassword;
    UIButton* btnSubmitLogin;
    UIButton* btnBackToMain;
    int loginAttempts;
    char loginErrorMessage[100];

    // GUI Elements for Dashboards
    UIButton* btnPatientMenu[8];
    UIButton* btnDoctorMenu[6];
    UIButton* btnAdminMenu[10];

    // Shared Action Elements for Workflows
    UIInputBox* actionInput1;
    UIInputBox* actionInput2;
    UIInputBox* actionInput3;
    UIInputBox* actionInput4;
    UIInputBox* actionInput5;
    UIButton* btnActionSubmit;
    UIButton* btnActionBack;
    char actionMessage[2000]; // For success/error or rendering lists of data

    void initGUI();
    void cleanupGUI();

    void updateMainMenu();
    void renderMainMenu();

    void updateLoginMenu();
    void renderLoginMenu();

    void updatePatientDashboard();
    void renderPatientDashboard();
    
    void updatePatientAction();
    void renderPatientAction();

    void updateDoctorDashboard();
    void renderDoctorDashboard();

    void updateDoctorAction();
    void renderDoctorAction();

    void updateAdminDashboard();
    void renderAdminDashboard();

    void updateAdminAction();
    void renderAdminAction();

    bool attemptLogin();

    // Helpers
    int generateAppointmentId();
    int generateBillId();
    int generatePrescriptionId();
    int generateDoctorId();
    void getCurrentDate(char* dest);

public:
    System();
    ~System();
    void start();
};

#endif
