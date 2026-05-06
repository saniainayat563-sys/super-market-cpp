#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

// Function prototypes
void displayProducts();
void getProductPriceAndName(int code, float* price, string* name);
void processOrder(float* totalBill);
void handleCurrencyConversion(float* totalBill, float* salesTax);
void saveBillToFile(float totalBill, float salesTax, string currency);

// Arrays for products and prices
string products[] = {"Apples (100 per kg)", "Bananas (50 per dozen)", "Milk (60 per liter)", "Bread (40 per loaf)", "Eggs (10 per piece)"};
float prices[] = {100, 50, 60, 40, 10};

int main() {
    float totalBill = 0;

    // Process the ordera
    processOrder(&totalBill);

    // If there is a bill, handle currency conversion and save to file
    if (totalBill > 0) {
        float salesTax = 0;
        handleCurrencyConversion(&totalBill, &salesTax);
        saveBillToFile(totalBill, salesTax, "PKR");
    }

    return 0;
}

void displayProducts() {
    cout << "Select the product by its code: " << endl;
    for (int i = 0; i < 5; i++) {
        cout << i + 1 << ". " << products[i] << endl;
    }
    cout << "0. Exit" << endl;
}

void getProductPriceAndName(int code, float* price, string* name) {
    if (code > 0 && code <= 5) {
        *price = prices[code - 1];
        *name = products[code - 1];
    } else {
        *price = 0;
        *name = "Invalid";
    }
}

void processOrder(float* totalBill) {
    int code = 1, quantity;
    char addProduct;

    do {
        displayProducts();
        cout << "Enter the code: ";
        cin >> code;

        if (code == 0) {
            break;
        } else if (code < 0 || code > 5) {
            cout << "Invalid code, please enter again" << endl;
            continue;
        }

        cout << "Enter the quantity: ";
        cin >> quantity;

        if (quantity <= 0) {
            cout << "Invalid quantity, please enter again" << endl;
            continue;
        }

        float price;
        string name;
        getProductPriceAndName(code, &price, &name);

        float bill = price * quantity;
        *totalBill += bill;

        cout << "Do you want to add more products (Y/N): ";
        cin >> addProduct;

    } while (code != 0 && (addProduct == 'y' || addProduct == 'Y'));
}

void handleCurrencyConversion(float* totalBill, float* salesTax) {
    int currency;
    cout << "Select the currency for payment: " << endl;
    cout << "1. for PKR" << endl;
    cout << "2. for Euro" << endl;
    cout << "3. for Dollar" << endl;
    cout << "Enter currency option: ";
    cin >> currency;

    if (*totalBill > 500 && *totalBill < 2000) {
        *salesTax = *totalBill * 0.02;
    } else if (*totalBill >= 2000) {
        *salesTax = *totalBill * 0.05;
    }

    float conversionRate = 305.25;  // Example conversion rate
    string currencyStr = "PKR";

    switch (currency) {
        case 2:
            *totalBill /= conversionRate;
            *salesTax /= conversionRate;
            currencyStr = "Euros";
            break;
        case 3:
            *totalBill /= conversionRate;
            *salesTax /= conversionRate;
            currencyStr = "Dollars";
            break;
        case 1:
        default:
            currencyStr = "PKR";
            break;
    }

    cout << fixed << setprecision(2);
    cout << "Total Bill in " << currencyStr << " : " << *totalBill + *salesTax << " " << currencyStr << endl;
    cout << "Total Sales Tax : " << *salesTax << " " << currencyStr << endl;
    cout << "Total Product Price excluding Sales Tax : " << *totalBill << " " << currencyStr << endl;

    saveBillToFile(*totalBill + *salesTax, *salesTax, currencyStr);
}

void saveBillToFile(float totalBill, float salesTax, string currency) {
    ofstream billFile("supermarket_bill.txt");
    if (billFile.is_open()) {
        billFile << fixed << setprecision(2);
        billFile << "Total Bill: " << totalBill << " " << currency << endl;
        billFile << "Sales Tax: " << salesTax << " " << currency << endl;
        billFile << "Total excluding Sales Tax: " << totalBill - salesTax << " " << currency << endl;
        billFile.close();
        cout << "Bill saved to supermarket_bill.txt" << endl;
    } else {
        cout << "Unable to open file to save the bill." << endl;
    }
}
