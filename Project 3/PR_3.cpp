#include <iostream>
#include <string>
using namespace std;

class Vehicle {
private:
    int vehicleID;
    string manufacturer;
    string model;
    int year;

public:
    static int totalVehicles;

    Vehicle() {
        vehicleID = 0;
        manufacturer = "";
        model = "";
        year = 0;
    }

    ~Vehicle() {}

    void setVehicleData(int id, string mfg, string mod, int yr) {
        vehicleID = id;
        manufacturer = mfg;
        model = mod;
        year = yr;
        totalVehicles++;
    }

    int getVehicleID() { return vehicleID; }

    void showVehicleData() {
        cout << "\n ID: " << vehicleID 
             << "\n | Company: " << manufacturer 
             << "\n | Model: " << model 
             << "\n | Year: " << year;
    }
};

int Vehicle::totalVehicles = 0;

class Car : public Vehicle {
protected:
    string fuelType;

public:
    void setFuelType(string fuel) { fuelType = fuel; }
    string getFuelType() { return fuelType; }

    void showCar() {
        showVehicleData();
        cout << "\n | Fuel: " << fuelType;
    }
};

class ElectricCar : public Car {
protected:
    int batteryCapacity;

public:
    void setBattery(int battery) { batteryCapacity = battery; }
    int getBattery() { return batteryCapacity; }

    void showElectricCar() {
        showCar();
        cout << "\n | Battery: " << batteryCapacity << " kWh";
    }
};

class SportsCar : public ElectricCar {
private:
    int topSpeed;

public:
    void setTopSpeed(int speed) { topSpeed = speed; }
    int getTopSpeed() { return topSpeed; }

    void showSportsCar() {
        cout << "[Sports Car] ";
        showElectricCar();
        cout << "\n | Top Speed: " << topSpeed << " km/h" << endl;
    }
};

class Aircraft {
protected:
    int flightRange;

public:
    void setFlightRange(int range) { flightRange = range; }
    int getFlightRange() { return flightRange; }
};

class FlyingCar : public Car, public Aircraft {
public:
    void showFlyingCar() {
        cout << "[Flying Car] ";
        showCar();
        cout << "\n | Flight Range: " << flightRange << " km" << endl;
    }
};

class Sedan : public Car {
public:
    void showSedan() {
        cout << "[Sedan] ";
        showCar();
        cout << endl;
    }
};

class SUV : public Car {
public:
    void showSUV() {
        cout << "[SUV] ";
        showCar();
        cout << endl;
    }
};

class VehicleRegistry {
private:
    Sedan sedans[20];
    SUV suvs[20];
    ElectricCar eCars[20];
    SportsCar sCars[20];
    FlyingCar fCars[20];

        int sedanCount, suvCount, eCarCount, sCarCount, fCarCount;

public:
    VehicleRegistry() {
        sedanCount = 0;
        suvCount = 0;
        eCarCount = 0;
        sCarCount = 0;
        fCarCount = 0;
    }

    void addVehicle() {
        int type, id, year, battery, speed, range;
        string mfg, model, fuel;

        cout << "\n--- Select Vehicle Type ---\n";
        cout << "1. Sedan\n2. SUV\n3. Electric Car\n4. Sports Car\n5. Flying Car\n";
        cout << "Enter choice: ";
        cin >> type;

        cout << "Enter Vehicle ID: ";
        cin >> id;
        cout << "Enter Manufacturer (No spaces): ";
        cin >> mfg;
        cout << "Enter Model (No spaces): ";
        cin >> model;
        cout << "Enter Year: ";
        cin >> year;

        if (type == 1) {
            cout << "Enter Fuel Type: ";
            cin >> fuel;
            sedans[sedanCount].setVehicleData(id, mfg, model, year);
            sedans[sedanCount].setFuelType(fuel);
            sedanCount++;
        } 
        else if (type == 2) {
            cout << "Enter Fuel Type: ";
            cin >> fuel;
            suvs[suvCount].setVehicleData(id, mfg, model, year);
            suvs[suvCount].setFuelType(fuel);
            suvCount++;
        } 
        else if (type == 3) {
            cout << "Enter Battery Capacity (kWh): ";
            cin >> battery;
            eCars[eCarCount].setVehicleData(id, mfg, model, year);
            eCars[eCarCount].setFuelType("Electric");
            eCars[eCarCount].setBattery(battery);
            eCarCount++;
        } 
        else if (type == 4) {
            cout << "Enter Battery Capacity (kWh): ";
            cin >> battery;
            cout << "Enter Top Speed (km/h): ";
            cin >> speed;
            sCars[sCarCount].setVehicleData(id, mfg, model, year);
            sCars[sCarCount].setFuelType("Electric");
            sCars[sCarCount].setBattery(battery);
            sCars[sCarCount].setTopSpeed(speed);
            sCarCount++;
        } 
        else if (type == 5) {
            cout << "Enter Fuel Type: ";
            cin >> fuel;
            cout << "Enter Flight Range (km): ";
            cin >> range;
            fCars[fCarCount].setVehicleData(id, mfg, model, year);
            fCars[fCarCount].setFuelType(fuel);
            fCars[fCarCount].setFlightRange(range);
            fCarCount++;
        } 
        else {
            cout << "Wrong choice!\n";
            return;
        }
        cout << "-> Vehicle Added Successfully!\n";
    }

    void viewAllVehicles() {
        if (Vehicle::totalVehicles == 0) {
            cout << "\nNo vehicles added yet.\n";
            return;
        }

        cout << "\n=== All Vehicles (Total: " << Vehicle::totalVehicles << ") ===\n";
        for (int i = 0; i < sedanCount; i++) sedans[i].showSedan();
        for (int i = 0; i < suvCount; i++) suvs[i].showSUV();
        for (int i = 0; i < eCarCount; i++) { cout << "[Electric Car] "; eCars[i].showElectricCar(); cout << endl; }
        for (int i = 0; i < sCarCount; i++) sCars[i].showSportsCar();
        for (int i = 0; i < fCarCount; i++) fCars[i].showFlyingCar();
    }

    void searchByID() {
        int id;
        cout << "Enter ID to search: ";
        cin >> id;

        for (int i = 0; i < sedanCount; i++) {
            if (sedans[i].getVehicleID() == id) { sedans[i].showSedan(); return; }
        }
        for (int i = 0; i < suvCount; i++) {
            if (suvs[i].getVehicleID() == id) { suvs[i].showSUV(); return; }
        }
        for (int i = 0; i < eCarCount; i++) {
            if (eCars[i].getVehicleID() == id) { eCars[i].showElectricCar(); cout << endl; return; }
        }
        for (int i = 0; i < sCarCount; i++) {
            if (sCars[i].getVehicleID() == id) { sCars[i].showSportsCar(); return; }
        }
        for (int i = 0; i < fCarCount; i++) {
            if (fCars[i].getVehicleID() == id) { fCars[i].showFlyingCar(); return; }
        }

        cout << "Vehicle not found!\n";
    }
};

int main() {
    VehicleRegistry registry;
    int choice;

    do {
        cout << "\n--- VEHICLE REGISTRY SYSTEM ---\n";
        cout << "1. Add a Vehicle\n";
        cout << "2. View All Vehicles\n";
        cout << "3. Search by ID\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) registry.addVehicle();
        else if (choice == 2) registry.viewAllVehicles();
        else if (choice == 3) registry.searchByID();
        else if (choice == 4) cout << "Thank you! Exiting...\n";
        else cout << "Invalid choice!\n";

    } while (choice != 4);

    return 0;
}

