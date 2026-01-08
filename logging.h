#include <iostream> 
#include <windows.h>

using namespace std ;
void loading() {
        cout << "Logging";
        for (int i = 0; i < 5; ++i) {
            cout << "." << flush;
            Sleep(1000);
        }
        cout << "\nDone.\n";
}