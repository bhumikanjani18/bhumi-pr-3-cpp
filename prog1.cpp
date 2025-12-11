#include <iostream>
#include <string>

using namespace std;

class Vehicle
{
protected:
    int vehicleID;
    string manufacturer;
    string model;
    int year;

public:
    static int totalVehicles;

    Vehicle()
    {
        vehicleID = 0;
        manufacturer = "";
        model = "";
        year = 0;
        totalVehicles++;
    }

    Vehicle(int id, string mfg, string mdl, int yr)
    {
        vehicleID = id;
        manufacturer = mfg;
        model = mdl;
        year = yr;
        totalVehicles++;
    }

    virtual ~Vehicle()
    {
        totalVehicles--;
    }

    void setVehicleID(int id)
    {
        vehicleID = id;
    }
    void setManufacturer(string m)
    {
        manufacturer = m;
    }
    void setModel(string m)
    {
        model = m;
    }
    void setYear(int y)
    {
        year = y;
    }

    int getVehicleID()
    {
        return vehicleID;
    }

    virtual void display()
    {
        cout << "ID: " << vehicleID << endl;
        cout << " | Manufacturer: " << manufacturer << endl;
        cout << " | Model: " << model << endl;
        cout << " | Year: " << year << endl;
    }
};

int Vehicle::totalVehicles = 0;

class Car : public Vehicle
{
protected:
    string fuelType;

public:
    Car() : Vehicle()
    {
        fuelType = "";
    }

    Car(int id, string mfg, string mdl, int yr, string fuel)
        : Vehicle(id, mfg, mdl, yr)
    {
        fuelType = fuel;
    }

    void display()
    {
        Vehicle::display();
        cout << " | Fuel: " << fuelType;
    }
};

class ElectricCar : public Car
{
protected:
    int batteryCapacity;

public:
    ElectricCar() : Car()
    {
        batteryCapacity = 0;
    }

    ElectricCar(int id, string mfg, string mdl, int yr, string fuel, int battery)
        : Car(id, mfg, mdl, yr, fuel)
    {
        batteryCapacity = battery;
    }

    void display()
    {
        Car::display();
        cout << " | Battery: " << batteryCapacity << " kWh";
    }
};

class Aircraft
{
protected:
    int flightRange;

public:
    Aircraft()
    {
        flightRange = 0;
    }

    Aircraft(int r)
    {
        flightRange = r;
    }
};

class FlyingCar : public Car, public Aircraft
{
public:
    FlyingCar() : Car(), Aircraft() {}

    FlyingCar(int id, string mfg, string mdl, int yr, string fuel, int range)
        : Car(id, mfg, mdl, yr, fuel), Aircraft(range) {}

    void display()
    {
        Car::display();
        cout << " | Flight Range: " << flightRange;
    }
};

class SportsCar : public ElectricCar
{
    int topSpeed;

public:
    SportsCar() : ElectricCar()
    {
        topSpeed = 0;
    }

    SportsCar(int id, string mfg, string mdl, int yr,
              string fuel, int battery, int speed)
        : ElectricCar(id, mfg, mdl, yr, fuel, battery)
    {
        topSpeed = speed;
    }

    void display()
    {
        ElectricCar::display();
        cout << " | Top Speed: " << topSpeed;
    }
};

class Sedan : public Car
{
public:
    Sedan() : Car() {}
    Sedan(int id, string mfg, string mdl, int yr, string fuel)
        : Car(id, mfg, mdl, yr, fuel) {}
};

class SUV : public Car
{
public:
    SUV() : Car() {}
    SUV(int id, string mfg, string mdl, int yr, string fuel)
        : Car(id, mfg, mdl, yr, fuel) {}
};

class VehicleRegistry
{
private:
    Vehicle vehicles[100];
    int count;

public:
    VehicleRegistry()
    {
        count = 0;
    }

    void addVehicle(Vehicle v)
    { 
        if (count < 100)
        {
            vehicles[count] = v; 
            count++;
            cout << "Vehicle added!\n";
        }
    }

    void displayAll()
    {
        if (count == 0)
        {
            cout << "No vehicles.\n";
            return;
        }
        for (int i = 0; i < count; i++)
        {
            vehicles[i].display();
            cout << endl;
        }
    }

    void searchById(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (vehicles[i].getVehicleID() == id)
            {
                vehicles[i].display();
                cout << endl;
                return;
            }
        }
        cout << "Vehicle not found.\n";
    }
};

int main()
{

    VehicleRegistry registry;
    int choice;

    do
    {
        cout << "\n------ Vehicle Registry Menu ------\n";
        cout << "1. Add Vehicle\n";
        cout << "2. View All Vehicles\n";
        cout << "3. Search by ID\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {

        case 1:
        {
            int type;
            cout << "Select Type:\n";
            cout << "1.Car  2.Electric  3.Flying  4.Sports  5.Sedan  6.SUV\n";
            cin >> type;

            int id, year, bat, range, speed;
            string mfg, mdl, fuel;

            cout << "ID: ";
            cin >> id;
            cout << "Manufacturer: ";
            cin >> mfg;
            cout << "Model: ";
            cin >> mdl;
            cout << "Year: ";
            cin >> year;

            switch (type)
            {
            case 1:
                cout << "Fuel: ";
                cin >> fuel;
                registry.addVehicle(Car(id, mfg, mdl, year, fuel));
                break;

            case 2:
                cout << "Fuel: ";
                cin >> fuel;
                cout << "Battery: ";
                cin >> bat;
                registry.addVehicle(ElectricCar(id, mfg, mdl, year, fuel, bat));
                break;

            case 3:
                cout << "Fuel: ";
                cin >> fuel;
                cout << "Range: ";
                cin >> range;
                registry.addVehicle(FlyingCar(id, mfg, mdl, year, fuel, range));
                break;

            case 4:
                cout << "Fuel: ";
                cin >> fuel;
                cout << "Battery: ";
                cin >> bat;
                cout << "Top Speed: ";
                cin >> speed;
                registry.addVehicle(SportsCar(id, mfg, mdl, year, fuel, bat, speed));
                break;

            case 5:
                cout << "Fuel: ";
                cin >> fuel;
                registry.addVehicle(Sedan(id, mfg, mdl, year, fuel));
                break;

            case 6:
                cout << "Fuel: ";
                cin >> fuel;
                registry.addVehicle(SUV(id, mfg, mdl, year, fuel));
                break;

            default:
                cout << "Invalid Type!\n";
            }
            break;
        }

        case 2:
            registry.displayAll();
            break;

        case 3:
        {
            int id;
            cout << "Enter ID: ";
            cin >> id;
            registry.searchById(id);
            break;
        }

        case 4:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}
