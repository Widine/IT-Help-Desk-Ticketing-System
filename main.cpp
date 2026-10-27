
#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

// Ticket information
class Ticket {
public:
    int ticketID;
    string userName;
    string problem;
    string status;

    Ticket(int id, string name, string description,
           string ticketStatus = "New") {
        ticketID = id;
        userName = name;
        problem = description;
        status = ticketStatus;
    }

    void displayTicket() const {
        cout << "\n-----------------------------\n";
        cout << "Ticket ID: " << ticketID << endl;
        cout << "Name: " << userName << endl;
        cout << "Problem: " << problem << endl;
        cout << "Status: " << status << endl;
        cout << "-----------------------------\n";
    }
};

// Check if input is empty
bool isBlank(const string& text) {
    return text.find_first_not_of(" \t\r\n")
           == string::npos;
}

// Read a number
int readNumber(const string& message) {
    int number;

    cout << message;

    if (!(cin >> number)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return number;
}

// FEATURE 1: Submit a ticket
void submitTicket(vector<Ticket>& tickets) {
    string name, problem;

    cout << "\n===== SUBMIT A TICKET =====\n";

    cout << "Enter your name: ";
    getline(cin, name);

    if (isBlank(name)) {
        cout << "Error: Name cannot be empty.\n";
        return;
    }

    cout << "Describe your technology problem: ";
    getline(cin, problem);

    if (isBlank(problem)) {
        cout << "Error: Problem cannot be empty.\n";
        return;
    }

    int newID = 1;

    for (const Ticket& ticket : tickets) {
        if (ticket.ticketID >= newID) {
            newID = ticket.ticketID + 1;
        }
    }

    tickets.emplace_back(newID, name, problem);

    cout << "\nTicket Submitted Successfully!\n";
    tickets.back().displayTicket();

    cout << "Remember your Ticket ID: "
         << newID << endl;
}

// FEATURE 2: View all tickets
void viewTickets(const vector<Ticket>& tickets) {
    cout << "\n===== ALL SUPPORT TICKETS =====\n";

    if (tickets.empty()) {
        cout << "No tickets available.\n";
        return;
    }

    cout << "Total Tickets: " << tickets.size() << endl;

    for (const Ticket& ticket : tickets) {
        ticket.displayTicket();
    }

    cout << "\nEnd of ticket list.\n";
}

// FEATURE 3: Search for a ticket
void searchTicket(const vector<Ticket>& tickets) {
    cout << "\n===== SEARCH FOR A TICKET =====\n";

    int id = readNumber("Enter Ticket ID: ");

    for (const Ticket& ticket : tickets) {
        if (ticket.ticketID == id) {
            cout << "\nTicket Found!\n";
            ticket.displayTicket();
            return;
        }
    }

    cout << "Ticket not found.\n";
    cout << "Use Option 2 to see available IDs.\n";
}

// FEATURE 4: Update ticket status
void updateTicketStatus(vector<Ticket>& tickets) {
    cout << "\n===== UPDATE TICKET STATUS =====\n";

    // Show tickets before asking for an ID
    viewTickets(tickets);

    if (tickets.empty()) {
        cout << "Please submit a ticket first.\n";
        return;
    }

    int id = readNumber(
        "\nEnter the Ticket ID you want to update: "
    );

    for (Ticket& ticket : tickets) {
        if (ticket.ticketID == id) {

            cout << "\nSelected Ticket:\n";
            ticket.displayTicket();

            cout << "\nChoose a new status:\n";
            cout << "1. New - Waiting for help\n";
            cout << "2. In Progress - Being worked on\n";
            cout << "3. Resolved - Problem fixed\n";

            int choice = readNumber(
                "Enter your choice (1-3): "
            );

            if (choice == 1) {
                ticket.status = "New";
            }
            else if (choice == 2) {
                ticket.status = "In Progress";
            }
            else if (choice == 3) {
                ticket.status = "Resolved";
            }
            else {
                cout << "Invalid status choice.\n";
                return;
            }

            cout << "\nStatus Updated Successfully!\n";
            ticket.displayTicket();
            return;
        }
    }

    cout << "\nTicket ID not found.\n";
    cout << "Check the ticket list and try again.\n";
}

// MAIN PROGRAM
int main() {

    // Five sample tickets for demonstration
    vector<Ticket> tickets = {
        Ticket(1, "Sarah Johnson",
               "Computer will not turn on", "New"),

        Ticket(2, "Michael Brown",
               "Cannot connect to Wi-Fi", "In Progress"),

        Ticket(3, "Emily Davis",
               "Printer is not working", "Resolved"),

        Ticket(4, "James Wilson",
               "Forgot computer password", "New"),

        Ticket(5, "Ashley Smith",
               "Email account is not opening", "New")
    };

    int choice;

    cout << "Welcome to the IT Help Desk!\n";
    cout << "5 sample tickets are available.\n";

    do {
        cout << "\n===================================\n";
        cout << "    IT HELP DESK TICKETING SYSTEM\n";
        cout << "===================================\n";

        cout << "1. Submit a Ticket\n";
        cout << "2. View All Tickets\n";
        cout << "3. Search for a Ticket\n";
        cout << "4. Update Ticket Status (Admin)\n";
        cout << "5. Exit\n";

        choice = readNumber(
            "\nChoose an option (1-5): "
        );

        switch (choice) {
            case 1:
                submitTicket(tickets);
                break;

            case 2:
                viewTickets(tickets);
                break;

            case 3:
                searchTicket(tickets);
                break;

            case 4:
                updateTicketStatus(tickets);
                break;

            case 5:
                cout << "\nThank you for using the "
                     << "IT Help Desk!\n";
                break;

            default:
                cout << "\nInvalid choice. "
                     << "Please enter 1-5.\n";
        }

    } while (choice != 5);

    return 0;
}
