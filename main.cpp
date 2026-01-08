#include <iostream>
#include <windows.h>
#include "Fuction.h"
using namespace std;
int main()
{
    Carlist *car_list = new Carlist();
    bool input_check = false;
    bool del = false;
    bool update_check = false;
    bool search_check = false;
    loadfile(car_list);  

    int op;
    cout << "Clent Login";
    for (int i = 1; i <= 4; i++) {
        cout <<"." << flush;
        Sleep(1000);
    }
    cout << endl;
    do
    {
        cout << "+---------------------------------+" << endl;
        cout << "+ Car Inventory Management System +" << endl;
        cout << "+---------------------------------+" << endl;
        cout << "+   1. Add a car                  +" << endl;
        cout << "+---------------------------------+" << endl;
        cout << "+   2. Display all cars           +" << endl;
        cout << "+---------------------------------+" << endl;
        cout << "+   3. Search a car               +" << endl;
        cout << "+---------------------------------+" << endl;
        cout << "+   4. Delete a car               +" << endl;
        cout << "+---------------------------------+" << endl;
        cout << "+   5. Update a car               +" << endl;
        cout << "+---------------------------------+" << endl;
        cout << "+   6. Exit                       +" << endl;
        cout << "+---------------------------------+" << endl;
        cout << "        ---> Enter your choice: ";
        // Validate menu choice input
        if (!(cin >> op))
        {
            cin.clear();
            cin.ignore(100, '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }
        cin.ignore();

        switch (op)
        {
        case 1:
        {
            Input(car_list);
            input_check = true;
            savefile(car_list);
            break;
        }
        case 2:
        {   
            if (input_check == false && del == false && update_check == false && search_check == false)
            {
                Display(car_list);
            }
            else
            {
                Display(car_list);
            }
            break;
        }
        case 3:
        {
            string vin_search;
            cout << "Enter the VIN of the car to search: ";
            getline(cin, vin_search);
            if(search_check == false)
            {
                Search(car_list, vin_search);
            }
            else{
                Search(car_list, vin_search);
            }
            
            break;
        }
        case 4:
        {
            string vin_delete;
            cout << "Enter the VIN of the car to delete: ";
            getline(cin, vin_delete);
            Delete(car_list, vin_delete);
            del = true;
            savefile(car_list);
            break;
        }
        case 5:
        {
            string vin_update;
            cout << "Enter the VIN of the car to update: ";
            getline(cin, vin_update);
            Update(car_list, vin_update);
            savefile(car_list);
            update_check = true;
            break;
        }
        case 6:
        {
            cout << "Exiting the program." << endl;
            break;
        }
        default:
        {
            cout << "Invalid choice. Please try again." << endl;
            break;
        }
        }
    } while (op != 6);

    return 0;
}