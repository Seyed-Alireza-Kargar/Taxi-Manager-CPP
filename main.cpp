#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include <windows.h>

using namespace std;

const string PASSENGER_FILE = "passengers.csv";
const string DRIVER_FILE    = "drivers.csv";
const string TRIP_FILE      = "trips.csv";

enum TripStatus   { Pending, Assigned, InProgress, Completed, Cancelled };
enum DriverStatus { Free, Busy };

string tripStatusToString(TripStatus ts) {
    switch (ts) {
        case TripStatus::Pending:    return "Pending";
        case TripStatus::Assigned:   return "Assigned";
        case TripStatus::InProgress: return "In Progress";
        case TripStatus::Completed:  return "Completed";
        case TripStatus::Cancelled:  return "Cancelled";
    }
    return "Unknown";
}

TripStatus stringToTripStatus(const string& s) {
    if (s == "Pending")    return TripStatus::Pending;
    if (s == "Assigned")   return TripStatus::Assigned;
    if (s == "InProgress") return TripStatus::InProgress;
    if (s == "Completed")  return TripStatus::Completed;
    if (s == "Cancelled")  return TripStatus::Cancelled;
    return TripStatus::Pending;
}

string driverStatusToString(DriverStatus ds) {
    return (ds == DriverStatus::Free) ? "Free" : "Busy";
}

DriverStatus stringToDriverStatus(const string& s) {
    if (s == "Free") return DriverStatus::Free;
    return DriverStatus::Busy;
}

vector<string> split(const string& str, char delimiter) {
    vector<string> tokens;
    size_t start = 0, end;
    while ((end = str.find(delimiter, start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));
        start = end + 1;
    }
    tokens.push_back(str.substr(start));
    return tokens;
}

class Person {
protected:
    string name, username, password, phone;
public:
    Person() : name(""), username(""), password(""), phone("") {}
    Person(const string& n, const string& u, const string& p, const string& ph)
        : name(n), username(u), password(p), phone(ph) {}
    virtual ~Person() {}   // virtual destructor simple

    string getName()     const { return name; }
    string getUsername() const { return username; }
    string getPassword() const { return password; }
    string getPhone()    const { return phone; }

    void setName(const string& n)     { name = n; }
    void setUsername(const string& u) { username = u; }
    void setPassword(const string& p) { password = p; }
    void setPhone(const string& ph)   { phone = ph; }

    virtual void displayInfo() const = 0; // pure virtual

    bool checkLogin(const string& u, const string& p) const {
        return (username == u && password == p);
    }
};

// ---------- Passenger (Inheritance) ----------
class Passenger : public Person {
public:
    Passenger() {}
    Passenger(const string& n, const string& u, const string& p, const string& ph)
        : Person(n, u, p, ph) {}

    void displayInfo() const {   // no override
        cout << "Passenger: " << name << " | " << username << " | " << phone << '\n';
    }
};

// ---------- Driver (Inheritance) ----------
class Driver : public Person {
    string vehicle;
    DriverStatus status;
public:
    Driver() : Person(), vehicle(""), status(DriverStatus::Free) {}
    Driver(const string& n, const string& u, const string& p, const string& ph,
           const string& v, DriverStatus s)
        : Person(n, u, p, ph), vehicle(v), status(s) {}

    void displayInfo() const {
        cout << "Driver: " << name << " | " << username << " | " << vehicle
             << " | " << driverStatusToString(status) << '\n';
    }

    string getVehicle()       const { return vehicle; }
    DriverStatus getStatus()  const { return status; }
    void setStatus(DriverStatus s) { status = s; }
    void setVehicle(const string& v) { vehicle = v; }
};

// ---------- Admin (Inheritance) ----------
class Admin : public Person {
public:
    Admin() : Person("Administrator", "admin", "admin", "0000") {}
    void displayInfo() const {
        cout << "System Admin: " << name << " (" << username << ")\n";
    }
};

// ---------- Trip ----------
class Trip {
    int tripID;
    string origin, destination;
    double distance;
    TripStatus status;
    string passengerUsername;
    string driverUsername;
    double price;
    static int nextTripID;
public:
    Trip() : tripID(0), origin(""), destination(""), distance(0.0),
             status(TripStatus::Pending), passengerUsername(""), driverUsername(""), price(0.0) {}
    Trip(const string& orig, const string& dest, double dist, const string& pUser)
        : tripID(nextTripID++), origin(orig), destination(dest), distance(dist),
          status(TripStatus::Pending), passengerUsername(pUser), driverUsername(""), price(0.0) {
        calculatePrice();
    }
    Trip(int id, const string& orig, const string& dest, double dist,
         TripStatus st, const string& pUser, const string& dUser, double pr)
        : tripID(id), origin(orig), destination(dest), distance(dist),
          status(st), passengerUsername(pUser), driverUsername(dUser), price(pr) {}

    void calculatePrice() { price = distance * 5000; }

    int getTripID()               const { return tripID; }
    string getOrigin()            const { return origin; }
    string getDestination()       const { return destination; }
    double getDistance()          const { return distance; }
    TripStatus getStatus()        const { return status; }
    string getPassengerUsername() const { return passengerUsername; }
    string getDriverUsername()    const { return driverUsername; }
    double getPrice()             const { return price; }

    void setStatus(TripStatus s)         { status = s; }
    void setDriverUsername(const string& d) { driverUsername = d; }

    static void setNextTripID(int id) { nextTripID = id; }
    static int getNextTripID()       { return nextTripID; }

    void display() const {
        cout << "Trip #" << tripID << " | " << origin << " -> " << destination
             << " | " << distance << " km | Price: " << price << " Toman\n"
             << "Status: " << tripStatusToString(status)
             << " | Passenger: " << passengerUsername
             << " | Driver: " << (driverUsername.empty() ? "Not assigned" : driverUsername) << '\n';
    }
};
int Trip::nextTripID = 1000;

// ---------- TripManager (Composition + Friend) ----------
class TripManager {
private:
    vector<Passenger> passengers;
    vector<Driver> drivers;
    Admin admin;
    vector<Trip> trips;

    friend void loadFromCSV(TripManager&);
    friend void saveToCSV(const TripManager&);

public:
    TripManager() {}
    ~TripManager() {}

    // passengers
    void addPassenger(const Passenger& p) { passengers.push_back(p); }
    Passenger* findPassenger(const string& username) {
        for (auto& p : passengers)
            if (p.getUsername() == username) return &p;
        return nullptr;
    }
    const vector<Passenger>& getPassengers() const { return passengers; }

    // drivers
    void addDriver(const Driver& d) { drivers.push_back(d); }
    Driver* findDriver(const string& username) {
        for (auto& d : drivers)
            if (d.getUsername() == username) return &d;
        return nullptr;
    }
    const vector<Driver>& getDrivers() const { return drivers; }

    // admin
    Admin& getAdmin() { return admin; }

    // all users for polymorphism demonstration
    void displayAllUsers() const {
        vector<const Person*> all;
        for (const auto& p : passengers) all.push_back(&p);
        for (const auto& d : drivers)   all.push_back(&d);
        all.push_back(&admin);
        for (const auto* person : all)
            person->displayInfo();
    }

    // trips
    void addTrip(const Trip& t) { trips.push_back(t); }

    Trip* findTrip(int id) {
        for (auto& t : trips)
            if (t.getTripID() == id) return &t;
        return nullptr;
    }

    vector<Trip>& getTripsRef()       { return trips; }
    const vector<Trip>& getTrips() const { return trips; }

    vector<Trip> getTripsByPassenger(const string& username) const {
        vector<Trip> res;
        for (const auto& t : trips)
            if (t.getPassengerUsername() == username) res.push_back(t);
        return res;
    }

    vector<Trip> getTripsByDriver(const string& username) const {
        vector<Trip> res;
        for (const auto& t : trips)
            if (t.getDriverUsername() == username) res.push_back(t);
        return res;
    }

    vector<Driver*> getFreeDrivers() {
        vector<Driver*> free;
        for (auto& d : drivers)
            if (d.getStatus() == DriverStatus::Free)
                free.push_back(&d);
        return free;
    }

    int countPendingTrips() const {
        int cnt = 0;
        for (const auto& t : trips)
            if (t.getStatus() == TripStatus::Pending) cnt++;
        return cnt;
    }

    int countAssignedTripsForDriver(const string& driverUser) const {
        int cnt = 0;
        for (const auto& t : trips)
            if (t.getDriverUsername() == driverUser && t.getStatus() == TripStatus::Assigned)
                cnt++;
        return cnt;
    }

    int countActiveTripsForPassenger(const string& pUser) const {
        int cnt = 0;
        for (const auto& t : trips)
            if (t.getPassengerUsername() == pUser &&
                (t.getStatus() == TripStatus::Pending || t.getStatus() == TripStatus::Assigned ||
                 t.getStatus() == TripStatus::InProgress))
                cnt++;
        return cnt;
    }
};

// ---------- File functions (Friend, using split) ----------
bool fileExists(const string& filename) {
    ifstream f(filename);
    return f.good();
}

void createFileWithHeader(const string& filename, const string& header) {
    ofstream f(filename);
    if (f.is_open()) {
        f << header << "\n";
        f.close();
    }
}

void loadFromCSV(TripManager& tm) {
    // passengers
    ifstream pf(PASSENGER_FILE);
    if (pf.is_open()) {
        string line;
        getline(pf, line); // skip header
        while (getline(pf, line)) {
            if (line.empty()) continue;
            vector<string> parts = split(line, ',');
            if (parts.size() >= 4) {
                tm.addPassenger(Passenger(parts[2], parts[0], parts[1], parts[3]));
            }
        }
        pf.close();
    }

    // drivers
    ifstream df(DRIVER_FILE);
    if (df.is_open()) {
        string line;
        getline(df, line); // skip header
        while (getline(df, line)) {
            if (line.empty()) continue;
            vector<string> parts = split(line, ',');
            if (parts.size() >= 6) {
                tm.addDriver(Driver(parts[2], parts[0], parts[1], parts[3],
                                   parts[4], stringToDriverStatus(parts[5])));
            }
        }
        df.close();
    }

    // trips
    ifstream tf(TRIP_FILE);
    int maxID = 999;
    if (tf.is_open()) {
        string line;
        getline(tf, line); // skip header
        while (getline(tf, line)) {
            if (line.empty()) continue;
            vector<string> parts = split(line, ',');
            if (parts.size() >= 8) {
                int id = stoi(parts[0]);
                double dist = stod(parts[3]);
                TripStatus ts = stringToTripStatus(parts[4]);
                double price = stod(parts[7]);
                string dUser = (parts[6] == "none" ? "" : parts[6]);
                tm.addTrip(Trip(id, parts[1], parts[2], dist, ts, parts[5], dUser, price));
                if (id > maxID) maxID = id;
            }
        }
        tf.close();
    }
    Trip::setNextTripID(maxID + 1);
}

void saveToCSV(const TripManager& tm) {
    ofstream pf(PASSENGER_FILE);
    if (pf.is_open()) {
        pf << "username,password,name,phone\n";
        for (const auto& p : tm.passengers)
            pf << p.getUsername() << "," << p.getPassword() << "," << p.getName() << "," << p.getPhone() << "\n";
        pf.close();
    }

    ofstream df(DRIVER_FILE);
    if (df.is_open()) {
        df << "username,password,name,phone,vehicle,status\n";
        for (const auto& d : tm.drivers)
            df << d.getUsername() << "," << d.getPassword() << "," << d.getName() << ","
               << d.getPhone() << "," << d.getVehicle() << "," << driverStatusToString(d.getStatus()) << "\n";
        df.close();
    }

    ofstream tf(TRIP_FILE);
    if (tf.is_open()) {
        tf << "tripID,origin,destination,distance,status,passengerUsername,driverUsername,price\n";
        for (const auto& t : tm.trips)
            tf << t.getTripID() << "," << t.getOrigin() << "," << t.getDestination() << ","
               << t.getDistance() << "," << tripStatusToString(t.getStatus()) << ","
               << t.getPassengerUsername() << ","
               << (t.getDriverUsername().empty() ? "none" : t.getDriverUsername()) << ","
               << t.getPrice() << "\n";
        tf.close();
    }
}

// ---------- Input helpers (keep numeric_limits) ----------
int getInt() {
    int val;
    while (!(cin >> val)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid! Enter a number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return val;
}

double getDouble() {
    double val;
    while (!(cin >> val) || val <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid! Enter a positive number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return val;
}

// ---------- Menus ----------
void registerUser(TripManager& tm) {
    cout << "====== Registration ======\n";
    cout << "1. Register as Passenger\n";
    cout << "2. Register as Driver\n";
    cout << "3. Back\n";
    cout << "Choice: ";
    int choice = getInt();

    if (choice == 3) return;

    cout << "Username: ";
    string username; cin >> username;

    // check existence
    if (tm.findPassenger(username) || tm.findDriver(username) || tm.getAdmin().getUsername() == username) {
        cout << "Username already exists.\n";
        cout << "========================================\n";
        return;
    }

    cout << "Password: ";
    string password; cin >> password;
    cout << "Full name (no spaces): ";
    string name; cin >> name;
    cout << "Phone: ";
    string phone; cin >> phone;

    if (choice == 1) {
        tm.addPassenger(Passenger(name, username, password, phone));
        saveToCSV(tm);
        cout << "Passenger registered successfully.\n";
    } else if (choice == 2) {
        cout << "Vehicle model (no spaces): ";
        string vehicle; cin >> vehicle;
        tm.addDriver(Driver(name, username, password, phone, vehicle, DriverStatus::Free));
        saveToCSV(tm);
        cout << "Driver registered successfully.\n";
    } else {
        cout << "Invalid choice.\n";
    }
    cout << "========================================\n";
}

void passengerMenu(TripManager& tm, const string& username) {
    Passenger* passenger = tm.findPassenger(username);
    if (!passenger) return;

    bool running = true;
    while (running) {
        int active = tm.countActiveTripsForPassenger(username);
        cout << "=== Passenger Menu ===\n";
        cout << "Welcome, " << passenger->getName() << "!\n";
        cout << "Active trips: " << active << "\n\n";
        cout << "1. Request a new trip\n";
        cout << "2. View my trips\n";
        cout << "3. Cancel a trip\n";
        cout << "4. Logout\n";
        cout << "Choice: ";
        int c = getInt();

        if (c == 1) {
            cout << "--- New Trip Request ---\n";
            cout << "Origin (no spaces): ";
            string orig; cin >> orig;
            cout << "Destination (no spaces): ";
            string dest; cin >> dest;
            cout << "Distance (km): ";
            double dist = getDouble();
            Trip t(orig, dest, dist, username);
            tm.addTrip(t);
            saveToCSV(tm);
            cout << "Trip #" << t.getTripID() << " requested successfully.\n";
            cout << "========================================\n";
        } else if (c == 2) {
            auto trips = tm.getTripsByPassenger(username);
            if (trips.empty()) {
                cout << "No trips found.\n";
            } else {
                for (const auto& t : trips) {
                    t.display();
                    cout << "-------------------\n";
                }
            }
            cout << "========================================\n";
        } else if (c == 3) {
            vector<Trip*> cancellable;
            for (auto& t : tm.getTripsRef()) {
                if (t.getPassengerUsername() == username &&
                    (t.getStatus() == TripStatus::Pending || t.getStatus() == TripStatus::Assigned))
                    cancellable.push_back(&t);
            }
            if (cancellable.empty()) {
                cout << "No cancellable trips.\n";
                cout << "========================================\n";
                continue;
            }
            cout << "Cancellable trips:\n";
            for (auto t : cancellable) t->display();
            cout << "Enter Trip ID: ";
            int id = getInt();
            Trip* trip = tm.findTrip(id);
            if (!trip || trip->getPassengerUsername() != username ||
                (trip->getStatus() != TripStatus::Pending && trip->getStatus() != TripStatus::Assigned)) {
                cout << "Invalid or not cancellable.\n";
            } else {
                if (trip->getStatus() == TripStatus::Assigned) {
                    Driver* dr = tm.findDriver(trip->getDriverUsername());
                    if (dr) dr->setStatus(DriverStatus::Free);
                }
                trip->setStatus(TripStatus::Cancelled);
                saveToCSV(tm);
                cout << "Trip cancelled.\n";
            }
            cout << "========================================\n";
        } else if (c == 4) {
            running = false;
        }
    }
}

void driverMenu(TripManager& tm, const string& username) {
    Driver* driver = tm.findDriver(username);
    if (!driver) return;

    bool running = true;
    while (running) {
        int assigned = tm.countAssignedTripsForDriver(username);
        cout << "=== Driver Menu ===\n";
        cout << "Welcome, " << driver->getName() << "!\n";
        cout << "Assigned trips: " << assigned << "\n\n";
        cout << "1. View my trips\n";
        cout << "2. Start a trip\n";
        cout << "3. Complete a trip\n";
        cout << "4. Reject a trip (back to queue)\n";
        cout << "5. Logout\n";
        cout << "Choice: ";
        int c = getInt();

        if (c == 1) {
            auto trips = tm.getTripsByDriver(username);
            if (trips.empty()) cout << "No trips assigned.\n";
            else for (auto& t : trips) { t.display(); cout << "-------------------\n"; }
            cout << "========================================\n";
        } else if (c == 2) {
            Trip* trip = nullptr;
            for (auto& t : tm.getTripsRef())
                if (t.getDriverUsername() == username && t.getStatus() == TripStatus::Assigned) {
                    trip = &t; break;
                }
            if (!trip) {
                cout << "No assigned trip to start.\n";
                cout << "========================================\n";
                continue;
            }
            trip->display();
            cout << "Start this trip? (1: Yes, 0: No): ";
            int ok = getInt();
            if (ok == 1) {
                trip->setStatus(TripStatus::InProgress);
                saveToCSV(tm);
                cout << "Trip started.\n";
            }
            cout << "========================================\n";
        } else if (c == 3) {
            Trip* trip = nullptr;
            for (auto& t : tm.getTripsRef())
                if (t.getDriverUsername() == username && t.getStatus() == TripStatus::InProgress) {
                    trip = &t; break;
                }
            if (!trip) {
                cout << "No trip in progress.\n";
                cout << "========================================\n";
                continue;
            }
            trip->display();
            cout << "Complete this trip? (1: Yes, 0: No): ";
            int ok = getInt();
            if (ok == 1) {
                trip->setStatus(TripStatus::Completed);
                driver->setStatus(DriverStatus::Free);
                saveToCSV(tm);
                cout << "Trip completed. You are now free.\n";
            }
            cout << "========================================\n";
        } else if (c == 4) {
            Trip* trip = nullptr;
            for (auto& t : tm.getTripsRef())
                if (t.getDriverUsername() == username && t.getStatus() == TripStatus::Assigned) {
                    trip = &t; break;
                }
            if (!trip) {
                cout << "No assigned trip to reject.\n";
                cout << "========================================\n";
                continue;
            }
            trip->display();
            cout << "Reject this trip? (1: Yes, 0: No): ";
            int ok = getInt();
            if (ok == 1) {
                trip->setStatus(TripStatus::Pending);
                trip->setDriverUsername("");
                driver->setStatus(DriverStatus::Free);
                saveToCSV(tm);
                cout << "Trip returned to waiting queue.\n";
            }
            cout << "========================================\n";
        } else if (c == 5) {
            running = false;
        }
    }
}

void adminMenu(TripManager& tm) {
    bool running = true;
    while (running) {
        int pending = tm.countPendingTrips();
        cout << "=== Admin Menu ===\n";
        cout << "Pending trips: " << pending << "\n\n";
        cout << "1. View pending trips\n";
        cout << "2. Assign a trip\n";
        cout << "3. View all trips\n";
        cout << "4. View all drivers\n";
        cout << "5. View all passengers\n";
        cout << "6. Cancel a trip\n";
        cout << "7. Logout\n";
        cout << "Choice: ";
        int c = getInt();

        if (c == 1) {
            bool found = false;
            for (const auto& t : tm.getTrips()) {
                if (t.getStatus() == TripStatus::Pending) {
                    t.display();
                    cout << "-------------------\n";
                    found = true;
                }
            }
            if (!found) cout << "No pending trips.\n";
            cout << "========================================\n";
        } else if (c == 2) {
            vector<Trip*> pendingTrips;
            for (auto& t : tm.getTripsRef())
                if (t.getStatus() == TripStatus::Pending) pendingTrips.push_back(&t);
            if (pendingTrips.empty()) {
                cout << "No pending trips.\n";
                cout << "========================================\n";
                continue;
            }
            cout << "Pending trips:\n";
            for (auto t : pendingTrips) t->display();
            cout << "Enter Trip ID: ";
            int tid = getInt();
            Trip* trip = tm.findTrip(tid);
            if (!trip || trip->getStatus() != TripStatus::Pending) {
                cout << "Invalid trip.\n";
                cout << "========================================\n";
                continue;
            }
            auto freeDrivers = tm.getFreeDrivers();
            if (freeDrivers.empty()) {
                cout << "No free drivers.\n";
                cout << "========================================\n";
                continue;
            }
            cout << "\nFree drivers:\n";
            for (auto d : freeDrivers) d->displayInfo();
            cout << "Enter driver username: ";
            string dUser; cin >> dUser;
            Driver* dr = tm.findDriver(dUser);
            if (!dr || dr->getStatus() != DriverStatus::Free) {
                cout << "Invalid driver or not free.\n";
                cout << "========================================\n";
                continue;
            }
            trip->setDriverUsername(dUser);
            trip->setStatus(TripStatus::Assigned);
            dr->setStatus(DriverStatus::Busy);
            saveToCSV(tm);
            cout << "Trip assigned to " << dr->getName() << ".\n";
            cout << "========================================\n";
        } else if (c == 3) {
            if (tm.getTrips().empty()) cout << "No trips.\n";
            else for (const auto& t : tm.getTrips()) { t.display(); cout << "-------------------\n"; }
            cout << "========================================\n";
        } else if (c == 4) {
            for (const auto& d : tm.getDrivers()) d.displayInfo();
            cout << "========================================\n";
        } else if (c == 5) {
            for (const auto& p : tm.getPassengers()) p.displayInfo();
            cout << "========================================\n";
        } else if (c == 6) {
            cout << "Enter Trip ID: ";
            int id = getInt();
            Trip* t = tm.findTrip(id);
            if (!t) {
                cout << "Trip not found.\n";
                cout << "========================================\n";
                continue;
            }
            if (t->getStatus() == TripStatus::Assigned || t->getStatus() == TripStatus::InProgress) {
                Driver* dr = tm.findDriver(t->getDriverUsername());
                if (dr) dr->setStatus(DriverStatus::Free);
            }
            t->setStatus(TripStatus::Cancelled);
            saveToCSV(tm);
            cout << "Trip cancelled.\n";
            cout << "========================================\n";
        } else if (c == 7) {
            running = false;
        }
    }
}

// ---------- main ----------
int main() {
    SetConsoleOutputCP(CP_UTF8);

    if (!fileExists(PASSENGER_FILE))
        createFileWithHeader(PASSENGER_FILE, "username,password,name,phone");
    if (!fileExists(DRIVER_FILE))
        createFileWithHeader(DRIVER_FILE, "username,password,name,phone,vehicle,status");
    if (!fileExists(TRIP_FILE))
        createFileWithHeader(TRIP_FILE, "tripID,origin,destination,distance,status,passengerUsername,driverUsername,price");

    TripManager manager;
    loadFromCSV(manager);

    bool appRunning = true;
    while (appRunning) {
        cout << "===== Taxi Service Management =====\n";
        cout << "1. Login\n";
        cout << "2. Register\n";
        cout << "3. Exit\n";
        cout << "Choice: ";
        int opt = getInt();

        if (opt == 1) {
            cout << "--- Login ---\n";
            cout << "Username: ";
            string user; cin >> user;
            cout << "Password: ";
            string pass; cin >> pass;

            // check login
            Person* logged = nullptr;
            if (manager.getAdmin().checkLogin(user, pass)) logged = &manager.getAdmin();
            else {
                logged = manager.findPassenger(user);
                if (!logged || !logged->checkLogin(user, pass)) {
                    logged = manager.findDriver(user);
                    if (logged && !logged->checkLogin(user, pass)) logged = nullptr;
                }
            }

            if (logged) {
                cout << "Login successful.\n";
                cout << "========================================\n";
                if (dynamic_cast<Admin*>(logged))   // dynamic_cast only for admin (acceptable)
                    adminMenu(manager);
                else if (dynamic_cast<Passenger*>(logged))
                    passengerMenu(manager, user);
                else if (dynamic_cast<Driver*>(logged))
                    driverMenu(manager, user);
            } else {
                cout << "Invalid username or password.\n";
                cout << "========================================\n";
            }
        } else if (opt == 2) {
            registerUser(manager);
        } else if (opt == 3) {
            appRunning = false;
        }
    }

    saveToCSV(manager);
    cout << "Data saved. Goodbye!\n";
    return 0;
}