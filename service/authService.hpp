#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include "../external/json.hpp"
#include "../entities/user.hpp"
#include "hashService.hpp"            // ADD THIS

using namespace std;
using json = nlohmann::json;

class AuthService {
private:
    const string filename = "users.json";

    vector<User> readUsers() {
    vector<User> users;
    ifstream file(filename);
    
    if (!file.is_open() || file.peek() == ifstream::traits_type::eof()) return users; // ADD peek() check

    json j;
    file >> j;
    file.close();

        for (const auto& item : j) {
            User u;
            u.userId     = item["userId"];
            u.name       = item["name"];
            u.aadharCard = item["aadharCard"];
            u.password   = item["password"]; // stored as hash
            users.push_back(u);
        }
        return users;
    }

    void saveUser(User user) {
    json j = json::array();
    ifstream file(filename);
    
    if (file.is_open() && file.peek() != ifstream::traits_type::eof()) { // ADD peek() check
        file >> j;
    }
    file.close();

    j.push_back({
        {"userId",     user.userId},
        {"name",       user.name},
        {"aadharCard", user.aadharCard},
        {"password",   user.password}
    });

    ofstream outFile(filename);
    outFile << j.dump(4);
    outFile.close();
}

public:
    bool signup(User user) {
        vector<User> users = readUsers();

        for (const auto& u : users) {
            if (u.userId == user.userId) {
                cout << "User ID already exists. Please login." << endl;
                return false;
            }
        }

        user.password = HashService::hash(user.password);  // HASH before saving
        saveUser(user);
        cout << "Signup successful! Welcome, " << user.name << endl;
        return true;
    }

    User login(string userId, string password) {
        vector<User> users = readUsers();
        string hashedInput = HashService::hash(password);  // HASH input before comparing

        for (const auto& u : users) {
            if (u.userId == userId && u.password == hashedInput) {
                cout << "Login successful! Welcome back, " << u.name << endl;
                return u;
            }
        }

        cout << "Invalid userId or password." << endl;
        return User{};
    }
};