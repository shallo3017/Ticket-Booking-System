#pragma once
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Vehicle;

struct User {
    string userId;
    string name;
    string aadharCard;
    string password;           // ADD THIS
    vector<Vehicle*> vehicleIds;
};