#include "fileIO.hpp"

// ─── Helper to read db.json safely ───────────────────────────────────────────
static json readDb(const string& filename) {
    json db;
    ifstream file(filename);
    if (file.is_open() && file.peek() != ifstream::traits_type::eof()) {
        file >> db;
    }
    file.close();

    // Ensure all keys exist
    if (!db.contains("vehicles")) db["vehicles"] = json::array();
    if (!db.contains("bookings")) db["bookings"] = json::array();

    return db;
}

// ─── Helper to write db.json ──────────────────────────────────────────────────
static void writeDb(const string& filename, json db) {
    ofstream outFile(filename);
    outFile << db.dump(4);
    outFile.close();
}

// ─── Vehicle: saveToFile ──────────────────────────────────────────────────────
template <>
void FileIO<Vehicle>::saveToFile(Vehicle entity) {
    json db = readDb(filename);

    json seatsJson = json::array();
    for (const auto& row : entity.seats) {
        json rowJson = json::array();
        for (const auto& user : row) {
            rowJson.push_back({
                {"userId",     user.userId},
                {"name",       user.name},
                {"aadharCard", user.aadharCard}
            });
        }
        seatsJson.push_back(rowJson);
    }

    db["vehicles"].push_back({
        {"vehicleId",   entity.vehicleId},
        {"name",        entity.name},
        {"source",      entity.source},
        {"destination", entity.destination},
        {"time",        entity.time},
        {"seats",       seatsJson}
    });

    writeDb(filename, db);
}

// ─── Vehicle: readFromFile ────────────────────────────────────────────────────
template <>
vector<Vehicle> FileIO<Vehicle>::readFromFile() {
    vector<Vehicle> entities;
    json db = readDb(filename);

    for (const auto& item : db["vehicles"]) {
        Vehicle entity;
        entity.vehicleId   = item["vehicleId"];
        entity.name        = item["name"];
        entity.source      = item["source"];
        entity.destination = item["destination"];
        entity.time        = item["time"];

        entity.seats.clear();
        for (const auto& rowJson : item["seats"]) {
            vector<User> row;
            for (const auto& userJson : rowJson) {
                User user;
                user.userId     = userJson["userId"];
                user.name       = userJson["name"];
                user.aadharCard = userJson["aadharCard"];
                row.push_back(user);
            }
            entity.seats.push_back(row);
        }

        entities.push_back(entity);
    }

    return entities;
}

// ─── Train: saveToFile ────────────────────────────────────────────────────────
template <>
void FileIO<Train>::saveToFile(Train entity) {
    json db = readDb(filename);

    json seatsJson = json::array();
    for (const auto& row : entity.seats) {
        json rowJson = json::array();
        for (const auto& user : row) {
            rowJson.push_back({
                {"userId",     user.userId},
                {"name",       user.name},
                {"aadharCard", user.aadharCard}
            });
        }
        seatsJson.push_back(rowJson);
    }

    db["trains"].push_back({
        {"trainId",     entity.trainId},
        {"name",        entity.name},
        {"source",      entity.source},
        {"destination", entity.destination},
        {"time",        entity.time},
        {"seats",       seatsJson}
    });

    writeDb(filename, db);
}

// ─── Train: readFromFile ──────────────────────────────────────────────────────
template <>
vector<Train> FileIO<Train>::readFromFile() {
    vector<Train> entities;
    json db = readDb(filename);

    if (!db.contains("trains")) return entities;

    for (const auto& item : db["trains"]) {
        Train entity;
        entity.trainId     = item["trainId"];
        entity.name        = item["name"];
        entity.source      = item["source"];
        entity.destination = item["destination"];
        entity.time        = item["time"];

        entity.seats.clear();
        for (const auto& rowJson : item["seats"]) {
            vector<User> row;
            for (const auto& userJson : rowJson) {
                User user;
                user.userId     = userJson["userId"];
                user.name       = userJson["name"];
                user.aadharCard = userJson["aadharCard"];
                row.push_back(user);
            }
            entity.seats.push_back(row);
        }

        entities.push_back(entity);
    }

    return entities;
}

// ─── Explicit instantiations ──────────────────────────────────────────────────
template class FileIO<Vehicle>;
template class FileIO<Train>;