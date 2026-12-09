#include <iostream>
#include <iomanip>
#include <cmath>
#include <json/json.h>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
using namespace std;

float calculateTotalCost(float cost, float taxRate) {
    return cost + (cost * taxRate);
}

void startupBanner() {
    cout << "|------------------------------|" << endl;
    cout << "|           COSTIO             |" << endl;
    cout << "| Total Cost & Tax Calculator  |" << endl;
    cout << "|------------------------------|" << endl;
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

    cout << attribution << endl;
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

int main() {
    cout << "Loading program..." << endl << endl << endl << endl;
    startupBanner();

    auto country = selector();
    if (country.first.empty()) {
        return cin.eof() ? 0 : 1;
    }
    cout << country.first << " VAT: " << country.second << "%" << endl;
    return 0;
}
