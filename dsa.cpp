#include <bits/stdc++.h>
using namespace std;

// Console Colors
#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define CYAN    "\033[36m"  //blue color 
#define YELLOW  "\033[33m"

class Passenger {
private:
    static int ticketCounter;
    int ticketNumber;
    string name;
    int age;
    string gender;
    string contact;
    string status;
    string seat;

public:
    Passenger(string n, int a, string g, string c, string s, string seatNum = ""): name(n), age(a), gender(g), contact(c), status(s), seat(seatNum){
        ticketNumber = ticketCounter++;
    }

    int getTicketNumber() const {
              return ticketNumber; 
    }
    string getName() const { return name; }
    int getAge() const { return age; }
    string getGender() const { return gender; }
    string getContact() const { return contact; }
    string getStatus() const { return status; }
    string getSeat() const { return seat; }


    void setStatus(string s) {
             status = s; 
    }
    void setName(string n) { name = n; }
    void setAge(int a) { age = a; }
    void setGender(string g) { gender = g; }
    void setContact(string c) { contact = c; }
    void setSeat(string s) { seat = s; }




    string toCSV() const {
        return to_string(ticketNumber) + "," + name + "," + to_string(age) + "," + gender + "," + contact + "," + seat + "," + status;
    }

    string toString() const {
        char buffer[200];
        sprintf(buffer, "%-8d %-15s %-5d %-8s %-15s %-6s %-10s",
                ticketNumber, name.c_str(), age, gender.c_str(), contact.c_str(), seat.c_str(), status.c_str());
        return string(buffer);
    }

    // For priority queue comparison
    bool operator<(const Passenger& other) const {
        return age < other.age; // higher age gets priority
    }
};





int Passenger::ticketCounter = 1001;

class RailwayQueueManager {
private:
    int totalSeats;
    vector<Passenger> confirmedList;
    priority_queue<Passenger> waitingQueue;

public:
    RailwayQueueManager(int seats) : totalSeats(seats) {}

    bool bookSeat(Passenger &p) {
        if ((int)confirmedList.size() < totalSeats) {
            p.setStatus("Confirmed");
            p.setSeat("S" + to_string(confirmedList.size() + 1));
            confirmedList.push_back(p);
            return true;
        } else {
            p.setStatus("Waiting");
            p.setSeat("-");
            waitingQueue.push(p);
            return false;
        }
    }

    bool cancelBooking(int ticketNumber) {
        // Cancel from confirmed
        for (auto it = confirmedList.begin(); it != confirmedList.end(); ++it) {
            if (it->getTicketNumber() == ticketNumber) {
                string freedSeat = it->getSeat();
                confirmedList.erase(it);

                if (!waitingQueue.empty()) {
                    Passenger next = waitingQueue.top();
                    waitingQueue.pop();
                    next.setStatus("Confirmed");
                    next.setSeat(freedSeat);
                    confirmedList.push_back(next);
                }
                return true;
            }
        }

        // Cancel from waiting
        priority_queue<Passenger> tempQueue;
        bool removed = false;
        while (!waitingQueue.empty()) {
            Passenger p = waitingQueue.top();
            waitingQueue.pop();
            if (p.getTicketNumber() == ticketNumber) {
                removed = true;
                continue;
            }
            tempQueue.push(p);
        }
        waitingQueue = tempQueue;
        return removed;
    }

    Passenger* searchByTicket(int ticketNumber) {
        for (auto &p : confirmedList)
            if (p.getTicketNumber() == ticketNumber) return &p;

        // For waiting list, we need to copy to a vector to return a pointer safely
        vector<Passenger> tempList;
        priority_queue<Passenger> tempQueue = waitingQueue;
        while (!tempQueue.empty()) {
            tempList.push_back(tempQueue.top());
            tempQueue.pop();
        }
        for (auto &p : tempList) {
            if (p.getTicketNumber() == ticketNumber) return &p;
        }
        return nullptr;
    }

    vector<Passenger> searchByName(string name) {
        vector<Passenger> result;
        for (auto &p : confirmedList)
            if (strcasecmp(p.getName().c_str(), name.c_str()) == 0) result.push_back(p);

        priority_queue<Passenger> tempQueue = waitingQueue;
        vector<Passenger> tempList;
        while (!tempQueue.empty()) { tempList.push_back(tempQueue.top()); tempQueue.pop(); }
        for (auto &p : tempList) {
            if (strcasecmp(p.getName().c_str(), name.c_str()) == 0) result.push_back(p);
        }
        return result;
    }

    bool editPassenger(int ticketNumber, string name, int age, string gender, string contact) {
        for (auto &p : confirmedList) {
            if (p.getTicketNumber() == ticketNumber) {
                p.setName(name);
                p.setAge(age);
                p.setGender(gender);
                p.setContact(contact);
                return true;
            }
        }
        return false;
    }

    int getAvailableSeats() const { return totalSeats - confirmedList.size(); }
    int getWaitingCount() const { return waitingQueue.size(); }
    vector<Passenger> getConfirmedList() const { return confirmedList; }

    vector<Passenger> getWaitingList() const {
        vector<Passenger> list;
        priority_queue<Passenger> tempQueue = waitingQueue;
        while (!tempQueue.empty()) {
            list.push_back(tempQueue.top());
            tempQueue.pop();
        }
        return list;
    }

    void exportToCSV(string filename) {
        ofstream file(filename);
        file << "Ticket,Name,Age,Gender,Contact,Seat,Status\n";
        for (auto &p : confirmedList) file << p.toCSV() << "\n";
        priority_queue<Passenger> tempQueue = waitingQueue;
        while (!tempQueue.empty()) {
            file << tempQueue.top().toCSV() << "\n";
            tempQueue.pop();
        }
        file.close();
    }
};

// --- Global Variables ---
const int TOTAL_SEATS = 5;
RailwayQueueManager manager(TOTAL_SEATS);

// Helper: Get Integer Input
int getIntInput() {
    int val;
    while (true) {
        if (cin >> val) { cin.ignore(); return val; }
        else { cout << RED << "Invalid input. Enter a number: " << RESET; cin.clear(); cin.ignore(1000, '\n'); }
    }
}


















// --- Booking Function ---
void bookSeat() {
    string name, gender, contact;
    int age;

    while (true) {
    cout << "Enter Name: ";
    getline(cin, name);
    if (name.empty()) {
        cout << RED << "Name cannot be empty." << RESET << endl;
        continue;
    }
    if (regex_match(name, regex("^[A-Za-z ]+$"))) break;  // only letters and spaces
    cout << RED << "Invalid name. Use letters only." << RESET << endl;
}


    cout << "Enter Age: "; 
    age = getIntInput();
    if (age < 0 || age > 120) { cout << RED << "Invalid age." << RESET << endl; return; }

    while (true) {
        cout << "Enter Gender (M/F): "; getline(cin, gender);
        if (!gender.empty()) { char g = toupper(gender[0]); if (g=='M'||g=='F') { gender = g; break; } }
        cout << RED << "Invalid input. Enter M or F." << RESET << endl;
    }

    while (true) {
        cout << "Enter Contact Number: "; getline(cin, contact);
        if (regex_match(contact, regex("\\d{10}"))) break;
        cout << RED << "Invalid contact number. Must be 10 digits." << RESET << endl;
    }

    Passenger p(name, age, gender, contact, "");

    bool confirmed = manager.bookSeat(p);

    cout << GREEN << "\nSeat booked successfully!" << RESET << endl;
    printf("%-8s %-15s %-5s %-8s %-15s %-6s %-10s\n", "Ticket", "Name", "Age", "Gender", "Contact", "Seat", "Status");
    cout << p.toString() << endl;
}





// --- Cancel Booking ---
void cancelBooking() {
    cout << "Enter Ticket Number to cancel: ";
    int ticket = getIntInput();
    if (manager.cancelBooking(ticket)) cout << GREEN << "Booking cancelled." << RESET << endl;
    else cout << RED << "No booking found with that ticket number." << RESET << endl;
}




// --- Show Confirmed ---
void showConfirmed() {
    auto list = manager.getConfirmedList();
    cout << CYAN << "\n--- Confirmed Passengers ---" << RESET << endl;
    if (list.empty()) { cout << "No confirmed passengers." << endl; return; }
    printf("%-8s %-15s %-5s %-8s %-15s %-6s %-10s\n", "Ticket", "Name", "Age", "Gender", "Contact", "Seat", "Status");
    for (auto &p : list) cout << p.toString() << endl;
}

// --- Show Waiting ---
void showWaiting() {
    auto list = manager.getWaitingList();
    cout << YELLOW << "\n--- Waiting List ---" << RESET << endl;
    if (list.empty()) { cout << "No passengers in waiting list." << endl; return; }
    printf("%-8s %-15s %-5s %-8s %-15s %-6s %-10s\n", "Ticket", "Name", "Age", "Gender", "Contact", "Seat", "Status");
    for (auto &p : list) cout << p.toString() << endl;
}

// --- Search Passenger ---
void searchPassenger() {
    cout << "Search by: 1. Ticket Number 2. Name\n";
    int choice = getIntInput();
    if (choice == 1) {
        cout << "Enter Ticket Number: ";
        int ticket = getIntInput();
        Passenger* p = manager.searchByTicket(ticket);
        if (p) { printf("%-8s %-15s %-5s %-8s %-15s %-6s %-10s\n", "Ticket", "Name", "Age", "Gender", "Contact", "Seat", "Status"); cout << p->toString() << endl; }
        else cout << RED << "No passenger found." << RESET << endl;
    } else if (choice == 2) {
        cout << "Enter Name: ";
        string name; getline(cin, name);
        auto list = manager.searchByName(name);
        if (!list.empty()) { printf("%-8s %-15s %-5s %-8s %-15s %-6s %-10s\n", "Ticket", "Name", "Age", "Gender", "Contact", "Seat", "Status"); for (auto &p : list) cout << p.toString() << endl; }
        else cout << RED << "No passenger found." << RESET << endl;
    } else cout << RED << "Invalid option." << RESET << endl;
}

// --- Edit Passenger ---
void editPassenger() {
    cout << "Enter Ticket Number to edit: ";
    int ticket = getIntInput();
    Passenger* p = manager.searchByTicket(ticket);
    if (!p) { cout << RED << "No passenger found with that ticket number." << RESET << endl; return; }

    string name, gender, contact;
    int age;

    while (true) {
    cout << "Enter New Name (leave blank to keep current): ";
    getline(cin, name);
    if (name.empty()) { name = p->getName(); break; }
    if (regex_match(name, regex("^[A-Za-z ]+$"))) break;
    cout << RED << "Invalid name. Use letters only." << RESET << endl;
}


    while (true) {
        cout << "Enter New Age (-1 to keep current): ";
        string input; getline(cin, input);
        if (input == "-1") { age = p->getAge(); break; }
        try { age = stoi(input); if (age >= 0 && age <= 120) break; } catch(...) {}
        cout << RED << "Invalid age." << RESET << endl;
    }

    while (true) {
        cout << "Enter New Gender (M/F, leave blank to keep current): ";
        getline(cin, gender);
        if (gender.empty()) { gender = p->getGender(); break; }
        char g = toupper(gender[0]);
        if (g=='M'||g=='F') { gender=g; break; }
        else cout << RED << "Invalid input." << RESET << endl;
    }

    while (true) {
        cout << "Enter New Contact (leave blank to keep current): ";
        getline(cin, contact);
        if (contact.empty()) { contact = p->getContact(); break; }
        if (regex_match(contact, regex("\\d{10}"))) break;
        else cout << RED << "Invalid contact." << RESET << endl;
    }

    if (manager.editPassenger(ticket, name, age, gender, contact))
        cout << GREEN << "Passenger details updated." << RESET << endl;
    else
        cout << RED << "Failed to update passenger." << RESET << endl;
}

// --- Export CSV ---
void exportCSV() {
    cout << "Enter filename (e.g., passengers.csv): ";
    string filename; getline(cin, filename);
    try { manager.exportToCSV(filename); cout << GREEN << "Exported to " << filename << RESET << endl; }
    catch(...) { cout << RED << "Failed to export." << RESET << endl; }
}

// --- Main ---
int main() {
    while (true) {
        cout << CYAN << "\n--- Railway Waiting Queue Management System ---" << RESET << endl;
        cout << "Available Seats: " << GREEN << manager.getAvailableSeats() << RESET << " / " << TOTAL_SEATS << endl;
        cout << "Waiting List: " << YELLOW << manager.getWaitingCount() << RESET << endl;
        cout << "1. Book Seat\n2. Cancel Booking\n3. Show Confirmed Passengers\n4. Show Waiting List\n5. Search Passenger\n6. Edit Passenger Details\n7. Export Passenger List to CSV\n8. Exit\n";
        cout << "Enter choice: ";
        int choice = getIntInput();
        switch (choice) {
            case 1: bookSeat(); break;
            case 2: cancelBooking(); break;
            case 3: showConfirmed(); break;
            case 4: showWaiting(); break;
            case 5: searchPassenger(); break;
            case 6: editPassenger(); break;
            case 7: exportCSV(); break;
            case 8: cout << "Exiting..." << endl; return 0;
            default: cout << RED << "Invalid choice." << RESET << endl;
        }
    }
}