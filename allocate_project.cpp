
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;


// ========================================
// CLASS 1: CRATE
// ========================================

class Crate {
private:
    string product;
    double minTemp;
    double maxTemp;
    int remainingDays;

public:

    // Default Constructor
    Crate() {
        product = "";
        minTemp = 0;
        maxTemp = 0;
        remainingDays = 0;

        cout << "Crate Default Constructor Called\n";
    }

    // Parameterized Constructor
    Crate(string p, double minT, double maxT, int days) {
        product = p;
        minTemp = minT;
        maxTemp = maxT;
        remainingDays = days;

        cout << "Crate Constructor Called: "
             << product << endl;
    }

    // Copy Constructor
    Crate(const Crate& c) {
        product = c.product;
        minTemp = c.minTemp;
        maxTemp = c.maxTemp;
        remainingDays = c.remainingDays;

        cout << "Crate Copy Constructor Called: "
             << product << endl;
    }

    // Destructor
    ~Crate() {
        if (product != "") {
            cout << "Crate Destructor Called: "
                 << product << endl;
        }
    }

    // Getter Functions
    string getProduct() const {
        return product;
    }

    int getRemainingDays() const {
        return remainingDays;
    }

    // Display Function
    void display() const {
        cout << "Product Name: " << product << endl;

        cout << "Temperature Range: "
             << minTemp << " to "
             << maxTemp << " C" << endl;

        cout << "Remaining Shelf Life: "
             << remainingDays << " days" << endl;
    }

    // Expiry Checking
    void checkExpiry() const {

        if (remainingDays <= 0) {
            cout << product << " is EXPIRED!\n";
        }
        else if (remainingDays <= 3) {
            cout << "WARNING: " << product
                 << " is nearing expiry!\n";
        }
        else {
            cout << product << " is fresh.\n";
        }
    }
};


// ========================================
// CLASS 2: CHAMBER
// ========================================

class Chamber {
private:
    Crate* crates;
    int capacity;
    int count;

public:

    // Constructor
    Chamber(int cap) {

        if (cap <= 0) {
            throw invalid_argument(
                "Capacity must be positive!"
            );
        }

        capacity = cap;
        count = 0;

        crates = new Crate[capacity];

        cout << "\nChamber Constructor Called. Capacity: "
             << capacity << endl;
    }

    // Prevent Shallow Copying
    Chamber(const Chamber&) = delete;

    Chamber& operator=(const Chamber&) = delete;

    // Add Crate
    void addCrate(const Crate& c) {

        if (count >= capacity) {
            throw overflow_error(
                "Chamber capacity is full!"
            );
        }

        crates[count] = c;
        count++;

        cout << "Crate Added Successfully!\n";
    }

    // Display All Crates
    void displayCrates() const {

        if (count == 0) {
            cout << "No crates in this chamber.\n";
            return;
        }

        for (int i = 0; i < count; i++) {

            cout << "\nCrate " << i + 1 << endl;

            crates[i].display();
        }
    }

    // Find Crate
    int findCrate(string name) const {

        for (int i = 0; i < count; i++) {

            if (crates[i].getProduct() == name) {
                return i;
            }
        }

        return -1;
    }

    // Get Crate
    Crate getCrate(int index) const {

        if (index < 0 || index >= count) {
            throw out_of_range(
                "Invalid crate index!"
            );
        }

        return crates[index];
    }

    // Remove Crate
    void removeCrate(int index) {

        if (index < 0 || index >= count) {
            cout << "Invalid crate index!\n";
            return;
        }

        for (int i = index; i < count - 1; i++) {
            crates[i] = crates[i + 1];
        }

        // Clear the last occupied position
        crates[count - 1] = Crate();

        count--;

        cout << "Crate Removed Successfully!\n";
    }

    // Expiry Report
    void expiryReport() const {

        if (count == 0) {
            cout << "No crates available.\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            crates[i].checkExpiry();
        }
    }

    // Remove Expired Crates
    void removeExpired() {

        int i = 0;

        while (i < count) {

            if (crates[i].getRemainingDays() <= 0) {

                cout << "Removing Expired Product: "
                     << crates[i].getProduct() << endl;

                removeCrate(i);
            }
            else {
                i++;
            }
        }
    }

    // Destructor
    ~Chamber() {

        cout << "\nChamber Destructor Called\n";

        delete[] crates;

        cout << "Chamber Memory Released Successfully\n";
    }
};


// ========================================
// CLASS 3: COLD STORAGE
// ========================================

class ColdStorage {
private:
    vector<Chamber*> chambers;

public:

    // DEFAULT CONSTRUCTOR
    ColdStorage() {

        cout << "\nColdStorage Constructor Called\n";
    }

    // Prevent Copying
    ColdStorage(const ColdStorage&) = delete;

    ColdStorage& operator=(const ColdStorage&) = delete;

    // Add Chamber
    void addChamber(int capacity) {

        if (capacity <= 0) {
            throw invalid_argument(
                "Capacity must be positive!"
            );
        }

        Chamber* newChamber = new Chamber(capacity);

        try {
            chambers.push_back(newChamber);
        }
        catch (...) {
            delete newChamber;
            throw;
        }

        cout << "Chamber Created Successfully!\n";
    }

    // Get Chamber
    Chamber& getChamber(int index) {

        if (index < 0 ||
            index >= (int)chambers.size()) {

            throw out_of_range(
                "Invalid chamber number!"
            );
        }

        return *chambers[index];
    }

    // Move Crate
    void moveCrate(
        int source,
        int destination,
        string name
    ) {

        Chamber& src = getChamber(source);
        Chamber& dest = getChamber(destination);

        int index = src.findCrate(name);

        if (index == -1) {

            cout << "Crate Not Found!\n";
            return;
        }

        // Get Crate
        Crate temp = src.getCrate(index);

        // Add to Destination
        dest.addCrate(temp);

        // Remove from Source
        src.removeCrate(index);

        cout << "Crate Moved Successfully!\n";
    }

    // Display All Chambers
    void displayAll() const {

        for (int i = 0;
             i < (int)chambers.size(); i++) {

            cout << "\n========== CHAMBER "
                 << i + 1 << " ==========\n";

            chambers[i]->displayCrates();
        }
    }

    // Expiry Report
    void showExpiryReport() const {

        cout << "\n========== EXPIRY REPORT ==========\n";

        for (int i = 0;
             i < (int)chambers.size(); i++) {

            cout << "\nChamber " << i + 1 << ":\n";

            chambers[i]->expiryReport();
        }
    }

    // Remove All Expired Crates
    void removeAllExpired() {

        for (int i = 0;
             i < (int)chambers.size(); i++) {

            chambers[i]->removeExpired();
        }
    }

    // Destructor
    ~ColdStorage() {

        cout << "\nColdStorage Destructor Called\n";

        for (int i = 0;
             i < (int)chambers.size(); i++) {

            delete chambers[i];
        }

        chambers.clear();

        cout << "All Chambers Released Successfully\n";
    }
};


// ========================================
// MAIN FUNCTION
// ========================================

int main() {

    ColdStorage storage;

    int numberOfChambers;

    cout << "\n====================================\n";
    cout << " COLD STORAGE PERISHABLE STOCK MONITOR\n";
    cout << "====================================\n";

    cout << "\nEnter number of chambers: ";
    cin >> numberOfChambers;

    if (numberOfChambers <= 0) {

        cout << "Invalid number of chambers!\n";

        return 0;
    }

    // Create Chambers
    for (int i = 0; i < numberOfChambers; i++) {

        int capacity;

        cout << "\nEnter capacity of Chamber "
             << i + 1 << ": ";

        cin >> capacity;

        if (capacity <= 0) {

            cout << "Capacity must be positive. Try again.\n";

            i--;
            continue;
        }

        try {
            storage.addChamber(capacity);
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
            i--;
        }
    }

    int choice;

    do {

        cout << "\n========== MAIN MENU ==========\n";

        cout << "1. Add Crate\n";
        cout << "2. Display All Crates\n";
        cout << "3. Move Crate\n";
        cout << "4. Remove Crate\n";
        cout << "5. Expiry Report\n";
        cout << "6. Remove Expired Crates\n";
        cout << "7. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        try {

            int chamberNo;
            string name;

            switch (choice) {

                // ADD CRATE
                case 1: {

                    cout << "Enter chamber number: ";
                    cin >> chamberNo;

                    cout << "Enter product name: ";
                    cin >> ws;
                    getline(cin, name);

                    double minT, maxT;
                    int days;

                    cout << "Enter minimum temperature: ";
                    cin >> minT;

                    cout << "Enter maximum temperature: ";
                    cin >> maxT;

                    cout << "Enter remaining shelf life: ";
                    cin >> days;

                    if (minT > maxT || days < 0) {

                        throw invalid_argument(
                            "Invalid crate details!"
                        );
                    }

                    Crate c(name, minT, maxT, days);

                    storage.getChamber(
                        chamberNo - 1
                    ).addCrate(c);

                    break;
                }

                // DISPLAY CRATES
                case 2: {

                    storage.displayAll();

                    break;
                }

                // MOVE CRATE
                case 3: {

                    int source, destination;

                    cout << "Enter source chamber: ";
                    cin >> source;

                    cout << "Enter destination chamber: ";
                    cin >> destination;

                    cout << "Enter product name: ";
                    cin >> ws;
                    getline(cin, name);

                    storage.moveCrate(
                        source - 1,
                        destination - 1,
                        name
                    );

                    break;
                }

                // REMOVE CRATE
                case 4: {

                    cout << "Enter chamber number: ";
                    cin >> chamberNo;

                    cout << "Enter product name: ";
                    cin >> ws;
                    getline(cin, name);

                    Chamber& ch =
                        storage.getChamber(chamberNo - 1);

                    int index = ch.findCrate(name);

                    if (index == -1) {
                        cout << "Crate Not Found!\n";
                    }
                    else {
                        ch.removeCrate(index);
                    }

                    break;
                }

                // EXPIRY REPORT
                case 5: {

                    storage.showExpiryReport();

                    break;
                }

                // REMOVE EXPIRED CRATES
                case 6: {

                    storage.removeAllExpired();

                    cout << "Expired Crates Checked and Removed!\n";

                    break;
                }

                // EXIT
                case 7: {

                    cout << "Exiting Cold Storage System...\n";

                    break;
                }

                default: {

                    cout << "Invalid Choice!\n";

                }
            }
        }

        catch (const exception& e) {

            cout << "\nError: " << e.what() << endl;
        }

    } while (choice != 7);

    return 0;
}
