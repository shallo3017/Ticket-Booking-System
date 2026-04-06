#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>
#include "../external/json.hpp"
#include "../entities/train.hpp"

using namespace std;
using json = nlohmann::json;

class TrainService {
private:
    const string filename = "trains.json";

public:
    vector<Train> getAllTrains() {
        vector<Train> trains;
        ifstream file(filename);

        if (!file.is_open() || file.peek() == ifstream::traits_type::eof()) {
            cout << "No trains available." << endl;
            return trains;
        }

        json j;
        file >> j;
        file.close();

        for (const auto& item : j) {
            Train t;
            t.trainId     = item["trainId"];
            t.name        = item["name"];
            t.source      = item["source"];
            t.destination = item["destination"];
            t.time        = item["time"];

            for (const auto& rowJson : item["seats"]) {
                vector<User> row;
                for (const auto& userJson : rowJson) {
                    User u;
                    u.userId     = userJson["userId"];
                    u.name       = userJson["name"];
                    u.aadharCard = userJson["aadharCard"];
                    row.push_back(u);
                }
                t.seats.push_back(row);
            }

            trains.push_back(t);
        }

        return trains;
    }

    void printAllTrains() {
        vector<Train> trains = getAllTrains();
        if (trains.empty()) return;

        cout << "\n====== Available Trains ======" << endl;
        for (const auto& t : trains) {
            // Format time
            char timeStr[20];
            strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M", localtime(&t.time));

            // Count available seats
            int availableSeats = 0;
            for (const auto& row : t.seats) {
                for (const auto& u : row) {
                    if (u.userId.empty()) availableSeats++;
                }
            }

            cout << "----------------------------" << endl;
            cout << "ID:          " << t.trainId       << endl;
            cout << "Name:        " << t.name          << endl;
            cout << "From:        " << t.source        << endl;
            cout << "To:          " << t.destination   << endl;
            cout << "Time:        " << timeStr         << endl;
            cout << "Seats Avail: " << availableSeats  << endl;
        }
        cout << "============================\n" << endl;
    }
};