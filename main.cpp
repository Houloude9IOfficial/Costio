// Script built by Nicolas H.
// 9th Dec 2026.

#include <iostream>
#include <iomanip>
#include <cmath>
#include <json/json.h>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
using namespace std;

float clearConsole(bool full, int lines) {
    if (full) {
        for (int i = 0; i < 500; i = i + 1) {
            cout << endl;
        }
    } else {
        for (int i = 0; i < lines; i = i + 1) {
            cout << endl;
        }
    }
}

float calculateTotalCost(float cost, float vatRate) {
    return cost + (cost * (vatRate / 100));
}

float removeVAT(float totalCost, float vatRate) {
    return totalCost / (1 + vatRate / 100);
}

void startupBanner() {
    cout << "|------------------------------|" << endl;
    cout << "|           COSTIO             |" << endl;
    cout << "|       Vat Calculator         |" << endl;
    cout << "|------------------------------|" << endl;
    cout << endl << endl << endl << endl;
}

// This function was generated solely by AI.
pair<string, double> selector() {
    ifstream file("data/vat_rates.json");
    if (!file) {
        cerr << "Could not open data/vat_rates.json. Run Costio from its project folder." << endl;
        return {};
    }

    Json::Value rates;
    Json::CharReaderBuilder reader;
    if (!Json::parseFromStream(reader, file, &rates, nullptr) || !rates.isObject() ||
        !rates["countries"].isArray() || rates["countries"].empty()) {
        cerr << "Could not load the country list." << endl;
        return {};
    }

    const Json::Value& countries = rates["countries"];
    const string attribution = rates["metadata"]["attribution"].asString();
    int countryCount = static_cast<int>(countries.size());
    for (int i = 0; i < countryCount; i++) {
        const Json::Value& country = countries[i];
        if (!country.isObject() || !country["country"].isString() || !country["vat_rate"].isNumeric()) {
            cerr << "Invalid country in data/vat_rates.json." << endl;
            return {};
        }
        cout << i + 1 << ". " << country["country"].asString() << endl;
    }

    cout << attribution << endl << endl << endl;
    while (true) {
        cout << "Select a country (1-" << countryCount << "): ";
        string input;
        if (!getline(cin, input)) {
            return {};
        }

        istringstream line(input);
        int choice;
        char extra;
        if (!(line >> choice) || (line >> extra) || choice < 1 || choice > countryCount) {
            cout << "Enter a number from 1 to " << countryCount << "." << endl;
            continue;
        }

        const Json::Value& country = countries[choice - 1];
        return {country["country"].asString(), country["vat_rate"].asDouble()};
    }
}

float getCost() {
    float cost;
    cout << "Enter the cost of the product or service: ";
    cin >> cost;
    if (cost < 0.10 || cost > 1000000) {
        cout << "Invalid cost. Please enter a value between 0.10 and 1,000,000." << endl;
        return getCost();
    }
    clearConsole(true, 0);
    return cost;
}

int main() {
    cout << "Loading program..." << endl << endl << endl << endl;
    startupBanner();

    auto country = selector();
    if (country.first.empty()) {
        return cin.eof() ? 0 : 1;
    }
    clearConsole(true, 0);
    // cout << country.first << " VAT: " << country.second << "%" << endl;

    float cost = getCost();
    float totalCost = calculateTotalCost(cost, country.second);
    float costWithoutVAT = removeVAT(cost, country.second);
    cout << fixed << setprecision(2);

    cout << "Using your VAT of " << country.second << "% in " 
         << country.first << "," << endl;

    cout << "Your total cost is " << totalCost 
         << " (" << cost * (country.second / 100) 
         << " VAT)." << endl;
    cout << "If you want to remove the VAT, your cost is " 
         << costWithoutVAT << "." << endl;
    return 0;
}
