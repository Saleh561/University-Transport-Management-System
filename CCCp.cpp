#include"classes.h"

	int User::totalUsers = 0;
	int Vehicle::totalVehicles = 0;
	int Route::totalRoutes = 0;
		int Bill::totalBills = 0;
	int Registration::totalRegistrations = 0;

	User::User()
	    : userID(0), name(""), password(""), role("") {}
	
	User::User(int id, string n, string p, string r)
	    : userID(id), name(n), password(p), role(r)
	{
	    if(id > totalUsers) 
		totalUsers = id;
	}
	
	User::User(const User &other)
	    : userID(other.userID), name(other.name),
	      password(other.password), role(other.role) {}
	
	User::~User() {}
	
	User& User::operator=(const User &other)
	{
	    if (this != &other)
	    {
	        this->userID = other.userID;
	        this->name = other.name;
	        this->password = other.password;
	        this->role = other.role;
		    }
	    return *this;
	}
	
	int User::getUserID() const 
		{ return userID; }
	string User::getName() const { return name; }
	string User::getPassword() const { return password; }
	string User::getRole() const { return role; }
	int User::getTotalUsers() { return totalUsers; }
	
	void User::setName(string n) { this->name = n; }
	void User::setPassword(string p) { this->password = p; }
	
	ostream& operator<<(ostream &out, const User &u)
	{
	    out<<"["<<u.role<<" #"<<u.userID<<"] "<<u.name;
	    return out;
	}
	
	Student::Student()
	    : User(), regNumber(""), program(""), hasTransport(false)
	{
	    this->role = "student";
	    ++totalUsers;
	}
	
	Student::Student(int id, string n, string p, string reg, string prog)
	    : User(id, n, p, "student"),
      	regNumber(reg), program(prog), hasTransport(false) {}
	
	Student::Student(const Student &other)
	    : User(other), regNumber(other.regNumber),
	      program(other.program), hasTransport(other.hasTransport) {}
	
	Student::~Student() {}
	
	Student& Student::operator=(const Student &other)
	{
	    if (this != &other)
	    {
	        User::operator=(other);
	        this->regNumber = other.regNumber;
	        this->program = other.program;
	        this->hasTransport = other.hasTransport;
	    }
	    return *this;
	}
	
	string Student::getRegNumber() const { return regNumber; }
	string Student::getProgram() const { return program; }
	bool Student::getHasTransport() const { return hasTransport; }
	void Student::setHasTransport(bool v) { this->hasTransport = v; }
	
	void Student::displayInfo() const
	{
	    cout<<"  Student ID : "<<userID<<endl;
	    cout<<"  Name       : "<<name<<endl;
	    cout<<"  Reg No     : "<<regNumber<<endl;
    	cout<<"  Program    : "<<program<<endl;
		    cout<<"  Transport  : "<<(hasTransport ? "Registered" : "Not Registered")<<endl;
	}
	
	string Student::toFileLine() const
	{
	    return "student|"+to_string(userID)+"|"+name+"|"+
	           password+"|"+regNumber+"|"+program+"|"+
	           (hasTransport ? "1" : "0");
	}
	
	bool Student::operator==(const Student &other) const
	{
	    return (this->userID == other.userID);
	}
	
	Admin::Admin() : User(), designation("Admin")
	{
	    this->role = "admin";
	    ++totalUsers;
	}
	
	Admin::Admin(int id, string n, string p, string desig)
	    : User(id, n, p, "admin"), designation(desig) {}
	
	Admin::Admin(const Admin &other)
	    : User(other), designation(other.designation) {}
	
	Admin::~Admin() {}

	Admin& Admin::operator=(const Admin &other)
	{
	    if (this != &other)
	    {
	        User::operator=(other);
	        this->designation = other.designation;
	    }
	    return *this;
	}
	
	string Admin::getDesignation() const { return designation; }
	
	void Admin::displayInfo() const
	{
	    cout<<"  Admin ID     : "<<userID<<endl;
	    cout<<"  Name         : "<<name<<endl;
	    cout<<"  Designation  : "<<designation<<endl;
	}
	
	string Admin::toFileLine() const
	{
	    return "admin|"+to_string(userID)+"|"+name+"|"+
	           password+"|"+designation;
	}
	
	Vehicle::Vehicle()
	    : vehicleID(0), vehicleNumber(""), driverName(""),
	      capacity(0), seatsBooked(0) {}
	
	Vehicle::Vehicle(int id, string vn, string dr, int cap)
	    : vehicleID(id), vehicleNumber(vn), driverName(dr),
	      capacity(cap), seatsBooked(0)
	{
	    if (id > totalVehicles) totalVehicles = id;
	}
	
	Vehicle::Vehicle(const Vehicle &other)
	    : vehicleID(other.vehicleID), vehicleNumber(other.vehicleNumber),
	      driverName(other.driverName), capacity(other.capacity),
	      seatsBooked(other.seatsBooked) {}
	
	Vehicle::~Vehicle() {}
	
	Vehicle& Vehicle::operator=(const Vehicle &other)
	{
	    if (this != &other)
	    {
	        this->vehicleID = other.vehicleID;
	        this->vehicleNumber = other.vehicleNumber;
	        this->driverName = other.driverName;
	        this->capacity = other.capacity;
	        this->seatsBooked = other.seatsBooked;
	    }
		    return *this;
	}
	
	int Vehicle::getVehicleID() const { return vehicleID; }
	string Vehicle::getVehicleNumber() const { return vehicleNumber; }
	string Vehicle::getDriverName() const { return driverName; }
	int Vehicle::getCapacity() const { return capacity; }
	int Vehicle::getSeatsBooked() const { return seatsBooked; }
	int Vehicle::getAvailableSeats() const { return capacity - seatsBooked; }
	int Vehicle::getTotalVehicles() { return totalVehicles; }
	
		void Vehicle::setDriverName(string d) { this->driverName = d; }
	void Vehicle::setCapacity(int c) { this->capacity = c; }
	
	bool Vehicle::bookSeat()
		{
	    if(seatsBooked < capacity) { seatsBooked++; return true; }
	    return false;
	}
	
	bool Vehicle::cancelSeat()
	{
	    if(seatsBooked > 0) { seatsBooked--; return true; }
	    return false;
	}
	
	bool Vehicle::operator==(const Vehicle &other) const
	{
	    return (this->vehicleID == other.vehicleID);
	}
	
	ostream& operator<<(ostream &out, const Vehicle &v)
	{
	    out<<"["<<v.getType()<<" #"<<v.vehicleID<<"] "
	        <<v.vehicleNumber<<" Seats: "<<v.seatsBooked<<"/"<<v.capacity;
	    return out;
	}
	
	Bus::Bus()
	    : Vehicle(), routeID(0), monthlyFee(3500.0) {}
	
	Bus::Bus(int id, string vn, string dr, int cap, double fee)
	    : Vehicle(id, vn, dr, cap), routeID(0), monthlyFee(fee)
	{
	    ++totalVehicles;
	}
	
	Bus::Bus(const Bus &other)
	    : Vehicle(other), routeID(other.routeID), monthlyFee(other.monthlyFee) {}
	
	Bus::~Bus() {}

	Bus& Bus::operator=(const Bus &other)
	{
	    if (this != &other)
	    {
	        Vehicle::operator=(other);
	        this->routeID = other.routeID;
	        this->monthlyFee = other.monthlyFee;
	    }
	    return *this;
	}
	
	int Bus::getRouteID() const { return routeID; }
	void Bus::setRouteID(int r) { this->routeID = r; }
	void Bus::setMonthlyFee(double f) { this->monthlyFee = f; }
	string Bus::getType() const { return "Bus"; }
	double Bus::getMonthlyFee() const { return monthlyFee; }
	
	void Bus::displayInfo() const
	{
	    cout<<"  ID          : "<<vehicleID<<endl;
	    cout<<"  Type        : Bus"<<endl;
	    cout<<"  Number      : "<<vehicleNumber<<endl;
	    cout<<"  Driver      : "<<driverName<<endl;
	    cout<<"  Capacity    : "<<capacity<<endl;
	    cout<<"  Booked      : "<<seatsBooked<<endl;
	    	cout<<"  Available   : "<<getAvailableSeats()<<endl;
	    cout<<"  Fee/Month   : Rs."<<monthlyFee<<endl;
	    cout<<"  Route ID    : "<<(routeID == 0 ? "Not Assigned" : to_string(routeID))<<endl;
		}
	
	string Bus::toFileLine() const
	{
	    return "Bus|"+to_string(vehicleID)+"|"+vehicleNumber+"|"+
	           driverName+"|"+to_string(capacity)+"|"+
	           to_string(seatsBooked)+"|"+to_string(monthlyFee)+"|"+
	           to_string(routeID);
	}

	Van::Van()
	    : Vehicle(), routeID(0), monthlyFee(2500.0) {}
	
	Van::Van(int id, string vn, string dr, int cap, double fee)
	    : Vehicle(id, vn, dr, cap), routeID(0), monthlyFee(fee)
	{
	    ++totalVehicles;
	}	
	
	Van::Van(const Van &other)
	    : Vehicle(other), routeID(other.routeID), monthlyFee(other.monthlyFee) {}
	
	Van::~Van() {}
	
	Van& Van::operator=(const Van &other)
	{
	    if (this != &other)
	    {
	        Vehicle::operator=(other);
	        this->routeID = other.routeID;
	        this->monthlyFee = other.monthlyFee;
	    	}
	    return *this;
	}
	
	int Van::getRouteID() const { return routeID; }
	void Van::setRouteID(int r) { this->routeID = r; }
	void Van::setMonthlyFee(double f) { this->monthlyFee = f; }
	string Van::getType() const { return "Van"; }
	double Van::getMonthlyFee() const { return monthlyFee; }
	
	void Van::displayInfo() const
	{
	    cout<<"  ID          : "<<vehicleID<<endl;
	    cout<<"  Type        : Van"<<endl;
	    cout<<"  Number      : "<<vehicleNumber<<endl;
	    cout<<"  Driver      : "<<driverName<<endl;
	    cout<<"  Capacity    : "<<capacity<<endl;
	    cout<<"  Booked      : "<<seatsBooked<<endl;
	    cout<<"  Available   : "<<getAvailableSeats()<<endl;
	    cout<<"  Fee/Month   : Rs."<<monthlyFee<<endl;
	    cout<<"  Route ID    : "<<(routeID == 0 ? "Not Assigned" : to_string(routeID))<<endl;
	}
	
	string Van::toFileLine() const
	{
	    return "Van|"+to_string(vehicleID)+"|"+vehicleNumber+"|"+
	           driverName+"|"+to_string(capacity)+"|"+
	           to_string(seatsBooked)+"|"+to_string(monthlyFee)+"|"+
	           to_string(routeID);
	}	
	
	Route::Route()
    	: routeID(0), startPoint(""), endPoint(""),
	      	distanceKm(0.0), assignedVehicleID(0) {}
	
	Route::Route(int id, string s, string e, double d)
	    : routeID(id), startPoint(s), endPoint(e),
	      distanceKm(d), assignedVehicleID(0)
	{	
	    if (id > totalRoutes) totalRoutes = id;
	}

	Route::Route(const Route &other)
	    : routeID(other.routeID), startPoint(other.startPoint),
	      endPoint(other.endPoint), distanceKm(other.distanceKm),
	      assignedVehicleID(other.assignedVehicleID) {}
	
	Route::~Route() {}
	
	Route& Route::operator=(const Route &other)
	{
	    if (this != &other)
	    {
	        this->routeID = other.routeID;
	        this->startPoint = other.startPoint;
	        this->endPoint = other.endPoint;
    	    this->distanceKm = other.distanceKm;
		        this->assignedVehicleID = other.assignedVehicleID;
	    }
	    return *this;
	}
	
	int Route::getRouteID() const { return routeID; }
	string Route::getStartPoint() const { return startPoint; }
	string Route::getEndPoint() const { return endPoint; }
	double Route::getDistanceKm() const { return distanceKm; }
	int Route::getAssignedVehicleID() const { return assignedVehicleID; }
	int Route::getTotalRoutes() { return totalRoutes; }
	
	void Route::setAssignedVehicleID(int id) { this->assignedVehicleID = id; }
	
	void Route::displayInfo() const
	{
	    cout<<"  Route ID    : "<<routeID<<endl;
	    cout<<"  From        : "<<startPoint<<endl;
	    cout<<"  To          : "<<endPoint<<endl;
	    cout<<"  Distance    : "<<distanceKm<<" km"<<endl;
	    cout<<"  Vehicle     : "<<(assignedVehicleID == 0 ? "Not Assigned" : to_string(assignedVehicleID))<<endl;
	}
	
	string Route::toFileLine() const
	{
	    return to_string(routeID)+"|"+startPoint+"|"+
	           endPoint+"|"+to_string(distanceKm)+"|"+
	           to_string(assignedVehicleID);
	}
	
	bool Route::operator==(const Route &other) const
	{
	    return (this->routeID == other.routeID);
	}
	
	ostream& operator<<(ostream &out, const Route &r)
	{
	    out<<"[Route #"<<r.routeID<<"] "
	        <<r.startPoint<<" -> "<<r.endPoint
	        <<" ("<<r.distanceKm<<" km)";
	    return out;
	}
	
	Bill::Bill()
    	: billID(0), baseFee(0.0), fineAmount(0.0),
      	overdueDays(0), isPaid(false), dueDate("") {}
	
	Bill::Bill(int id, double fee, string due)
	    : billID(id), baseFee(fee), fineAmount(0.0),
	      overdueDays(0), isPaid(false), dueDate(due)
	{
    if (id > totalBills) totalBills = id;
	}
	
	Bill::Bill(const Bill &other)
	    : billID(other.billID), baseFee(other.baseFee),
	      fineAmount(other.fineAmount), overdueDays(other.overdueDays),
	      isPaid(other.isPaid), dueDate(other.dueDate) {}
	
	Bill::~Bill() {}

	Bill& Bill::operator=(const Bill &other)
	{
	    if (this != &other)
	    {
	        this->billID = other.billID;
	        this->baseFee = other.baseFee;
	        this->fineAmount = other.fineAmount;
	        this->overdueDays = other.overdueDays;
	        this->isPaid = other.isPaid;
	        this->dueDate = other.dueDate;
    	}
	    return *this;
		}
	
	int Bill::getBillID() const { return billID; }
	double Bill::getBaseFee() const { return baseFee; }
	double Bill::getFineAmount() const { return fineAmount; }
		bool Bill::getIsPaid() const { return isPaid; }
	string Bill::getDueDate() const { return dueDate; }
	int Bill::getTotalBills() { return totalBills; }
	
	void Bill::setOverdueDays(int d) { this->overdueDays = d; }
	void Bill::markPaid() { this->isPaid = true; }
	
	double Bill::getTotalDue() const
	{
	    return calcTotal<double>(baseFee, 50.0, overdueDays);
	}
	
	void Bill::applyFine(int days)
	{
		    this->overdueDays = days;
	    this->fineAmount = days * 50.0;
	}

	void Bill::displayInfo() const
		{
	    cout<<"  Bill ID     : "<<billID<<endl;
	    cout<<"  Base Fee    : Rs."<<baseFee<<endl;
	    cout<<"  Fine        : Rs."<<fineAmount<<endl;
	    cout<<"  Total Due   : Rs."<<getTotalDue()<<endl;
	    cout<<"  Due Date    : "<<dueDate<<endl;
	    cout<<"  Status      : "<<(isPaid ? "Paid" : "Unpaid")<<endl;
	}
	
	string Bill::toFileLine() const
	{
	    return to_string(billID)+"|"+to_string(baseFee)+"|"+
	           to_string(fineAmount)+"|"+to_string(overdueDays)+"|"+
	           (isPaid ? "1" : "0")+"|"+dueDate;
	}
	
	Bill& Bill::operator+=(double extra)
	{
	    this->fineAmount += extra;
    return *this;
	}
	
	ostream& operator<<(ostream &out, const Bill &b)
	{
	    out<<"[Bill #"<<b.billID<<"]"<<" Base:Rs."<<b.baseFee
	        <<" Fine:Rs."<<b.fineAmount
	        <<" Total:Rs."<<b.getTotalDue()
        <<(b.isPaid ? " [PAID]" : " [UNPAID]");
	    return out;
	}

	Registration::Registration()
	    : regID(0), studentID(0), routeID(0), vehicleID(0),
	      status("Pending"), applyDate(""), bill() {}
	
	Registration::Registration(int id, int stuID, int rID, int vID,
                           string date, double fee, string dueDate)
	    	: regID(id), studentID(stuID), routeID(rID), vehicleID(vID),
	      status("Pending"), applyDate(date), bill(id, fee, dueDate)
		{
    	if (id > totalRegistrations) totalRegistrations = id;
	}
	
	Registration::Registration(const Registration &other)
	    : regID(other.regID), studentID(other.studentID),
		      routeID(other.routeID), vehicleID(other.vehicleID),
	      status(other.status), applyDate(other.applyDate), bill(other.bill) {}
		
		Registration::~Registration() {}

	Registration& Registration::operator=(const Registration &other)
	{
	    if (this != &other)
	    {
	    	    this->regID = other.regID;
	        this->studentID = other.studentID;
	        this->routeID = other.routeID;
	        this->vehicleID = other.vehicleID;
	        this->status = other.status;
    	    this->applyDate = other.applyDate;
	        this->bill = other.bill;
	    }
	    return *this;
	}
		
	int Registration::getRegID() const { return regID; }
	int Registration::getStudentID() const { return studentID; }
	int Registration::getRouteID() const { return routeID; }
	int Registration::getVehicleID() const { return vehicleID; }
	string Registration::getStatus() const { return status; }
	string Registration::getApplyDate() const { return applyDate; }
	int Registration::getTotalRegistrations() { return totalRegistrations; }
	
	Bill& Registration::getBill() { return bill; }
	
	void Registration::setStatus(string s) { this->status = s; }
	
	bool Registration::isApproved() const
	{
	    return (this->status == "Approved");
	}
	
	void Registration::displayInfo() const
	{
	    cout<<"  Reg ID      : "<<regID<<endl;
	    cout<<"  Student ID  : "<<studentID<<endl;
	    cout<<"  Route ID    : "<<routeID<<endl;
    	cout<<"  Vehicle ID  : "<<vehicleID<<endl;
    	cout<<"  Status      : "<<status<<endl;
    	cout<<"  Apply Date  : "<<applyDate<<endl;
    	cout<<"  -- Bill --"<<endl;
    	bill	.displayInfo();
	}
	
	string Registration::toFileLine() const
	{
	    return to_string(regID)+"|"+to_string(studentID)+"|"+
	           to_string(routeID)+"|"+to_string(vehicleID)+"|"+
	           status+"|"+applyDate+"|"+bill.toFileLine();
	}
	
	bool Registration::operator==(const Registration &other) const
	{
	    return (this->regID == other.regID);
	}
	
		ostream& operator<<(ostream &out, const Registration &r)
		{
    	out<<"[Reg #"<<r.regID<<"]"<<" StuID:"<<r.studentID
	        <<" RouteID:"<<r.routeID<<" Status:"<<r.status;
	    return out;
	}
	
	const int MAX_USERS = 100;
	const int MAX_VEH = 50;
	const int MAX_ROUTES = 50;
	const int MAX_REGS = 200;
		
	User **users = nullptr;
	Vehicle **vehicles = nullptr;
	Route **routes = nullptr;
	Registration **regs = nullptr;
	
	int userCount = 0;
	int vehCount = 0;
	int routeCount = 0;
	int regCount = 0;
	
	User *loggedIn = nullptr;
	
		int strToInt(const string &s)
	{
	    int r = 0;
	    for(int i = 0; i < (int)s.size(); i++)
	        if(s[i] >= '0' && s[i] <= '9')
	            r = r * 10 + (s[i] - '0');
	    return r;
	}
		
	double strToDouble(const string &s)
	{
	    double r = 0.0, dec = 0.1;
	    bool dot = false;
    	for(int i = 0; i < (int)s.size(); i++)
    	{
	        if(s[i] == '.') { dot = true; continue; }
	        if(s[i] >= '0' && s[i] <= '9')
	        {
	            if(!dot) r = r * 10 + (s[i] - '0');
	            else { r += (s[i] - '0') * dec; dec /= 10; }
	        }
	    }
	    return r;
	}
	
	int 	splitLine(const string &line, string p[], int max)
	{
	    int cnt = 0;
	    string tok = "";
	    for(int i = 0; i <= (int)line.size(); i++)
    	{
        	if(i == (int)line.size() || line[i] == '|')
        	{
	            if(cnt < max) p[cnt++] = tok;
	            tok = "";
	        }
    	    else tok += line[i];
    	}
    	return cnt;
	}
	
	void printLine()
	{
    	cout<<"  ----------------------------------------"<<endl;
	}
	
void	 printHeader(const string &t)
	{
	    cout<<endl;
	    cout<<"  ========================================"<<endl;
	    cout<<"   "<<t<<endl;
	    cout<<"  ========================================"<<endl;
	}
	
	int getInt(const string &prompt)
	{
	    string s;
	    cout<<prompt;
	    getline(cin, s);
	    return strToInt(s);
	}
	
	double getDbl(const string &prompt)
	{
	    string s;
	    cout<<prompt;
	    getline(cin, s);
	    return strToDouble(s);
	}
	
	string getStr(const string &prompt)
	{
	    string s;
	    cout<<prompt;
		    getline(cin, s);
    	return s;
	}
	
	Vehicle* findVehicle(int id)
	{
	    for(int i = 0; i < vehCount; i++)
	    	    if(vehicles[i]->getVehicleID() == id) return vehicles[i];
	    return nullptr;
	}
		
	Route* findRoute(int id)
	{
	    for(int i = 0; i < routeCount; i++)
	        if(routes[i]->getRouteID() == id) return routes[i];
	    return nullptr;
	}
	
	Registration* findRegByStudent(int stuID)
	{
	    for(int i = 0; i < regCount; i++)
	        if(regs[i]->getStudentID() == stuID) return regs[i];
	    return nullptr;
	}
	
	int findRegIndex(int regID)
	{
	    for(int i = 0; i < regCount; i++)
	        if(regs[i]->getRegID() == regID) return i;
	    return -1;
	}
	
	int findUserIndex(int id)
	{
    	for(int i = 0; i < userCount; i++)
	        if(users[i]->getUserID() == id) return i;
	    return -1;
	}
	
	int nextUserID()
	{
	    int mx = 0;
	    for(int i = 0; i < userCount; i++)
	        if(users[i]->getUserID() > mx) mx = users[i]->getUserID();
	    return mx + 1;
	}
	
	int nextVehID()
	{
	    int mx = 0;
	    for(int i = 0; i < vehCount; i++)
	        if(vehicles[i]->getVehicleID() > mx) mx = vehicles[i]->getVehicleID();
	    return mx + 1;
	}
	
	int nextRouteID()
	{
	    int mx = 0;
	    for(int i = 0; i < routeCount; i++)
	        if(routes[i]->getRouteID() > mx) mx = routes[i]->getRouteID();
	    return mx + 1;
	}
	
	int nextRegID()
	{
	    int mx = 0;
	    for(int i = 0; i < regCount; i++)
	        if(regs[i]->getRegID() > mx) mx = regs[i]->getRegID();
	    return mx + 1;
	}
	
	void saveAllData()
	{
	    ofstream fu("users.txt");
	    for(int i = 0; i < userCount; i++)
	        fu<<users[i]->toFileLine()<<endl;
	    fu.close();
	
	    ofstream fv("vehicles.txt");
	    for(int i = 0; i < vehCount; i++)
	        fv<<vehicles[i]->toFileLine()<<endl;
	    fv.close();
	
	    ofstream fr("routes.txt");
	    for(int i = 0; i < routeCount; i++)
	        fr<<routes[i]->toFileLine()<<endl;
	    fr.close();
	
	    ofstream fg("registrations.txt");
	    for(int i = 0; i < regCount; i++)
	        fg<<regs[i]->toFileLine()<<endl;
	    fg.close();
	
	    cout<<"  Data saved."<<endl;
	}	

	void loadUsers()
	{
	    ifstream f("users.txt");
	    if(!f) return;
	    string line;
	    while(getline(f, line))
	    {
	        if(line.empty()) continue;
	        string p[7];
	        int cnt = splitLine(line, p, 7);
	        if(cnt < 1) continue;
	
	        if(p[0] == "student" && cnt >= 7)
	        {
	            Student *s = new Student(strToInt(p[1]), p[2], p[3], p[4], p[5]);
	            s->setHasTransport(p[6] == "1");
	            users[userCount++] = s;
	        }
	        else if(p[0] == "admin" && cnt >= 5)
	        {
	            Admin *a = new Admin(strToInt(p[1]), p[2], p[3], p[4]);
	            users[userCount++] = a;
	        }
	    }
	    f.close();
	}
	
	void loadVehicles()
	{
	    ifstream f("vehicles.txt");
	    if(!f) return;
	    string line;
    	while(getline(f, line))
    	{
	        if(line.empty()) continue;
	        string p[8];
	        int cnt = splitLine(line, p, 8);
	        if(cnt < 8) continue;
	
	        if(p[0] == "Bus")
	        {
	            Bus *b = new Bus(strToInt(p[1]), p[2], p[3],
	                             strToInt(p[4]), strToDouble(p[6]));
	            int booked = strToInt(p[5]);
	            for(int k = 0; k < booked; k++) b->bookSeat();
	            b->setRouteID(strToInt(p[7]));
	            vehicles[vehCount++] = b;
	        }
	        else if(p[0] == "Van")
	        {
	            Van *v = new Van(strToInt(p[1]), p[2], p[3],
    	                         strToInt(p[4]), strToDouble(p[6]));
	            int booked = strToInt(p[5]);
	            for(int k = 0; k < booked; k++) v->bookSeat();
	            v->setRouteID(strToInt(p[7]));
	            vehicles[vehCount++] = v;
	        }
	    }
	    f.close();
	}
	
	void loadRoutes()
	{
	    ifstream f("routes.txt");
	    if(!f) return;
	    string line;
	    while(getline(f, line))
	    {
	        if(line.empty()) continue;
	        string p[5];
	        if(splitLine(line, p, 5) < 5) continue;
	        Route *r = new Route(strToInt(p[0]), p[1], p[2], strToDouble(p[3]));
	        r->setAssignedVehicleID(strToInt(p[4]));
	        routes[routeCount++] = r;
	    }
	    f.close();
	}
	
	void loadRegistrations()
	{
	    ifstream f("registrations.txt");
	    if(!f) return;
	    string line;
	    while(getline(f, line))
	    {
	        if(line.empty()) continue;
	        string p[12];
	        if(splitLine(line, p, 12) < 12) continue;
	
	        Registration *rg = new Registration(strToInt(p[0]), strToInt(p[1]), strToInt(p[2]), strToInt(p[3]),
	            p[5], strToDouble(p[7]), p[11]);
	        rg->setStatus(p[4]);
	        rg->getBill().applyFine(strToInt(p[9]));
	        if(p[10] == "1") rg->getBill().markPaid();
	        regs[regCount++] = rg;
	    }
	    f.close();
	}

	void registerUser()
	{
	    printHeader("Register New User");
		    if(userCount >= MAX_USERS) { cout<<"  Limit reached!"<<endl; return; }
	
	    cout<<"  1. Student"<<endl<<"  2. Admin"<<endl;
	    int rc = getInt("  Choice : ");
	
	    string name = getStr("  Full Name   : ");
	    string pass = getStr("  Password    : ");
	    int id = nextUserID();
	
	    if(rc == 1)
	    {
	        string reg = getStr("  Reg Number  : ");
	        string prog = getStr("  Program     : ");
	        users[userCount++] = new Student(id, name, pass, reg, prog);
	        cout<<"  Student registered. ID = "<<id<<endl;
	    }
	    else
	    {
	        string desig = getStr("  Designation : ");
	        users[userCount++] = new Admin(id, name, pass, desig);
	        cout<<"  Admin registered. ID = "<<id<<endl;
	    }
	    saveAllData();
	}
	
	void loginUser()
	{
	    printHeader("Login");
	    string name = getStr("  Username : ");
	    string pass = getStr("  Password : ");
	
	    for(int i = 0; i < userCount; i++)
	    {
	        if(users[i]->getName() == name &&
	            users[i]->getPassword() == pass)
	        {
	            loggedIn = users[i];
	            cout<<endl<<"  Welcome!"<<endl;
	            loggedIn->displayInfo();
            return;
	        }
	    }
	    cout<<"  Invalid credentials."<<endl;
	}
	
	void addVehicle()
	{
    	printHeader("Add Vehicle");
    	if(vehCount >= MAX_VEH) { cout<<"  Limit reached!"<<endl; return; }
	
	    cout<<"  1. Bus"<<endl<<"  2. Van"<<endl;
	    int tc = getInt("  Choice : ");
	    string vn = getStr("  Vehicle Number : ");
	    string dr = getStr("  Driver Name    : ");
	    int cap = getInt("  Capacity       : ");
	    double fee = getDbl("  Monthly Fee Rs.: ");
	    int id = nextVehID();
	
	    if(tc == 1)
	        vehicles[vehCount++] = new Bus(id, vn, dr, cap, fee);
	    else
	        vehicles[vehCount++] = new Van(id, vn, dr, cap, fee);
	
		    cout<<"  Vehicle added. ID = "<<id<<endl;
	    saveAllData();
	}
	
	void editVehicle()
	{
	    printHeader("Edit Vehicle");
	    int id = getInt("  Vehicle ID : ");
	    Vehicle *v = findVehicle(id);
	    if(!v) { cout<<"  Not found."<<endl; return; }
	
	    v->displayInfo();
			    printLine();
    	string dr = getStr("  New Driver (Enter to skip) : ");
    	if(!dr.empty()) v->setDriverName(dr);
    	string cp = getStr("  New Capacity (Enter to skip): ");
    	if(!cp.empty()) v->setCapacity(strToInt(cp));
	
	    cout<<"  Updated."<<endl;
	    saveAllData();
				}
	
	void removeVehicle()
	{
	    printHeader("Remove Vehicle");
	    int id = getInt("  Vehicle ID : ");
	    for(int i = 0; i < vehCount; i++)
	    {
	        if(vehicles[i]->getVehicleID() == id)
	        {
	            for(int j = 0; j < regCount; j++)
	                if(regs[j]->getVehicleID() == id &&
	                    regs[j]->getStatus() == "Approved")
	                {
	                    cout<<"  Cannot remove: has approved registrations."<<endl;
	                    return;
	                }
	            delete vehicles[i];
	            for(int k = i; k < vehCount - 1; k++)
	                vehicles[k] = vehicles[k + 1];
	            vehicles[--vehCount] = nullptr;
	            cout<<"  Removed."<<endl;
	            saveAllData();
	            return;
	        }
	    }
	    cout<<"  Not found."<<endl;
	}
	
	void viewAllVehicles()
	{
	    printHeader("All Vehicles");
	    if(vehCount == 0) { cout<<"  No vehicles."<<endl; return; }
	    for(int i = 0; i < vehCount; i++)
	    {
	        vehicles[i]->displayInfo();
	        printLine();
	    }
	}
	
	void addRoute()
	{
	    printHeader("Add Route");
	    if(routeCount >= MAX_ROUTES) { cout<<"  Limit reached!"<<endl; return; }
	
	    string s = getStr("  Start Point    : ");
	    string e = getStr("  End Point      : ");
    	double d = getDbl("  Distance (km)  : ");
	    int id = nextRouteID();
	
	    routes[routeCount++] = new Route(id, s, e, d);
	    cout<<"  Route added. ID = "<<id<<endl;
	    saveAllData();
		}
	
	void assignVehicleToRoute()
	{
	    printHeader("Assign Vehicle to Route");
	    int rid = getInt("  Route ID   : ");
	    int vid = getInt("  Vehicle ID : ");
	
	    Route *r = findRoute(rid);
	    Vehicle *v = findVehicle(vid);
	
	    if(!r) { cout<<"  Route not found."<<endl; return; }
	    if(!v) { cout<<"  Vehicle not found."<<endl; return; }
	
	    r->setAssignedVehicleID(vid);
	    v->setRouteID(rid);

	    	cout<<"  Vehicle "<<vid<<" assigned to Route "<<rid<<endl;
	    saveAllData();
	}
	
	void viewAllRoutes()
	{
	    printHeader("All Routes");
	    if(routeCount == 0) { cout<<"  No routes."<<endl; return; }
	    for(int i = 0; i < routeCount; i++)
	    {
	        cout<<"  "<<*routes[i]<<endl;
	        cout<<"  Vehicle : "
	             <<(routes[i]->getAssignedVehicleID() == 0 ? "None" :
	                 to_string(routes[i]->getAssignedVehicleID()))<<endl;
	        printLine();
		    }
	}
	
	void viewApplications()
	{
	    printHeader("All Applications");
	    if(regCount == 0) { cout<<"  None."<<endl; return; }
		    for(int i = 0; i < regCount; i++)
	        cout<<"  "<<*regs[i]<<endl;
	    cout<<endl;
	}
	
	void approveReject()
	{
	    printHeader("Approve / Reject Application");
	    int id = getInt("  Reg ID : ");
	    int idx = findRegIndex(id);
	    if(idx == -1) { cout<<"  Not found."<<endl; return; }
	
	    regs[idx]->displayInfo();
	    printLine();
	
	    if(regs[idx]->getStatus() != "Pending")
	    {
	        cout<<"  Already processed."<<endl;
	        return;
	    }
	
	    cout<<"  1. Approve"<<endl<<"  2. Reject"<<endl;
	    int ch = getInt("  Choice : ");
	
	    if(ch == 1)
	    {
	        Vehicle *v = findVehicle(regs[idx]->getVehicleID());
	        if(!v || !v->bookSeat())
	        {
	            cout<<"  No seats available!"<<endl;
	            return;
	        }
	        regs[idx]->setStatus("Approved");
	
	        int ui = findUserIndex(regs[idx]->getStudentID());
	        if(ui != -1 && users[ui]->getRole() == "student")
	            ((Student*)users[ui])->setHasTransport(true);
	
	        cout<<"  Approved."<<endl;
	    }
	    else
	    {
	        regs[idx]->setStatus("Rejected");
	        cout<<"  Rejected."<<endl;
	    }
	    saveAllData();
	}
	
	void applyFine()
	{
	    printHeader("Apply Late Fine");
	    int id = getInt("  Reg ID      : ");
	    int idx = findRegIndex(id);
	    if(idx == -1 || !regs[idx]->isApproved())
	    {
	        cout<<"  Not found or not approved."<<endl;
    	    return;
    	}
    	int days = getInt("  Overdue Days: ");
    	Bill &b = regs[idx]->getBill();
    	b.applyFine(days);
    	b += 0.0;
    	cout<<"  Fine applied."<<endl;
    	b.displayInfo();
	    saveAllData();
	}
	
	void markPaid()
	{
	    printHeader("Mark Bill Paid");
	    int id = getInt("  Reg ID : ");
	    int idx = findRegIndex(id);
	    if(idx == -1) { cout<<"  Not found."<<endl; return; }
	    regs[idx]->getBill().markPaid();
	    cout<<"  Marked as Paid."<<endl;
	    saveAllData();
	}
	
	void generateReports()
	{
	    printHeader("Reports");
	    cout<<"  1. Revenue Report"<<endl;
	    cout<<"  2. Route-wise Usage"<<endl;
	    int ch = getInt("  Choice : ");
	
	    if(ch == 1)
	    {
	        printHeader("Revenue Report");
	        double total = 0.0, fines = 0.0;
    	    int paid = 0;
	        for(int i = 0; i < regCount; i++)
	        {
	            if(regs[i]->isApproved())
	            {
	                total += regs[i]->getBill().getBaseFee();
	                fines += regs[i]->getBill().getFineAmount();
	                if(regs[i]->getBill().getIsPaid()) paid++;
	            }
	        }
	        cout<<"  Approved Registrations : "<<paid<<endl;
	        cout<<"  Total Base Revenue     : Rs."<<total<<endl;
		        cout<<"  Total Fines            : Rs."<<fines<<endl;
        	cout<<"  Grand Total            : Rs."<<(total + fines)<<endl;
        	cout<<"  Larger of two (template): Rs."<<findMax<double>(total, fines)<<endl;
    	}
    	else
    	{
	        printHeader("Route-wise Usage");
	        for(int i = 0; i < routeCount; i++)
	        {
	            int cnt = 0;
	            for(int j = 0; j < regCount; j++)
	                if(regs[j]->getRouteID() == routes[i]->getRouteID() &&
	                    regs[j]->isApproved())
	                    cnt++;
    	        cout<<"  "<<*routes[i]<<endl;
	            cout<<"  Approved Students : "<<cnt<<endl;
    	        printLine();
	        }
	    }
	}
		
void viewRoutes()
	{
	    printHeader("Available Routes");
				    if(routeCount == 0) { cout<<"  No routes."<<endl; return; }
	    for(int i = 0; i < routeCount; i++)
	    {
	        cout<<"  "<<*routes[i]<<endl;
	        int vid = routes[i]->getAssignedVehicleID();
	        if(vid != 0)
	        {
	            Vehicle *v = findVehicle(vid);
	            if(v)
	            {
	                cout<<"  Vehicle     : "<<v->getType()<<" "<<v->getVehicleNumber()<<endl;
	                cout<<"  Free Seats  : "<<v->getAvailableSeats()<<endl;
    	            cout<<"  Fee/Month   : Rs."<<v->getMonthlyFee()<<endl;
	            }
	        }
	        else
	            cout<<"  No vehicle assigned."<<endl;
	        printLine();
	    }
	}
	
	void applyTransport()
	{
		    printHeader("Apply for Transport");
	    Student *stu = (Student*)loggedIn;
		
	    if(stu->getHasTransport())
    	{
	        cout<<"  You already have an approved registration."<<endl;
	        return;
	    }
	
	    Registration *ex = findRegByStudent(stu->getUserID());
	    if(ex && ex->getStatus() == "Pending")
	    {
		        cout<<"  Pending application exists (Reg ID: "<<ex->getRegID()<<")."<<endl;
	        return;
    	}
	
	    if(routeCount == 0) { cout<<"  No routes available."<<endl; return; }
	
	    viewRoutes();
	    int rid = getInt("  Enter Route ID : ");
	    Route *r = findRoute(rid);
	    if(!r) { cout<<"  Route not found."<<endl; return; }
	
	    int vid = r->getAssignedVehicleID();
	    if(vid == 0) { cout<<"  No vehicle on this route."<<endl; return; }
		
	    Vehicle *v = findVehicle(vid);
	    if(!v || v->getAvailableSeats() == 0)
    	{
	        cout<<"  No seats available."<<endl;
	        return;
		    }
	    if(regCount >= MAX_REGS) { cout<<"  Limit reached!"<<endl; return; }
	
	    int id = nextRegID();
	    double fee = v->getMonthlyFee();
	    regs[regCount++] = new Registration(id, stu->getUserID(), rid, vid, "2025-01-01", fee, "2025-01-31");
	
	    cout<<"  Application submitted! Reg ID = "<<id<<endl;
	    cout<<"  Monthly Fee : Rs."<<fee<<endl;
			    cout<<"  Awaiting admin approval."<<endl;
	    saveAllData();
	}
	
	void viewMyReg()
	{
	    printHeader("My Registration");
	    Student *stu = (Student*)loggedIn;
		    Registration *rg = findRegByStudent(stu->getUserID());
    	if(!rg) { cout<<"  No registration found."<<endl; return; }
    	rg->displayInfo();
	}
	
	void cancelReg()
	{
    	printHeader("Cancel Registration");
    	Student *stu = (Student*)loggedIn;
	    Registration *rg = findRegByStudent(stu->getUserID());
	    if(!rg) { cout<<"  No registration found."<<endl; return; }
	    if(rg->getStatus() == "Cancelled")
	    {
	        cout<<"  Already cancelled."<<endl;
	        return;
	    }
    	if(rg->getStatus() == "Approved")
    	{
	        Vehicle *v = findVehicle(rg->getVehicleID());
	        if(v) v->cancelSeat();
	        stu->setHasTransport(false);
	    }
	    rg->setStatus("Cancelled");
	    cout<<"  Registration cancelled."<<endl;
	    saveAllData();
	}
	
		void adminMenu()
	{
	    while(true)
	    {
	        printHeader("Admin Menu  --  "+loggedIn->getName());
        cout<<"   1. Add Vehicle"<<endl;
		        cout<<"   2. Edit Vehicle"<<endl;
		        cout<<"   3. Remove Vehicle"<<endl;
		        cout<<"   4. View All Vehicles"<<endl;
	        cout<<"   5. Add Route"<<endl;
	        cout<<"   6. Assign Vehicle to Route"<<endl;
	        cout<<"   7. View All Routes"<<endl;
	        cout<<"   8. View Applications"<<endl;
	        cout<<"   9. Approve / Reject Application"<<endl;
	        cout<<"  10. Apply Late Fine"<<endl;
	        cout<<"  11. Mark Bill as Paid"<<endl;
	        cout<<"  12. Generate Reports"<<endl;
	        cout<<"  13. Save Data"<<endl;
	        cout<<"   0. Logout"<<endl;
	        printLine();
	
    	    int ch = getInt("  Choice : ");
	        switch(ch)
	        {
	            case 1:  addVehicle(); break;
	            case 2:  editVehicle(); break;
	            case 3:  removeVehicle(); break;
	            case 4:  viewAllVehicles(); break;
	            case 5:  addRoute(); break;
	            case 6:  assignVehicleToRoute(); break;
	            case 7:  viewAllRoutes(); break;
	            case 8:  viewApplications(); break;
	    	        case 9:  approveReject(); break;
	            case 10: applyFine(); break;
	            case 11: markPaid(); break;
	            case 12: generateReports(); break;
	            case 13: saveAllData(); break;
	            case 0:  loggedIn = nullptr; return;
	            default: cout<<"  Invalid."<<endl; break;
		        }
	    }
	}
	
	void studentMenu()
	{
	    while(true)
	    {
	        printHeader("Student Menu  --  "+loggedIn->getName());
	        cout<<"  1. View Available Routes"<<endl;
    	    cout<<"  2. Apply for Transport"<<endl;
	        cout<<"  3. View My Registration"<<endl;
	        cout<<"  4. Cancel Registration"<<endl;
	        cout<<"  0. Logout"<<endl;
        	printLine();
	
		        int ch = getInt("  Choice : ");
		        switch(ch)
			        {
	            case 1: viewRoutes(); break;
		            case 2: applyTransport(); break;
	            case 3: viewMyReg(); break;
        	    case 4: cancelReg(); break;
	            case 0: loggedIn = nullptr; return;
	            default: cout<<"  Invalid."<<endl; break;
	        }
	    }
	}
	
	void mainMenu()
		{
	    while(true)
	    {
	        printHeader("UNIVERSITY TRANSPORT MANAGEMENT SYSTEM");
		        cout<<"  1. Register"<<endl;
	        cout<<"  2. Login"<<endl;
	        cout<<"  0. Exit"<<endl;
	        printLine();
	
	        int ch = getInt("  Choice : ");
	        if(ch == 0) break;
	        if(ch == 1) { registerUser(); continue; }
	        if(ch == 2)
	        {
    	        loginUser();
	            if(loggedIn != nullptr)
	            {
	                if(loggedIn->getRole() == "admin") adminMenu();
	                else studentMenu();
	            }
	        }
	    }
	}
	
	void cleanup()
	{
	    for(int i = 0; i < userCount; i++) { delete users[i]; users[i] = nullptr; }
    	for(int i = 0; i < vehCount; i++) { delete vehicles[i]; vehicles[i] = nullptr; }
	    for(int i = 0; i < routeCount; i++) { delete routes[i]; routes[i] = nullptr; }
	    for(int i = 0; i < regCount; i++) { delete regs[i]; regs[i] = nullptr; }
	
	    delete[] users;
		    delete[] vehicles;
    	delete[] routes;
    	delete[] regs;
	}
	
	int main()
	{
	    users = new User*[MAX_USERS];
	    vehicles = new Vehicle*[MAX_VEH];
	    routes = new Route*[MAX_ROUTES];
	    regs = new Registration*[MAX_REGS];
	
	    for(int i = 0; i < MAX_USERS; i++) users[i] = nullptr;
	    for(int i = 0; i < MAX_VEH; i++) vehicles[i] = nullptr;
	    for(int i = 0; i < MAX_ROUTES; i++) routes[i] = nullptr;
	    for(int i = 0; i < MAX_REGS; i++) regs[i] = nullptr;

	    {
	        ifstream chk("users.txt");
	        if(!chk)
	        {
	            ofstream seed("users.txt");
	            seed<<"admin|1|admin|admin123|Transport Manager"<<endl;
	            seed.close();
	        }
	    }
	
	    loadUsers();
	    loadVehicles();
	    loadRoutes();
	    loadRegistrations();
	
	
	
	    mainMenu();
	
	    saveAllData();
	    cleanup();
	
	    cout<<endl<<"  Goodbye!"<<endl<<endl;
	    return 0;
	}
	