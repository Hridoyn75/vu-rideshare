#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

const int MAX_LOC = 50;
const int VU_ID = 14;
const int FARE_PER_KM = 5;
const int MINS_PER_KM = 3;
const int TIME_WINDOW = 30;
const double MAX_DETOUR = 4.0;

struct Location {
    int id;
    string name;
};

struct BikeTrip {
    int id;
    string bikerName;
    string phone;
    string bikeModel;
    int startId;
    int destId;
    string departTime;
    bool available;
};

struct RideBooking {
    int id;
    int tripId;
    string riderName;
    int pickupId;
    int dropoffId;
    string wantedTime;
    double distKm;
    int fareBdt;
    string status;
};

vector<Location> locations;
vector<pair<int, double>> graph[MAX_LOC];
vector<BikeTrip> trips;
vector<RideBooking> bookings;

bool isValidLocation(int) { return false; }
string getLocationName(int) { return "Unknown"; }
void addRoad(int, int, double) {}
void showLocations() {}

double dijkstra(int, int, vector<int>&) { return -1.0; }
bool isOnRoute(vector<int>, int, int) { return false; }
void printRoute(vector<int>, double) {}

int readInt(string) { return 0; }
string readText(string) { return ""; }
int toMinutes(string) { return -1; }
string toTimeStr(int) { return "00:00"; }
void iHaveABike() {}

void iNeedARide() {}

void viewTrips() {}
void viewBookings() {}
void loadData() {}

int main() {
    loadData();

    while (true) {
        cout << "\n===================================================\n";
        cout << "                    VU RIDESHARE\n";
        cout << "                 Varendra University\n";
        cout << "===================================================\n";
        cout << "1. I Have a Bike\n";
        cout << "2. I Need a Ride\n";
        cout << "3. View Trips & Bookings\n";
        cout << "0. Exit\n";
        cout << "---------------------------------------------------\n";

        int choice = readInt("Enter your choice: ");

        if (choice == 0) {
            cout << "Goodbye!\n";
            break;
        } else if (choice == 1) {
            iHaveABike();
        } else if (choice == 2) {
            iNeedARide();
        } else if (choice == 3) {
            while (true) {
                cout << "\n--- VIEW TRIPS & BOOKINGS ---\n";
                cout << "1. View Posted Bike Trips\n";
                cout << "2. View Ride Bookings\n";
                cout << "0. Back\n";
                int sub = readInt("Enter choice: ");
                if (sub == 0) break;
                if (sub == 1) viewTrips();
                else if (sub == 2) viewBookings();
                else cout << "Invalid choice.\n";
            }
        } else {
            cout << "Invalid choice. Enter 0-3.\n";
        }
    }

    return 0;
}
