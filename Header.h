#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// Car structure to store car details
struct Car
{
    string name;
    string vin;
    string color;
    int year;
    float price;
    string model; 
    Car *next; // Pointer to the next car (for linked list)
};

struct Carlist
{
    int size;
    Car *head;
    Car *tail;

    Carlist()
    {
        size = 0;
        head = nullptr;
        tail = nullptr;
    }
};

// Display header for car details
void Header()
{
    cout << left<< setw(5) << "No" << setw(20) << "Name" << setw(20) << "VIN" << setw(20) << "Color" << setw(20) << "Year"
        << setw(20) << "Price" << setw(20) << "Model" << endl;
}
// Create an empty car list
Carlist *createEmptyList()
{
    Carlist *myList = new Carlist;
    return myList;
}
