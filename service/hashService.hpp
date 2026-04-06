#pragma once
#include <string>
using namespace std;

class HashService {
public:
    static string hash(const string& password) {
        unsigned long hashValue = 5381;

        for (char c : password) {
            hashValue = ((hashValue << 5) + hashValue) + c; // hash * 33 + c
        }

        return to_string(hashValue);
    }
};