
#include "main.h"
#include <fstream>
#include <limits>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

// Fungsi menambahkan laporan barang hilang
void addLostItem() {
    LostItem item;

    // Membaca database JSON
    ifstream inputFile("lost_items.json");
    json data = json::array();

    if (inputFile.is_open()) {
        inputFile >> data;
        inputFile.close();
    }

    // Membuat ID laporan
    item.id = "L" + to_string(data.size() + 1) "F";

    // Memasukkan data laporan
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n=== LAPORAN BARANG HILANG ===" << endl;

    cout << "Nama Barang: ";
    getline(cin, item.name);
    
    cout << "Deskripsi barang: ";
    getline(cin, item.description);

    cout << "Gambar barang (path): ";
    getline(cin, item.image);

    cout << "Clue / petunjuk: ";
    getline(cin, item.clue);

    cout << "Nama pemilik: ";
    getline(cin, item.owner_name);

    // Mengubah data menjadi format JSON
    json newItem = {
        {"id", item.id},
        {"name", item.name},
        {"description", item.description},
        {"image", item.image},
        {"clue", item.clue},
        {"owner_name", item.owner_name}
    };

    // Menambahkan data ke database
    data.push_back(newItem);

    // Menyimpan database
    ofstream outputFile("lost_items.json");

    if (outputFile.is_open()) {
        outputFile << data.dump(4);
        outputFile.close();

        cout << "\nLaporan berhasil disimpan!" << endl;
        cout << "ID Laporan: " << item.id << endl;
    } else {
        cout << "\nGagal menyimpan laporan!" << endl;
    }
}
