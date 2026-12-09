#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

float calculateTotalCost(float cost, float taxRate) {
    return cost + (cost * taxRate);
}

int startupBanner() {
    cout << "|------------------------------|" << endl;
    cout << "|           COSTIO             |" << endl;
    cout << "| Total Cost & Tax Calculator  |" << endl;
    cout << "|------------------------------|" << endl;
}

int main() {
    cout << "Loading program..." << endl << endl << endl << endl;
    startupBanner();
    return 0;
}