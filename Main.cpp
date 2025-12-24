#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

class User {
protected:
    int id;
    string name;
    string phone;

public:
    User() {}
    User(int i, string n, string p) : id(i), name(n), phone(p) {}
    
    virtual void displayInfo() = 0;
    
    int getId() { return id; }
    string getName() { return name; }
};

class Driver : public User {
private:
    string carModel;
    string cabType; 
    string status; 
    double totalEarnings;

public:
    Driver() {}
    Driver(int i, string n, string p, string car, string type, string stat, double earn) 
        : User(i, n, p) {
        carModel = car;
        cabType = type;
        status = stat;
        totalEarnings = earn;
    }

    string getStatus() { return status; }
    void setStatus(string s) { status = s; }
    string getCabType() { return cabType; }
    void addEarnings(double amt) { totalEarnings += amt; }
    
    void displayInfo() {
        cout << left << setw(5) << id << setw(15) << name << setw(10) << cabType 
             << setw(15) << status << "Earnings: " << totalEarnings << endl;
    }

    string toString() {
        return to_string(id) + " " + name + " " + phone + " " + carModel + " " + cabType + " " + status + " " + to_string(totalEarnings);
    }
};

class Rider : public User {
public:
    Rider() {}
    Rider(int i, string n, string p) : User(i, n, p) {}

    void displayInfo() {
        cout << "ID: " << id << " | Name: " << name << " | Phone: " << phone << endl;
    }

    string toString() {
        return to_string(id) + " " + name + " " + phone;
    }
};

class Ride {
private:
    int rideId;
    string riderName;
    string driverName;
    string source;
    string dest;
    int distance; 
    double fare;
    string status; 

public:
    Ride(int id, string rName, string dName, string src, string dst, int dist, double f) {
        rideId = id;
        riderName = rName;
        driverName = dName;
        source = src;
        dest = dst;
        distance = dist;
        fare = f;
        status = "Completed";
    }

    Ride(int id, string rName, string dName, string src, string dst, int dist, double f, string stat) {
        rideId = id;
        riderName = rName;
        driverName = dName;
        source = src;
        dest = dst;
        distance = dist;
        fare = f;
        status = stat;
    }

    void displayRide() {
        cout << "Ride #" << rideId << " | " << riderName << " -> " << driverName 
             << " | " << source << " to " << dest 
             << " (" << distance << "km) | Fare: " << fare << endl;
    }

    string toString() {
        return to_string(rideId) + " " + riderName + " " + driverName + " " + source + " " + dest + " " + to_string(distance) + " " + to_string(fare) + " " + status;
    }
};

class CabSystem {
private:
    vector<Driver> drivers;
    vector<Rider> riders;
    vector<Ride> rides;
    
    const string DRIVER_FILE = "drivers.txt";
    const string RIDER_FILE = "riders.txt";
    const string RIDE_FILE = "rides.txt";

public:
    CabSystem() {
        loadDrivers();
        loadRiders();
        loadRides();
    }

    void loadDrivers() {
        drivers.clear();
        ifstream in(DRIVER_FILE);
        if(!in) return;
        int id; string n, p, c, t, s; double e;
        while(in >> id >> n >> p >> c >> t >> s >> e) {
            drivers.push_back(Driver(id, n, p, c, t, s, e));
        }
        in.close();
    }

    void saveDrivers() {
        ofstream out(DRIVER_FILE);
        for(auto &d : drivers) out << d.toString() << endl;
        out.close();
    }

    void loadRiders() {
        riders.clear();
        ifstream in(RIDER_FILE);
        if(!in) return;
        int id; string n, p;
        while(in >> id >> n >> p) {
            riders.push_back(Rider(id, n, p));
        }
        in.close();
    }

    void saveRiders() {
        ofstream out(RIDER_FILE);
        for(auto &r : riders) out << r.toString() << endl;
        out.close();
    }

    void loadRides() {
        rides.clear();
        ifstream in(RIDE_FILE);
        if(!in) return;
        int id, dist; string rn, dn, src, dst, stat; double f;
        while(in >> id >> rn >> dn >> src >> dst >> dist >> f >> stat) {
            rides.push_back(Ride(id, rn, dn, src, dst, dist, f, stat));
        }
        in.close();
    }

    void saveRides() {
        ofstream out(RIDE_FILE);
        for(auto &r : rides) out << r.toString() << endl;
        out.close();
    }

    void registerRider() {
        string n, p;
        cout << "Enter Name: "; cin >> n;
        cout << "Enter Phone: "; cin >> p;
        int id = riders.size() + 101; 
        riders.push_back(Rider(id, n, p));
        saveRiders();
        cout << "Rider Registered! Your ID: " << id << endl;
    }

    void registerDriver() {
        string n, p, car, type;
        cout << "Enter Name: "; cin >> n;
        cout << "Enter Phone: "; cin >> p;
        cout << "Car Model: "; cin >> car;
        cout << "Cab Type (Mini/Sedan): "; cin >> type;
        
        int id = drivers.size() + 501;
        drivers.push_back(Driver(id, n, p, car, type, "Available", 0.0));
        saveDrivers();
        cout << "Driver Registered! Your ID: " << id << endl;
    }

    void bookCab() {
        int riderId;
        cout << "Enter your Rider ID: "; cin >> riderId;
        
        string rName = "";
        bool validRider = false;
        for(auto &r : riders) {
            if(r.getId() == riderId) { rName = r.getName(); validRider = true; break; }
        }
        if(!validRider) { cout << "Invalid Rider ID!\n"; return; }

        string src, dest, type;
        int dist;
        cout << "Source: "; cin >> src;
        cout << "Destination: "; cin >> dest;
        cout << "Distance (km): "; cin >> dist;
        cout << "Preferred Cab (Mini/Sedan): "; cin >> type;

        int driverIndex = -1;
        for(int i=0; i<drivers.size(); i++) {
            if(drivers[i].getCabType() == type && drivers[i].getStatus() == "Available") {
                driverIndex = i;
                break;
            }
        }

        if(driverIndex != -1) {
            double rate = (type == "Sedan") ? 15.0 : 10.0;
            double fare = dist * rate;

            drivers[driverIndex].setStatus("Busy");
            
            srand(time(0));
            int rideId = rand() % 1000 + 9000;
            Ride newRide(rideId, rName, drivers[driverIndex].getName(), src, dest, dist, fare);
            rides.push_back(newRide);

            saveDrivers(); 
            saveRides();   

            cout << "\n[SUCCESS] Ride Booked!";
            cout << "\nDriver " << drivers[driverIndex].getName() << " is arriving.";
            cout << "\nEstimated Fare: " << fare << endl;
        } else {
            cout << "\n[SORRY] No " << type << " cabs are available right now.\n";
        }
    }

    void driverOperations() {
        int dId;
        cout << "Enter Driver ID: "; cin >> dId;
        
        int idx = -1;
        for(int i=0; i<drivers.size(); i++) {
            if(drivers[i].getId() == dId) { idx = i; break; }
        }

        if(idx == -1) { cout << "Invalid Driver ID\n"; return; }

        int subChoice;
        cout << "\n--- Driver Panel (" << drivers[idx].getName() << ") ---\n";
        cout << "1. Check Status\n2. Complete Current Ride\n3. Go Offline\nChoice: ";
        cin >> subChoice;

        if(subChoice == 1) {
            drivers[idx].displayInfo();
        } else if(subChoice == 2) {
            if(drivers[idx].getStatus() == "Busy") {
                drivers[idx].setStatus("Available");
                drivers[idx].addEarnings(200); 
                saveDrivers();
                cout << "Ride Completed. You are now Available.\n";
            } else {
                cout << "You have no active ride.\n";
            }
        } else if(subChoice == 3) {
            drivers[idx].setStatus("Offline");
            saveDrivers();
            cout << "You are now Offline.\n";
        }
    }

    void showAllDrivers() {
        cout << "\n--- ALL DRIVERS ---\n";
        for(auto &d : drivers) d.displayInfo();
    }

    void showAllRides() {
        cout << "\n--- RIDE HISTORY ---\n";
        for(auto &r : rides) r.displayRide();
    }
};

int main() {
    CabSystem app;
    int choice;

    while (true) {
        cout << "\n======================================\n";
        cout << "        CITY CAB BOOKING SYSTEM       \n";
        cout << "======================================\n";
        cout << "1. Register as New Rider\n";
        cout << "2. Register as New Driver\n";
        cout << "3. Book a Cab\n";
        cout << "4. Driver Operations\n";
        cout << "5. View All Drivers\n";
        cout << "6. View Ride History\n";
        cout << "0. Exit\n";
        cout << "======================================\n";
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1) {
            app.registerRider();
        } 
        else if (choice == 2) {
            app.registerDriver();
        } 
        else if (choice == 3) {
            app.bookCab();
        } 
        else if (choice == 4) {
            app.driverOperations();
        } 
        else if (choice == 5) {
            app.showAllDrivers();
        } 
        else if (choice == 6) {
            app.showAllRides();
        } 
        else if (choice == 0) {
            cout << "Exiting...\n";
            return 0;
        } 
        else {
            cout << "Invalid Option!\n";
        }
    }
}