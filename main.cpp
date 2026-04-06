#include <iostream>
#include "entities/vehicle.hpp"
#include "entities/user.hpp"
#include "service/bookingService.hpp"
#include "service/authService.hpp"
#include "service/trainService.hpp"
#include "service/ticketService.hpp"    // ADDED

using namespace std;

int main() {
    AuthService authService;
    TrainService trainService;
    TicketService ticketService;        // ADDED
    User loggedInUser;
    bool isAuthenticated = false;

    // --- Auth Menu ---
    while (!isAuthenticated) {
        cout << "\n=== Ticket Booking System ===" << endl;
        cout << "1. Signup"                       << endl;
        cout << "2. Login"                        << endl;
        cout << "3. Exit"                         << endl;
        cout << "Enter option: ";
        int authOption;
        cin >> authOption;

        if (authOption == 1) {
            User newUser;
            cout << "Enter User ID: ";     cin >> newUser.userId;
            cout << "Enter Name: ";        cin >> newUser.name;
            cout << "Enter Aadhar Card: "; cin >> newUser.aadharCard;
            cout << "Enter Password: ";    cin >> newUser.password;
            authService.signup(newUser);

        } else if (authOption == 2) {
            string userId, password;
            cout << "Enter User ID: ";  cin >> userId;
            cout << "Enter Password: "; cin >> password;

            loggedInUser = authService.login(userId, password);
            if (!loggedInUser.userId.empty()) {
                isAuthenticated = true;
            }

        } else if (authOption == 3) {
            cout << "Goodbye!" << endl;
            return 0;

        } else {
            cout << "Invalid option." << endl;
        }
    }

    // --- Main Menu ---
    bool running = true;
    while (running) {
        cout << "\n=== Welcome, " << loggedInUser.name << " ===" << endl;
        cout << "1. View Available Trains"                       << endl;
        cout << "2. Book a Train"                                << endl;
        cout << "3. My Tickets"                                  << endl; // ADDED
        cout << "4. Logout"                                      << endl; // CHANGED
        cout << "Enter option: ";
        int option;
        cin >> option;

        switch (option) {
            case 1: {
                trainService.printAllTrains();
                break;
            }
            case 2: {
                trainService.printAllTrains();

                string trainId, trainName, source, destination;
                cout << "Enter Train ID to book: "; cin >> trainId;
                cout << "Enter Train Name: ";       cin >> trainName;
                cout << "Enter Source: ";           cin >> source;
                cout << "Enter Destination: ";      cin >> destination;

                BookingService<Train> bookingService;
                bookingService.book(trainId, loggedInUser, trainName, source, destination);

                // Save to db.json
                Booking booking;
                booking.bookingId   = ticketService.generateBookingId(loggedInUser.userId, trainId);
                booking.trainId     = trainId;
                booking.trainName   = trainName;
                booking.source      = source;
                booking.destination = destination;
                booking.userId      = loggedInUser.userId;
                booking.userName    = loggedInUser.name;
                booking.bookedAt    = time(nullptr);
                ticketService.saveBooking(booking);

                cout << "\nTrain booked successfully!" << endl;
                cout << "Booking ID: " << booking.bookingId << endl;
                break;
            }
            case 3: {
                ticketService.printTickets(loggedInUser.userId); // ADDED
                break;
            }
            case 4: {
                cout << "Logged out. Goodbye, " << loggedInUser.name << "!" << endl;
                loggedInUser = User{};
                isAuthenticated = false;
                running = false;
                return main();
            }
            default:
                cout << "Invalid option." << endl;
        }
    }

    return 0;
}