#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include "Header.h"
using namespace std;

// Function declarations
void Header();
void AddBegin(Carlist *myList, Car car);
void Display(Carlist *myList);
void Input(Carlist *myList);
void Search(Carlist *myList, string vin);
void Update(Carlist *myList, string vin);
void Delete(Carlist *myList, string vin);
void loadfile(Carlist *myList);
void savefile(Carlist *myList);

// Function to add a car at the beginning of the list
void AddBegin(Carlist *myList, Car car) {   
    if (myList == nullptr) return;

    Car *newCar = new Car;
    newCar->name = car.name;
    newCar->vin = car.vin;
    newCar->color = car.color;
    newCar->year = car.year;
    newCar->price = car.price;
    newCar->model = car.model;
    newCar->next = nullptr;

    if (myList->head == nullptr) {
        myList->head = newCar;
        myList->tail = newCar;
    } else {
        newCar->next = myList->head;
        myList->head = newCar;
    }
    myList->size++;
}

// Display cars in the list with an order number
void Display(Carlist *myList) {
    if (myList == nullptr || myList->head == nullptr) {
        cout << "No cars to display" << endl;
        return;
    }

    Car *temp = myList->head;
    int order = 1;
    cout << string(62,' ');
    cout << "-------------" << endl;
    cout << string(62,' ');
    cout << "+ Car Lists +";
    cout << string(63,' ') << endl;
    cout << string(62,' ');
    cout << "-------------" << endl;
    cout << endl;
    cout << string(140,'-') << endl;
    Header();
    cout << string(140,'-') << endl;
    while (temp != nullptr) {
        cout << "| " << left << setw(5) << order << "| "  << setw(20) << temp->name << "| "  << setw(20) << temp->vin 
            << "| " << setw(20) << temp->color << "| "  << setw(20) << temp->year << "| "  << setw(20) << fixed << setprecision(2) << temp->price << "| "  
            << setw(20) << temp->model << "| "  << endl;
        cout << string(140,'-') << endl;
        temp = temp->next;
        order++;
    }
}

// Function to add cars to the list
void Input(Carlist *myList) {
    if (myList == nullptr) return;

    // Load existing data from file to preserve old cars
    loadfile(myList);

    int car_count;
    Car car;
    
    cout << "Enter the number of cars to add: ";
    while (!(cin >> car_count) || car_count <= 0) {
        cin.clear();
        cin.ignore(100, '\n');
        cout << "Invalid input. Please enter a positive number: ";
    }
    cin.ignore();
    
    for (int i = 1; i <= car_count; i++) {
        cout << "\nEnter details for car " << i << ":\n";
        
        cout << "Name: ";
        getline(cin, car.name);
        while (car.name.empty()) {
            cout << "Name cannot be empty. Enter again: ";
            getline(cin, car.name);
        }
        
        cout << "VIN: ";
        getline(cin, car.vin);
        while (car.vin.empty()) {
            cout << "VIN cannot be empty. Enter again: ";
            getline(cin, car.vin);
        }
        
        cout << "Color: ";
        getline(cin, car.color);
        while (car.color.empty()) {
            cout << "Color cannot be empty. Enter again: ";
            getline(cin, car.color);
        }
        
        cout << "Year: ";
        while (!(cin >> car.year) || car.year <= 0) {
            cin.clear();
            cin.ignore(100, '\n');
            cout << "Invalid input. Please enter a valid year: ";
        }
        cin.ignore();
        
        cout << "Price: ";
        while (!(cin >> car.price) || car.price < 0) {
            cin.clear();
            cin.ignore(100, '\n');
            cout << "Invalid input. Please enter a valid positive price: ";
        }
        cin.ignore();
        
        cout << "Model: ";
        getline(cin, car.model);
        while (car.model.empty()) {
            cout << "Model cannot be empty. Enter again: ";
            getline(cin, car.model);
        }

        AddBegin(myList, car);
    }
}

// Search for a car by VIN
void Search(Carlist *myList, string vin) {
    if (myList == nullptr || myList->head == nullptr) {
        cout << "No cars in inventory to search." << endl;
        return;
    }

    Car *temp = myList->head;
    bool found = false;
    int order = 1;

    while (temp != nullptr) {
        if (temp->vin == vin) {
            if (!found) {
                cout << string(62,' ');
                cout << "-------------" << endl;
                cout << string(62,' ');
                cout << "+ Car Found +";
                cout << string(63,' ') << endl;
                cout << string(62,' ');
                cout << "-------------" << endl;
                cout << endl;
                cout << string(140,'-') << endl;
                Header();
                cout << string(140,'-') << endl;
            }
            cout << left << setw(5) << order << setw(20) << temp->name << setw(20) << temp->vin 
                << setw(20) << temp->color << setw(20) << temp->year << setw(20) << fixed << setprecision(2) << temp->price 
                << setw(20) << temp->model << endl;
            found = true;
            break; 
            cout << string(140,'-') << endl;
        }
        temp = temp->next;
        order++;
    }
    
    if (!found) {
        cout << "Car not found." << endl;
    }
}

// Update a car's details by VIN
void Update(Carlist *myList, string vin) {
    if (myList == nullptr || myList->head == nullptr) {
        cout << "No cars in inventory to update." << endl;
        return;
    }

    Car *temp = myList->head;
    bool found = false;
    
    while (temp != nullptr) {
        if (temp->vin == vin) {
            found = true;
            break;
        }
        temp = temp->next;
    }
    
    if (!found) {
        cout << "Car with VIN " << vin << " not found." << endl;
        return;
    }
    
    string original_vin = temp->vin;
    int upop;
    do {
        cout << "+-----------------------------------------------+" << endl;
        cout << "+ Update Menu for car with VIN: " << vin << endl;
        cout << "+-----------------------------------------------+" << endl;
        cout << "+   1. Update Name                              +" << endl;
        cout << "+-----------------------------------------------+" << endl;
        cout << "+   2. Update VIN                               +" << endl;
        cout << "+-----------------------------------------------+" << endl;
        cout << "+   3. Update Color                             +" << endl;
        cout << "+-----------------------------------------------+" << endl;
        cout << "+   4. Update Year                              +" << endl;
        cout << "+-----------------------------------------------+" << endl;
        cout << "+   5. Update Price                             +" << endl;
        cout << "+-----------------------------------------------+" << endl;
        cout << "+   6. Update Model                             +" << endl;
        cout << "+-----------------------------------------------+" << endl;
        cout << "+   7. Update all details                       +" << endl;
        cout << "+-----------------------------------------------+" << endl;
        cout << "+   8. Exit update menu                         +" << endl;
        cout << "+-----------------------------------------------+" << endl;
        cout << "          ----> Enter your choice: ";
        
        if (!(cin >> upop)) {
            cin.clear();
            cin.ignore(100, '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }
        cin.ignore();
        
        switch (upop) {
            case 1: {
                cout << "                      ----> Enter new name: ";
                getline(cin, temp->name);
                while (temp->name.empty()) {
                    cout << "                      ----> Name cannot be empty. Enter again: ";
                    getline(cin, temp->name);
                }
                cout << "                      ----> Name updated successfully." << endl;
                break;
            }
            case 2: {
                string new_vin;
                cout << "                      ----> Enter new VIN: ";
                getline(cin, new_vin);
                while (new_vin.empty()) {
                    cout << "                      ----> VIN cannot be empty. Enter again: ";
                    getline(cin, new_vin);
                }
                // Check for unique VIN
                Car *check = myList->head;
                bool vin_exists = false;
                while (check != nullptr) {
                    if (check != temp && check->vin == new_vin) {
                        vin_exists = true;
                        break;
                    }
                    check = check->next;
                }
                if (vin_exists) {
                    cout << "Error: A car with this VIN already exists. VIN must be unique." << endl;
                } else {
                    temp->vin = new_vin;
                    cout << "VIN updated successfully." << endl;
                }
                break;
            }
            case 3: {
                cout << "                      ----> Enter new color: ";
                getline(cin, temp->color);
                while (temp->color.empty()) {
                    cout << "                      ----> Color cannot be empty. Enter again: ";
                    getline(cin, temp->color);
                }
                cout << "Color updated successfully." << endl;
                break;
            }
            case 4: {
                cout << "                      ----> Enter new year: ";
                while (!(cin >> temp->year) || temp->year <= 0) {
                    cin.clear();
                    cin.ignore(100, '\n');
                    cout << "Invalid input. Please enter a valid year: ";
                }
                cin.ignore();
                cout << "Year updated successfully." << endl;
                break;
            }
            case 5: {
                cout << "                      ----> Enter new price: ";
                while (!(cin >> temp->price) || temp->price < 0) {
                    cin.clear();
                    cin.ignore(100, '\n');
                    cout << "                      ----> Invalid input. Please enter a valid positive price: ";
                }
                cin.ignore();
                cout << "Price updated successfully." << endl;
                break;
            }
            case 6: {
                cout << "                      ----> Enter new model: ";
                getline(cin, temp->model);
                while (temp->model.empty()) {
                    cout << "                      ----> Model cannot be empty. Enter again: ";
                    getline(cin, temp->model);
                }
                cout << "Model updated successfully." << endl;
                break;
            }
            case 7: {
                cout << "                      ----> Enter new details for the car:\n";
                cout << "                      ----> Name: ";
                getline(cin, temp->name);
                while (temp->name.empty()) {
                    cout << "                      ----> Name cannot be empty. Enter again: ";
                    getline(cin, temp->name);
                }
                string new_vin;
                bool vin_ok = false;
                while (!vin_ok) {
                    cout << "                      ----> VIN: ";
                    getline(cin, new_vin);
                    if (new_vin.empty()) {
                        cout << "                      ----> VIN cannot be empty. Enter again: ";
                        continue;
                    }
                    if (new_vin == original_vin) {
                        vin_ok = true;
                        break;
                    }
                    Car *check = myList->head;
                    bool vin_exists = false;
                    while (check != nullptr) {
                        if (check != temp && check->vin == new_vin) {
                            vin_exists = true;
                            break;
                        }
                        check = check->next;
                    }
                    if (vin_exists) {
                        cout << "Error: A car with this VIN already exists. Please enter a unique VIN." << endl;
                    } else {
                        vin_ok = true;
                        temp->vin = new_vin;
                    }
                }
                
                cout << "                      ----> Color: ";
                getline(cin, temp->color);
                while (temp->color.empty()) {
                    cout << "                      ----> Color cannot be empty. Enter again: ";
                    getline(cin, temp->color);
                }
                
                cout << "                      ----> Year: ";
                while (!(cin >> temp->year) || temp->year <= 0) {
                    cin.clear();
                    cin.ignore(100, '\n');
                    cout << "                      ----> Invalid input. Please enter a valid year: ";
                }
                cin.ignore();
                
                cout << "                      ----> Price: ";
                while (!(cin >> temp->price) || temp->price < 0) {
                    cin.clear();
                    cin.ignore(100, '\n');
                    cout << "                      ----> Invalid input. Please enter a valid positive price: ";
                }
                cin.ignore();
                
                cout << "                      ----> Model: ";
                getline(cin, temp->model);
                while (temp->model.empty()) {
                    cout << "                      ----> Model cannot be empty. Enter again: ";
                    getline(cin, temp->model);
                }
                cout << "All details updated successfully." << endl;
                break;
            }
            case 8: {
                cout << "Exiting update menu." << endl;
                break;
            }
            default: {
                cout << "Invalid choice. Please try again." << endl;
                break;
            }
        }
    } while (upop != 8);
}

// Delete a car by VIN
void Delete(Carlist *myList, string vin) {
    if (myList == nullptr || myList->head == nullptr) {
        cout << "No cars to delete." << endl;
        return;
    }

    Car *temp = myList->head;
    Car *prev = nullptr;        
    while (temp != nullptr && temp->vin != vin) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "Car not found." << endl;
        return;
    }

    if (prev == nullptr) {
        myList->head = temp->next;
    } else {
        prev->next = temp->next;
    }
    if (temp == myList->tail) {
        myList->tail = prev;
        if (prev != nullptr) {
            prev->next = nullptr;
        }
    }

    delete temp;
    myList->size--;
    cout << "Car deleted successfully." << endl;
}

// Load cars from file
void loadfile(Carlist *myList) {
    if (myList == nullptr) return;

    // Clear existing list to prevent duplicates
    Car *current = myList->head;
    while (current != nullptr) {
        Car *temp = current;    
        current = current->next;
        delete temp;
    }
    myList->head = nullptr;
    myList->tail = nullptr;
    myList->size = 0;

    ifstream inFile("Car-List.csv");
    if (!inFile.is_open()) {
        cout << "Error opening file for reading." << endl;
        return;
    }

    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        
        stringstream ss(line);
        Car car;
        string stoiyear,stoiprice;

        getline(ss, car.name, ',');
        getline(ss, car.vin, ',');
        getline(ss, car.color, ',');
        getline(ss, stoiyear, ','); 
        getline(ss, stoiprice, ',');
        getline(ss, car.model);

        car.year = stoi(stoiyear);
        car.price = stoi(stoiprice);

        AddBegin(myList, car);
    }
    inFile.close();
}

// Save cars to file
void savefile(Carlist *myList) {
    if (myList == nullptr) return;

    ofstream outFile("Car-List.csv");
    if (!outFile.is_open()) {
        cout << "Error opening file for writing." << endl;
        return;
    }

    Car *temp = myList->head;
    while (temp != nullptr) {
        outFile << temp->name << "," << temp->vin << "," << temp->color << "," 
                << temp->price << "," << fixed << setprecision(2) << temp->price 
                << "," << temp->model << endl;
        temp = temp->next;
    }
    
    outFile.close();
}

