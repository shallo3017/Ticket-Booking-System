#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>
#include "../external/json.hpp"
#include "../entities/user.hpp"
#include "../entities/train.hpp"

using namespace std;
using json = nlohmann::json;

struct Booking {
    string bookingId;
    string trainId;
    string trainName;
    string source;
    string destination;
    string userId;
    string userName;
    time_t bookedAt;
};

class TicketService {
private:
    const string filename = "db.json";  // CHANGED

    json readDb() {
        json db;
        ifstream file(filename);
        if (file.is_open() && file.peek() != ifstream::traits_type::eof()) {
            file >> db;
        }
        file.close();

        // Make sure bookings key always exists
        if (!db.contains("bookings")) {
            db["bookings"] = json::array();
        }
        return db;
    }

    void writeDb(json db) {
        ofstream outFile(filename);
        outFile << db.dump(4);
        outFile.close();
    }

public:
    void saveBooking(Booking booking) {
        json db = readDb();

        db["bookings"].push_back({
            {"bookingId",   booking.bookingId},
            {"trainId",     booking.trainId},
            {"trainName",   booking.trainName},
            {"source",      booking.source},
            {"destination", booking.destination},
            {"userId",      booking.userId},
            {"userName",    booking.userName},
            {"bookedAt",    booking.bookedAt}
        });

        writeDb(db);
    }

    vector<Booking> getBookingsForUser(string userId) {
        vector<Booking> bookings;
        json db = readDb();

        for (const auto& item : db["bookings"]) {
            if (item["userId"] == userId) {
                Booking b;
                b.bookingId   = item["bookingId"];
                b.trainId     = item["trainId"];
                b.trainName   = item["trainName"];
                b.source      = item["source"];
                b.destination = item["destination"];
                b.userId      = item["userId"];
                b.userName    = item["userName"];
                b.bookedAt    = item["bookedAt"];
                bookings.push_back(b);
            }
        }
        return bookings;
    }

    void printTickets(string userId) {
        vector<Booking> bookings = getBookingsForUser(userId);

        if (bookings.empty()) {
            cout << "\nNo bookings found for your account." << endl;
            return;
        }

        cout << "\n======= Your Tickets =======" << endl;
        for (const auto& b : bookings) {
            char timeStr[20];
            strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M", localtime(&b.bookedAt));

            cout << "----------------------------"   << endl;
            cout << "Booking ID:  " << b.bookingId   << endl;
            cout << "Train ID:    " << b.trainId     << endl;
            cout << "Train:       " << b.trainName   << endl;
            cout << "From:        " << b.source      << endl;
            cout << "To:          " << b.destination << endl;
            cout << "Passenger:   " << b.userName    << endl;
            cout << "Booked At:   " << timeStr       << endl;
        }
        cout << "============================\n" << endl;
    }

    string generateBookingId(string userId, string trainId) {
        return "BK-" + userId + "-" + trainId + "-" + to_string(time(nullptr));
    }
};