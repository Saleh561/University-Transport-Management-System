#ifndef CLASSES_H
#define CLASSES_H

#include<iostream>
#include<fstream>
#include<string>
using namespace std;

template <typename T>
T findMax(T a, T b)
{
    return(a > b) ? a : b;
}

template <typename T>
T calcTotal(T base, T finePerDay, int days)
{
    if(days > 0) return base + (finePerDay * days);
    return base;
}

class User
{
protected:
    int userID;
    string name;
    string password;
    string role;
    static int totalUsers;

public:
    User();
    User(int id, string n, string p, string r);
    User(const User &other);
    virtual ~User();
    User& operator=(const User &other);

    int getUserID()   const;
    string getName()     const;
    string getPassword() const;
    string getRole()     const;
    static int getTotalUsers();

    void setName (string n);
    void setPassword(string p);

    virtual void displayInfo() const = 0;
    virtual string toFileLine()  const = 0;

    friend ostream& operator<<(ostream &out, const User &u);
};

class Student : public User
{
private:
    string regNumber;
    string program;
    bool   hasTransport;

public:
    Student();
    Student(int id, string n, string p, string reg, string prog);
    Student(const Student &other);
    ~Student();
    Student& operator=(const Student &other);

    string getRegNumber()	const;
    string getProgram()      const;
    bool getHasTransport() const;
    void setHasTransport(bool val);

    void displayInfo() const;
    string toFileLine()  const;

    bool operator==(const Student &other) const;
};

class Admin : public User
{
private:
    string designation;

public:
    Admin();
    Admin(int id, string n, string p, string desig);
    Admin(const Admin &other);
    ~Admin();
    Admin& operator=(const Admin &other);

    string getDesignation() const;

    void   displayInfo() const;
    string toFileLine()  const;
};

class Vehicle
{
protected:
    int vehicleID;
    string vehicleNumber;
    string driverName;
    int capacity;
    int seatsBooked;
    static int totalVehicles;

public:
    Vehicle();
    Vehicle(int id, string vn, string dr, int cap);
    Vehicle(const Vehicle &other);
    virtual ~Vehicle();
    Vehicle& operator=(const Vehicle &other);

    int getVehicleID()      const;
    string getVehicleNumber()  const;
    string getDriverName()     const;
    int getCapacity()       const;
    int getSeatsBooked()    const;
    int getAvailableSeats() const;
    static int getTotalVehicles();

    void setDriverName(string d);
    void setCapacity  (int c);

    bool bookSeat();
    bool cancelSeat();

    virtual string getType()        const = 0;
    virtual double getMonthlyFee()  const = 0;
    virtual int getRouteID()     const = 0;
    virtual void setRouteID(int r)      = 0;
    virtual void displayInfo()    const = 0;
    virtual string toFileLine()     const = 0;

    bool operator==(const Vehicle &other) const;
    friend ostream& operator<<(ostream &out, const Vehicle &v);
};

class Bus : public Vehicle
{
private:
    int routeID;
    double monthlyFee;

public:
    Bus();
    Bus(int id, string vn, string dr, int cap, double fee);
    Bus(const Bus &other);
    ~Bus();
    Bus& operator=(const Bus &other);

    int getRouteID()     const;
    void setRouteID(int r);
    void setMonthlyFee(double f);

    string getType()       const;
    double getMonthlyFee() const;
    void displayInfo()   const;
    string toFileLine()    const;
};

class Van : public Vehicle
{
private:
    int routeID;
    double monthlyFee;

public:
    Van();
    Van(int id, string vn, string dr, int cap, double fee);
    Van(const Van &other);
    ~Van();
    Van& operator=(const Van &other);

    int getRouteID()     const;
    void setRouteID(int r);
    void setMonthlyFee(double f);

    string getType()       const;
    double getMonthlyFee() const;
    void displayInfo()   const;
    string toFileLine()    const;
};

class Route
{
private:
    int routeID;
    string startPoint;
    string endPoint;
    double distanceKm;
    int assignedVehicleID;
    static int totalRoutes;

public:
    Route();
    Route(int id, string s, string e, double d);
    Route(const Route &other);
    ~Route();
    Route& operator=(const Route &other);

    int getRouteID()           const;
    string getStartPoint()        const;
    string getEndPoint()          const;
    double getDistanceKm()        const;
    int getAssignedVehicleID() const;
    static int getTotalRoutes();

    void setAssignedVehicleID(int id);

    void displayInfo() const;
    string toFileLine()  const;

    bool operator==(const Route &other) const;
    friend ostream& operator<<(ostream &out, const Route &r);
};

class Bill
{
private:
    int billID;
    double baseFee;
    double fineAmount;
    int overdueDays;
    bool isPaid;
    string dueDate;
    static int totalBills;

public:
    Bill();
    Bill(int id, double fee, string due);
    Bill(const Bill &other);
    ~Bill();
    Bill& operator=(const Bill &other);

    int getBillID()     const;
    double getBaseFee()    const;
    double getFineAmount() const;
    bool getIsPaid()     const;
    string getDueDate()    const;
    static int getTotalBills();

    void setOverdueDays(int d);
    void markPaid();

    double getTotalDue() const;
    void applyFine(int days);
    void displayInfo() const;
    string toFileLine()  const;

    Bill& operator+=(double extra);
    friend ostream& operator<<(ostream &out, const Bill &b);
};

class Registration
{
private:
    int regID;
    int studentID;
    int routeID;
    int vehicleID;
    string status;
    string applyDate;
    Bill bill;
    static int totalRegistrations;

public:
    Registration();
    Registration(int id, int stuID, int rID, int vID,
                 string date, double fee, string dueDate);
    Registration(const Registration &other);
    ~Registration();
    Registration& operator=(const Registration &other);

    int getRegID()     const;
    int getStudentID() const;
    int getRouteID()   const;
    int getVehicleID() const;
    string getStatus()    const;
    string getApplyDate() const;
    Bill& getBill();
    static int getTotalRegistrations();

    void setStatus(string s);
    bool isApproved() const;

    void displayInfo() const;
    string toFileLine()  const;

    bool operator==(const Registration &other) const;
    friend ostream& operator<<(ostream &out, const Registration &r);
};

#endif