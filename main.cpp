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

bool isValidLocation(int id) {
    for (int i = 0; i < (int)locations.size(); i++) {
        if (locations[i].id == id) {
            return true;
        }
    }
    return false;
}

string getLocationName(int id) {
    for (int i = 0; i < (int)locations.size(); i++) {
        if (locations[i].id == id) {
            return locations[i].name;
        }
    }
    return "Unknown";
}

void addRoad(int u, int v, double dist) {
    graph[u].push_back(make_pair(v, dist));
    graph[v].push_back(make_pair(u, dist));
}

void showLocations() {
    cout << "\n---------------------------------------------\n";
    cout << left << setw(6) << "ID" << "Rajshahi Location\n";
    cout << "---------------------------------------------\n";
    for (int i = 0; i < (int)locations.size(); i++) {
        cout << left << setw(6) << locations[i].id << locations[i].name << "\n";
    }
    cout << "---------------------------------------------\n";
}

double dijkstra(int src, int dest, vector<int>& path) {
    path.clear();
    double dist[MAX_LOC];
    int parent[MAX_LOC];

    for (int i = 0; i < MAX_LOC; i++) {
        dist[i] = 1e9;
        parent[i] = -1;
    }

    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;
    dist[src] = 0.0;
    pq.push(make_pair(0.0, src));

    while (!pq.empty()) {
        double d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;
        if (u == dest) break;

        for (int i = 0; i < (int)graph[u].size(); i++) {
            int v = graph[u][i].first;
            double w = graph[u][i].second;

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push(make_pair(dist[v], v));
            }
        }
    }

    if (dist[dest] >= 1e9) return -1.0;

    int curr = dest;
    while (curr != -1) {
        path.push_back(curr);
        curr = parent[curr];
    }
    reverse(path.begin(), path.end());
    return dist[dest];
}

bool isOnRoute(vector<int> bikerPath, int pickup, int dropoff) {
    int pIndex = -1;
    int dIndex = -1;

    for (int i = 0; i < (int)bikerPath.size(); i++) {
        if (bikerPath[i] == pickup && pIndex == -1) pIndex = i;
        if (bikerPath[i] == dropoff) dIndex = i;
    }
    return (pIndex != -1 && dIndex != -1 && pIndex < dIndex);
}

void printRoute(vector<int> path, double dist) {
    for (int i = 0; i < (int)path.size(); i++) {
        cout << getLocationName(path[i]);
        if (i + 1 < (int)path.size()) cout << " -> ";
    }
    cout << " (" << fixed << setprecision(1) << dist << " km)";
}

int readInt(string prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            cin.ignore(1000, '\n');
            return x;
        }
        cout << "Invalid number. Try again.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

string readText(string prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

int toMinutes(string t) {
    if (t.size() != 5 || t[2] != ':') return -1;
    int hh = stoi(t.substr(0, 2));
    int mm = stoi(t.substr(3, 2));
    if (hh < 0 || hh > 23 || mm < 0 || mm > 59) return -1;
    return hh * 60 + mm;
}

string toTimeStr(int mins) {
    mins = mins % (24 * 60);
    int hh = mins / 60;
    int mm = mins % 60;
    string h = (hh < 10 ? "0" : "") + to_string(hh);
    string m = (mm < 10 ? "0" : "") + to_string(mm);
    return h + ":" + m;
}

void iHaveABike() {
    cout << "\n--- I HAVE A BIKE ---\n";
    string name = readText("Enter Your Name: ");
    string phone = readText("Enter Phone Number: ");
    string bike = readText("Enter Bike Model: ");

    cout << "\nDirection:\n";
    cout << "1. Going TO Varendra University\n";
    cout << "2. Leaving FROM Varendra University\n";
    int dir = readInt("Choose (1 or 2): ");

    showLocations();
    int startId, destId;
    if (dir == 1) {
        startId = readInt("Enter Starting Location ID (not 14): ");
        destId = VU_ID;
    } else if (dir == 2) {
        startId = VU_ID;
        destId = readInt("Enter Destination Location ID (not 14): ");
    } else {
        cout << "Invalid choice.\n";
        return;
    }

    if (!isValidLocation(startId) || !isValidLocation(destId) || startId == destId) {
        cout << "Invalid location.\n";
        return;
    }

    string time = readText("Enter Departure Time (HH:MM, e.g. 08:30): ");
    int departMin = toMinutes(time);
    if (departMin == -1) {
        cout << "Invalid time format.\n";
        return;
    }

    vector<int> path;
    double dist = dijkstra(startId, destId, path);
    if (dist < 0) {
        cout << "No route found.\n";
        return;
    }

    BikeTrip t;
    t.id = trips.size() + 1;
    t.bikerName = name;
    t.phone = phone;
    t.bikeModel = bike;
    t.startId = startId;
    t.destId = destId;
    t.departTime = time;
    t.available = true;
    trips.push_back(t);

    int mins = (int)round(dist * MINS_PER_KM);
    cout << "\nBike Trip #" << t.id << " posted!\n";
    cout << "Route: ";
    printRoute(path, dist);
    cout << "\nLeaves: " << time << " | Est. Arrival: " << toTimeStr(departMin + mins)
         << " (" << mins << " mins)\n";
}

void iNeedARide() {
    cout << "\n--- I NEED A RIDE ---\n";
    string riderName = readText("Enter Your Name: ");

    showLocations();
    int pickup = readInt("Enter Pickup Location ID: ");
    int dropoff = readInt("Enter Destination Location ID: ");
    if (!isValidLocation(pickup) || !isValidLocation(dropoff) || pickup == dropoff) {
        cout << "Invalid location.\n";
        return;
    }

    string wantedTime = readText("Enter Preferred Time (HH:MM, e.g. 08:50): ");
    int riderMin = toMinutes(wantedTime);
    if (riderMin == -1) {
        cout << "Invalid time format.\n";
        return;
    }

    vector<int> riderPath;
    double riderDist = dijkstra(pickup, dropoff, riderPath);
    if (riderDist < 0) {
        cout << "No route found.\n";
        return;
    }

    int fare = (int)round(riderDist * FARE_PER_KM);
    int rideMins = (int)round(riderDist * MINS_PER_KM);

    cout << "\nYour Trip: ";
    printRoute(riderPath, riderDist);
    cout << "\nEstimated Fare: " << fare << " BDT | Est. Ride Time: " << rideMins << " mins\n";
    cout << "--------------------------------------------------------------------------\n";

    vector<int> matchedIds;
    for (int i = 0; i < (int)trips.size(); i++) {
        if (!trips[i].available) continue;

        int bikerMin = toMinutes(trips[i].departTime);
        if (bikerMin == -1 || abs(bikerMin - riderMin) > TIME_WINDOW) continue;

        vector<int> bikerPath;
        double bikerDist = dijkstra(trips[i].startId, trips[i].destId, bikerPath);

        vector<int> p1;
        double distToPickup = (trips[i].startId == pickup) ? 0.0 : dijkstra(trips[i].startId, pickup, p1);
        if (distToPickup < 0) continue;

        bool direct = isOnRoute(bikerPath, pickup, dropoff);
        double detour = 0.0;
        if (!direct) {
            vector<int> p2;
            double d2 = dijkstra(dropoff, trips[i].destId, p2);
            if (d2 < 0) continue;
            detour = (distToPickup + riderDist + d2) - bikerDist;
            if (detour > MAX_DETOUR) continue;
        }

        matchedIds.push_back(trips[i].id);
        int pickupMin = bikerMin + (int)round(distToPickup * MINS_PER_KM);
        int arrivalMin = pickupMin + rideMins;

        cout << "Trip #" << trips[i].id << " | " << trips[i].bikerName << " (" << trips[i].bikeModel << ")\n";
        cout << "  Phone: " << trips[i].phone << " | Fare: " << fare << " BDT\n";
        cout << "  Est. Pickup: " << toTimeStr(pickupMin) << " | Est. Arrival: " << toTimeStr(arrivalMin) << "\n";
        cout << "  Match: " << (direct ? "[ON ROUTE - 0.0 km detour]" : "[Small Detour]") << "\n";
        cout << "  Biker Route: ";
        printRoute(bikerPath, bikerDist);
        cout << "\n";
    }
    cout << "--------------------------------------------------------------------------\n";

    if (matchedIds.empty()) {
        cout << "No matching bikers found around " << wantedTime << ".\n";
        return;
    }

    int pickId = readInt("Enter Trip ID to book (0 to cancel): ");
    if (pickId == 0) return;

    for (int i = 0; i < (int)trips.size(); i++) {
        if (trips[i].id == pickId && trips[i].available) {
            RideBooking b;
            b.id = bookings.size() + 1;
            b.tripId = pickId;
            b.riderName = riderName;
            b.pickupId = pickup;
            b.dropoffId = dropoff;
            b.wantedTime = wantedTime;
            b.distKm = riderDist;
            b.fareBdt = fare;
            b.status = "Confirmed";
            bookings.push_back(b);

            trips[i].available = false;
            cout << "Booked with " << trips[i].bikerName << "! Fare: " << fare << " BDT.\n";
            return;
        }
    }
    cout << "Invalid Trip ID.\n";
}

void viewTrips() {
    cout << "\n---------------------------------------------------------------------------------------------\n";
    cout << left << setw(4) << "ID" << setw(16) << "Biker" << setw(16) << "Bike"
         << setw(22) << "From" << setw(22) << "To" << setw(7) << "Time" << "Seat\n";
    cout << "---------------------------------------------------------------------------------------------\n";
    for (int i = 0; i < (int)trips.size(); i++) {
        cout << left << setw(4) << trips[i].id
             << setw(16) << trips[i].bikerName.substr(0, 14)
             << setw(16) << trips[i].bikeModel.substr(0, 14)
             << setw(22) << getLocationName(trips[i].startId).substr(0, 20)
             << setw(22) << getLocationName(trips[i].destId).substr(0, 20)
             << setw(7) << trips[i].departTime
             << (trips[i].available ? "Available" : "Booked") << "\n";
    }
}

void viewBookings() {
    cout << "\n---------------------------------------------------------------------------------------------\n";
    cout << left << setw(4) << "ID" << setw(14) << "Passenger" << setw(16) << "Pickup"
         << setw(22) << "Drop-off" << setw(7) << "Time" << setw(8) << "Fare" << "Status\n";
    cout << "---------------------------------------------------------------------------------------------\n";
    for (int i = 0; i < (int)bookings.size(); i++) {
        cout << left << setw(4) << bookings[i].id
             << setw(14) << bookings[i].riderName.substr(0, 12)
             << setw(16) << getLocationName(bookings[i].pickupId).substr(0, 14)
             << setw(22) << getLocationName(bookings[i].dropoffId).substr(0, 20)
             << setw(7) << bookings[i].wantedTime
             << setw(8) << (to_string(bookings[i].fareBdt) + "Tk")
             << bookings[i].status << "\n";
    }
}

void loadData() {
    locations = {
        {1, "Court Station"}, {2, "C&B More"}, {3, "Laxmipur"}, {4, "Bornali"},
        {5, "Saheb Bazar"}, {6, "Railgate"}, {7, "Railway Station"}, {8, "Bhadra"},
        {9, "Talaimari"}, {10, "Kazla"}, {11, "Meherchondi"}, {12, "Aam Chottor"},
        {13, "Biman Chottor"}, {14, "Varendra University"}
    };

    struct Road { int u, v; double dist; };
    Road roads[] = {
        {1, 2, 1.8}, {1, 3, 2.2}, {2, 3, 1.2}, {2, 5, 2.2}, {3, 4, 1.6},
        {3, 5, 3.2}, {4, 6, 1.3}, {5, 6, 2.2}, {5, 9, 4.0}, {6, 7, 1.5},
        {6, 12, 3.8}, {7, 8, 2.0}, {8, 9, 1.8}, {8, 11, 2.8}, {8, 12, 3.8},
        {8, 14, 4.2}, {9, 10, 1.2}, {10, 11, 1.8}, {11, 14, 2.5}, {12, 13, 2.8},
        {13, 14, 5.2}
    };
    for (int i = 0; i < (int)(sizeof(roads) / sizeof(roads[0])); i++) {
        addRoad(roads[i].u, roads[i].v, roads[i].dist);
    }

    trips = {
        {1, "Rafiq Hasan", "01711-110001", "Yamaha FZ", 1, 14, "08:30", true},
        {2, "Tanvir Ahmed", "01711-110002", "Pulsar 150", 5, 14, "08:45", true},
        {3, "Naimur Rahman", "01711-110003", "Suzuki Gixxer", 12, 14, "09:00", true},
        {4, "Sajib Mia", "01711-110004", "Honda Hornet", 14, 5, "14:00", true},
        {5, "Nahid", "01790789674", "Yamha fz s", 1, 14, "10:30", false}
    };

    bookings = {
        {1, 4, "Mehedi", 14, 10, "14:00", 4.3, 22, "Completed"},
        {2, 5, "hridoy", 8, 14, "11:00", 4.2, 21, "Confirmed"}
    };
}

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
