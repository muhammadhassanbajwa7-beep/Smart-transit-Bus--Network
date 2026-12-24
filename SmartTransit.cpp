#include <iostream>
#include <string>
#include <cctype>
#include <fstream>
#include <cstdlib>
using namespace std;

// ============================================================================
// HELPER FUNCTIONS
// ============================================================================

string toLower(string s) 
{
    for (int i = 0; i < (int)s.length(); i++)
        s[i] = tolower(s[i]);
    return s;
}

void printLine(char ch = '=', int n = 60) {
    for (int i = 0; i < n; i++) cout << ch;
    cout << endl;
}

void printBox(string title) {
    int n = 60;
    printLine('=', n);
    int pad = (n - 2 - (int)title.length()) / 2;
    if (pad < 0) pad = 0;
    int rightPad = n - 2 - pad - (int)title.length();
    if (rightPad < 0) rightPad = 0;
    cout << "|" << string(pad, ' ') << title << string(rightPad, ' ') << "|" << endl;
    printLine('=', n);
}

// ============================================================================
// CLASS 1: Stop  --  one bus stop (name + whether it is an interchange)
// ============================================================================
class Stop 
{
public:
    string name;
    bool isInterchange;

    Stop(string n, bool inter = false) {
        name = n;
        isInterchange = inter;
    }

    void display(int num) const {
        if (isInterchange)
            cout << "  [*] " << num << ". " << name << "  <<INTERCHANGE>>" << endl;
        else
            cout << "   o  " << num << ". " << name << endl;
    }
};

// ============================================================================
// CLASS 2: BusRoute  --  one route that holds up to 25 stops
// ============================================================================
class BusRoute {
public:
    string code;        // e.g. "HM-101"
    string name;        // e.g. "Central Backbone"
    string hubStop;     // the stop where this route meets the central hub
    Stop*  stops[25];
    int    stopCount;

    BusRoute(string c, string n, string hub = "") {
        code      = c;
        name      = n;
        hubStop   = hub;
        stopCount = 0;
    }

    ~BusRoute() {
        for (int i = 0; i < stopCount; i++)
            delete stops[i];
    }

    void addStop(string stopName, bool inter = false) {
        if (stopCount < 25)
            stops[stopCount++] = new Stop(stopName, inter);
    }

    // Returns the index of a stop by name, or -1 if not found
    int findStop(string stopName) const {
        for (int i = 0; i < stopCount; i++)
            if (toLower(stops[i]->name) == toLower(stopName))
                return i;
        return -1;
    }

    bool hasStop(string stopName) const {
        return findStop(stopName) != -1;
    }

    // Prints every stop between two indexes and returns how many stops traveled
    int printPath(int from, int to) const {
        int step = (from <= to) ? 1 : -1;
        int count = 0;
        cout << "   >> ";
        for (int i = from; ; i += step) {
            cout << stops[i]->name;
            if (i == to) break;
            cout << " -> ";
            count++;
        }
        cout << "  (" << count << " stops)" << endl;
        return count;
    }

    void display() const {
        cout << "\n--- " << code << "  |  " << name << " ---" << endl;
        for (int i = 0; i < stopCount; i++)
            stops[i]->display(i + 1);
    }
};

// ============================================================================
// CLASS 3: User  --  username, password, and journey history
// ============================================================================
class User {
public:
    string username;
    string password;
    string history[25];  // up to 25 trips
    int    tripCount;

    User(string u, string p) {
        username  = u;
        password  = p;
        tripCount = 0;
    }

    bool login(string u, string p) const {
        return (username == u && password == p);
    }

    void saveTrip(string summary) {
        if (tripCount < 25)
            history[tripCount++] = summary;
    }

    void showHistory() const {
        printBox("JOURNEY HISTORY  |  " + username);
        if (tripCount == 0)
            cout << "  No trips yet." << endl;
        else
            for (int i = 0; i < tripCount; i++)
                cout << "  [" << (i + 1) << "] " << history[i] << endl;
        printLine('=', 60);
    }
};

// ============================================================================
// CLASS 4: TransitSystem  --  runs menus, manages routes, users, and tickets
// ============================================================================
class TransitSystem {
private:
    BusRoute* routes[5];
    User*     users[30];
    int       routeCount;
    int       userCount;
    int       ticketCounter;
    User*     currentUser;   // nullptr when nobody is logged in

    // ------------------------------------------------------------------
    // Save all registered users and their trip history to users_data.txt
    // ------------------------------------------------------------------
    void saveData() const {
        ofstream file("users_data.txt");
        if (!file.is_open()) return;

        file << userCount << endl;
        for (int i = 0; i < userCount; i++) {
            file << users[i]->username << endl;
            file << users[i]->password << endl;
            file << users[i]->tripCount << endl;
            for (int j = 0; j < users[i]->tripCount; j++) {
                file << users[i]->history[j] << endl;
            }
        }
        file.close();
    }

    // ------------------------------------------------------------------
    // Load previously saved users and their trip history on startup
    // ------------------------------------------------------------------
    void loadData() {
        ifstream file("users_data.txt");
        if (!file.is_open()) return;  // First run: no saved file yet

        int count = 0;
        if (!(file >> count)) return;
        file.ignore();  // Skip newline after count

        for (int i = 0; i < count && userCount < 30; i++) {
            string u, p;
            getline(file, u);
            getline(file, p);

            int trips = 0;
            if (!(file >> trips)) break;
            file.ignore();  // Skip newline after trips

            User* newUser = new User(u, p);
            for (int j = 0; j < trips && j < 25; j++) {
                string trip;
                getline(file, trip);
                newUser->saveTrip(trip);
            }
            users[userCount++] = newUser;
        }
        file.close();
    }

    // ------------------------------------------------------------------
    // Build all 5 routes with their stops
    // ------------------------------------------------------------------
    void setupRoutes() {
        routeCount = 5;

        // Route 0: HM-101 (Central Backbone - 22 stops)
        routes[0] = new BusRoute("HM-101", "Central Backbone");
        routes[0]->addStop("Riverside Station");
        routes[0]->addStop("Kensington Stop");
        routes[0]->addStop("Harbour View");
        routes[0]->addStop("Hospital Colony");
        routes[0]->addStop("Maple Street");
        routes[0]->addStop("Riverbank Park");
        routes[0]->addStop("Prime Tower");
        routes[0]->addStop("Temple Stop");
        routes[0]->addStop("Sky View");
        routes[0]->addStop("Unity Square");
        routes[0]->addStop("Independence Square", true);  // INTERCHANGE
        routes[0]->addStop("City Center");
        routes[0]->addStop("Downtown");
        routes[0]->addStop("Techno Park");
        routes[0]->addStop("University Stop");
        routes[0]->addStop("Festival Ground");
        routes[0]->addStop("Grand Mosque");
        routes[0]->addStop("Central Academy");
        routes[0]->addStop("Old Bazaar");
        routes[0]->addStop("Harmony Square");
        routes[0]->addStop("Baharmont Stop");
        routes[0]->addStop("Supermarket");

        // Route 1: HM-001 (North-West - 9 stops)
        routes[1] = new BusRoute("HM-001", "North-West Spoke", "Independence Square");
        routes[1]->addStop("Hilltop Terrace");
        routes[1]->addStop("Sunset View");
        routes[1]->addStop("Oakridge Plaza");
        routes[1]->addStop("Pines Avenue");
        routes[1]->addStop("Lakeside Colony");
        routes[1]->addStop("Pine Garden");
        routes[1]->addStop("Valley Square");
        routes[1]->addStop("Meadow Lane");
        routes[1]->addStop("Independence Square", true);

        // Route 2: HM-121 West (13 stops)
        routes[2] = new BusRoute("HM-121 West", "North to South-West", "Independence Square");
        routes[2]->addStop("Northern Heights");
        routes[2]->addStop("Airport Road");
        routes[2]->addStop("Aviation View");
        routes[2]->addStop("Pinecrest");
        routes[2]->addStop("Cedar Park");
        routes[2]->addStop("Independence Square", true);
        routes[2]->addStop("Garden Town");
        routes[2]->addStop("Parkway View");
        routes[2]->addStop("Forest Hills", true);       // 2nd interchange
        routes[2]->addStop("Hill View Stop");
        routes[2]->addStop("Lake View Point");
        routes[2]->addStop("Orchard Road");
        routes[2]->addStop("Sunshine Park");

        // Route 3: HM-121 East (12 stops)
        routes[3] = new BusRoute("HM-121 East", "North to South-East", "Independence Square");
        routes[3]->addStop("Northern Heights");
        routes[3]->addStop("Airport Road");
        routes[3]->addStop("Aviation View");
        routes[3]->addStop("Pinecrest");
        routes[3]->addStop("Cedar Park");
        routes[3]->addStop("Independence Square", true);
        routes[3]->addStop("Garden Town");
        routes[3]->addStop("Parkway View");
        routes[3]->addStop("Forest Hills", true);
        routes[3]->addStop("Lower Orchard");
        routes[3]->addStop("River Heights");
        routes[3]->addStop("Hill Side Plaza");

        // Route 4: HM-120 (South-East - 9 stops)
        routes[4] = new BusRoute("HM-120", "South-East Spoke", "Independence Square");
        routes[4]->addStop("Independence Square", true);
        routes[4]->addStop("Liberty Stop");
        routes[4]->addStop("Stadium Road");
        routes[4]->addStop("Mill Park");
        routes[4]->addStop("Civic Center");
        routes[4]->addStop("South Gate");
        routes[4]->addStop("Old Mill Stop");
        routes[4]->addStop("Southern Market");
        routes[4]->addStop("HM-120 Terminal");
    }

    // ------------------------------------------------------------------
    // Find the stop where two routes can transfer
    // ------------------------------------------------------------------
    string findTransferStop(BusRoute* r1, BusRoute* r2) const 
    {
        for (int i = 0; i < r1->stopCount; i++) {
            if (r2->hasStop(r1->stops[i]->name))
                return r1->stops[i]->name;
        }
        return "";
    }

    // ------------------------------------------------------------------
    // Let user pick a route from the list
    // ------------------------------------------------------------------
    BusRoute* pickRoute(string prompt) const 
    {
        cout << "\n--- " << prompt << " ---" << endl;
        for (int i = 0; i < routeCount; i++)
            cout << "  [" << (i + 1) << "] " << routes[i]->code << " - " << routes[i]->name << endl;
        cout << "  [0] Cancel" << endl;
        cout << "  Choice: ";

        string input; 
        getline(cin, input);
        if (input.length() == 1 && isdigit(input[0])) 
        {
            int n = input[0] - '0';
            if (n >= 1 && n <= routeCount) return routes[n - 1];
            if (n == 0) return nullptr;
        }
        cout << "  [!] Invalid." << endl;
        return nullptr;
    }

    // ------------------------------------------------------------------
    // Let user pick a stop from a route
    // ------------------------------------------------------------------
    int pickStop(BusRoute* route, string prompt) const 
    {
        cout << "\n--- " << prompt << " ---" << endl;
        route->display();
        cout << "  [0] Cancel\n  Enter stop number: ";

        string input; getline(cin, input);
        if (input == "0") return -1;

        bool isNum = !input.empty();
        for (int i = 0; i < (int)input.length(); i++)
            if (!isdigit(input[i])) { isNum = false; break; }

        if (isNum) {
            int n = stoi(input);
            if (n >= 1 && n <= route->stopCount) return n - 1;
        }

        int idx = route->findStop(input);
        if (idx != -1) return idx;

        cout << "  [!] Stop not found." << endl;
        return -1;
    }

    // ------------------------------------------------------------------
    // Print an official ticket with 50 Depon (D$) flat fare for all buses
    // ------------------------------------------------------------------
    void generateTicket(string ticketId, string fromStop, string fromCode,
                        string toStop, string toCode, string transfer, int totalStops) const
    {
        const int FLAT_FARE = 50;  // All buses cost 50 Depon (D$)

        cout << endl;
        printBox("OFFICIAL BUS TICKET  |  #" + ticketId);
        cout << "  Passenger : " << currentUser->username << endl;
        cout << "  From      : " << fromStop << " [" << fromCode << "]" << endl;
        cout << "  To        : " << toStop   << " [" << toCode   << "]" << endl;
        if (transfer.empty())
            cout << "  Route     : Direct (0 transfers)" << endl;
        else
            cout << "  Transfer  : Change at " << transfer << endl;
        cout << "  Stops     : " << totalStops << " stops" << endl;
        printLine('-', 60);
        cout << "  TOTAL FARE (All Buses): D$ " << FLAT_FARE << " Depon" << endl;
        printLine('=', 60);
    }

    // ------------------------------------------------------------------
    // Copy an image using ifstream and ofstream and open it
    // ------------------------------------------------------------------
    void copyAndOpenImage(const string& srcFile, const string& outFile, const string& label) const {
        ifstream src(srcFile, ios::binary);
        if (!src.is_open()) {
            cout << "  [!] " << label << " image (" << srcFile << ") not found in the program folder." << endl;
            return;
        }

        ofstream dst(outFile, ios::binary);
        if (!dst.is_open()) {
            cout << "  [!] Could not create " << label << " image file." << endl;
            src.close();
            return;
        }

        dst << src.rdbuf();
        src.close();
        dst.close();

        cout << "  [OK] " << label << " image saved as " << outFile << endl;
        string cmd = "start \"\" \"" + outFile + "\"";
        system(cmd.c_str());
    }

    void printTicketImage(string ticketId) const {
        copyAndOpenImage("ticket.jpg", "ticket_" + ticketId + ".jpg", "Ticket");
    }

    void openMapImage() const {
        copyAndOpenImage("map.jpg", "map_view.jpg", "Map");
    }

    // ------------------------------------------------------------------
    // MENU ACTIONS
    // ------------------------------------------------------------------
    void doRegister() {
        if (userCount >= 30) { cout << "  [!] User limit reached.\n"; return; }
        cout << "\n  Username: "; string u; getline(cin, u);
        if (u.empty() || u == "0") return;
        for (int i = 0; i < userCount; i++)
            if (toLower(users[i]->username) == toLower(u)) {
                cout << "  [!] Username already taken.\n"; return;
            }
        cout << "  Password: "; string p; getline(cin, p);
        if (p.empty()) { cout << "  [!] Password cannot be empty.\n"; return; }
        users[userCount++] = new User(u, p);
        saveData();  // Save registered user to users_data.txt immediately
        cout << "  [OK] Account created and saved! Please login.\n";
    }

    bool doLogin() {
        cout << "\n  Username: "; string u; getline(cin, u);
        if (u == "0") return false;
        cout << "  Password: "; string p; getline(cin, p);
        for (int i = 0; i < userCount; i++) {
            if (users[i]->login(u, p)) {
                currentUser = users[i];
                printLine('*', 60);
                cout << "  Welcome aboard, " << currentUser->username << "!" << endl;
                printLine('*', 60);
                return true;
            }
        }
        cout << "  [!] Wrong username or password.\n";
        return false;
    }

    void doLogout() {
        printBox("LOGGED OUT  |  " + currentUser->username);
        cout << "  Returning to Main Menu...\n";
        printLine('=', 60);
        currentUser = nullptr;
    }

    void showMap() {
        cout << endl;
        cout << "+============================================================================+" << endl;
        cout << "|                       HM BUS NETWORK MAP (53 STOPS)                        |" << endl;
        cout << "+============================================================================+" << endl;
        cout << "|  [HM-001] Hilltop Terrace                         Northern Heights [HM-121]|" << endl;
        cout << "|     +-> Sunset View -> Oakridge -> Pines -> Lakeside -> Pine Garden        |" << endl;
        cout << "|         -> Valley Sq -> Meadow Lane                      Airport Road      |" << endl;
        cout << "|                  \\                                   Aviation View         |" << endl;
        cout << "|                   \\                                  Pinecrest -> Cedar    |" << endl;
        cout << "|                    v                                       v               |" << endl;
        cout << "|  [HM-101] Riverside ... (( INDEPENDENCE SQUARE )) ... Supermarket         |" << endl;
        cout << "|                              /             \\                               |" << endl;
        cout << "|                       Garden Town       Liberty Stop                       |" << endl;
        cout << "|                       Parkway View      Stadium Road                       |" << endl;
        cout << "|                      [FOREST HILLS]     Mill Park -> Civic Center          |" << endl;
        cout << "|                       /        \\         South Gate -> Old Mill            |" << endl;
        cout << "|               Hill View Stop   Lower Orchard  Southern Market              |" << endl;
        cout << "|               Lake View Point  River Heights  [HM-120 Terminal]            |" << endl;
        cout << "|               Orchard Road     Hill Side Plaza                             |" << endl;
        cout << "|              [Sunshine Park]                                               |" << endl;
        cout << "+============================================================================+" << endl;
        cout << "| (( )) = Central Hub    [ ] = Terminal/Branch    * = Interchange            |" << endl;
        cout << "+============================================================================+" << endl;

        cout << "\n  Do you want a full map? (y/n): ";
        string ans; getline(cin, ans);
        if (!ans.empty() && (ans[0] == 'y' || ans[0] == 'Y')) {
            openMapImage();
        }
    }

    void planJourney() {
        while (true) {
            printBox("JOURNEY PLANNER & TICKET GENERATOR");

            // Step 1 - pick starting route and stop
            BusRoute* fromRoute = pickRoute("SELECT STARTING ROUTE");
            if (!fromRoute) return;
            int fromIdx = pickStop(fromRoute, "SELECT BOARDING STOP");
            if (fromIdx == -1) return;
            string fromStop = fromRoute->stops[fromIdx]->name;

            // Step 2 - pick destination route and stop
            BusRoute* toRoute = pickRoute("SELECT DESTINATION ROUTE");
            if (!toRoute) return;
            int toIdx = pickStop(toRoute, "SELECT DESTINATION STOP");
            if (toIdx == -1) return;
            string toStop = toRoute->stops[toIdx]->name;

            // Already there?
            if (toLower(fromStop) == toLower(toStop)) {
                cout << "\n  [!] You are already at " << fromStop << "!\n";
                cout << "  Change route? (y/n): ";
                string ans; getline(cin, ans);
                if (!ans.empty() && (ans[0] == 'y' || ans[0] == 'Y')) continue;
                return;
            }

            // Confirm or change route before generating ticket
            cout << endl;
            printLine('-', 60);
            cout << "  Selected Route:\n";
            cout << "    FROM : " << fromStop << " [" << fromRoute->code << "]\n";
            cout << "    TO   : " << toStop   << " [" << toRoute->code   << "]\n";
            cout << "    FARE : D$ 50 Depon (All Buses)\n";
            printLine('-', 60);
            cout << "  [1] Confirm & Generate Ticket\n";
            cout << "  [2] Change Route\n";
            cout << "  [0] Cancel\n";
            cout << "  Choice: ";

            string confirm; getline(cin, confirm);
            if (confirm == "2") continue;  // Loop back to change route
            if (confirm != "1") return;

            cout << endl;
            printBox("ROUTE PATH");

            string summary;
            string transfer = "";
            int    total = 0;

            if (fromRoute == toRoute) {
                cout << "  DIRECT TRIP  (0 transfers)\n\n";
                cout << "  Board  : " << fromRoute->code << " at " << fromStop << endl;
                total = fromRoute->printPath(fromIdx, toIdx);
                cout << "  Arrive : " << toStop << endl;
            } else {
                transfer = findTransferStop(fromRoute, toRoute);
                if (transfer.empty()) {
                    cout << "  [!] No direct connection found between these routes.\n";
                    printLine('=', 60);
                    return;
                }
                int leg1End   = fromRoute->findStop(transfer);
                int leg2Start = toRoute->findStop(transfer);

                cout << "  1 TRANSFER  (Change at " << transfer << ")\n\n";
                cout << "  Leg 1  : Board " << fromRoute->code << " at " << fromStop << endl;
                total += fromRoute->printPath(fromIdx, leg1End);
                cout << "  Change : Switch to " << toRoute->code << " at " << transfer << endl;
                cout << "  Leg 2  : Ride " << toRoute->code << " to " << toStop << endl;
                total += toRoute->printPath(leg2Start, toIdx);
            }

            // Generate the 50 Depon ticket
            string ticketId = "HM-" + to_string(ticketCounter++);
            generateTicket(ticketId, fromStop, fromRoute->code,
                           toStop, toRoute->code, transfer, total);

            if (transfer.empty())
                summary = "[" + ticketId + "] " + fromStop + " -> " + toStop + " (" + fromRoute->code + ") | D$ 50 Depon";
            else
                summary = "[" + ticketId + "] " + fromStop + " -> " + transfer + " -> " + toStop + " | D$ 50 Depon";

            currentUser->saveTrip(summary);
            saveData();  // Save updated trip history to file immediately

            cout << "\n  [1] Print Ticket (Open Ticket Image)\n";
            cout << "  [0] Back to Menu\n";
            cout << "  Choice: ";
            string printChoice; getline(cin, printChoice);
            if (printChoice == "1") {
                printTicketImage(ticketId);
            }
            return;
        }
    }

    void commuterMenu() {
        while (currentUser != nullptr) {
            cout << endl;
            printBox("MENU  |  " + currentUser->username);
            cout << "  [1] Plan Journey / Generate Ticket (D$ 50 Depon)\n";
            cout << "  [2] View All Routes & Stops\n";
            cout << "  [3] View Network Map\n";
            cout << "  [4] My Journey History\n";
            cout << "  [5] Logout\n";
            printLine('=', 60);
            cout << "  Choice: ";

            string input; getline(cin, input);
            if (input == "1")      planJourney();
            else if (input == "2") {
                printBox("ALL BUS ROUTES");
                for (int i = 0; i < routeCount; i++) routes[i]->display();
                printLine('=', 60);
            }
            else if (input == "3") showMap();
            else if (input == "4") currentUser->showHistory();
            else if (input == "5") doLogout();
            else cout << "  [!] Enter 1-5.\n";
        }
    }

public:
    TransitSystem() {
        userCount     = 0;
        routeCount    = 0;
        ticketCounter = 1001;
        currentUser   = nullptr;
        setupRoutes();
        loadData();  // Load saved users and history when program opens
    }

    ~TransitSystem() {
        for (int i = 0; i < routeCount; i++) delete routes[i];
        for (int i = 0; i < userCount;  i++) delete users[i];
    }

    void run() {
        cout << endl;
        printLine('*', 60);
        cout << "   ____________________________________________________   \n";
        cout << "  |  HM SMART PUBLIC TRANSIT  |  Bus Route Navigator  |  \n";
        cout << "  |  5 Routes  |  53 Stops  |  Fare: D$ 50 Depon      |  \n";
        cout << "  |__'-(*)------------------------------------(*)-'___|  \n";
        printLine('*', 60);

        while (true) {
            cout << endl;
            printBox("MAIN MENU  |  HM BUS NETWORK");
            cout << "  [1] Register\n";
            cout << "  [2] Login\n";
            cout << "  [3] View Network Map\n";
            cout << "  [4] Exit\n";
            printLine('=', 60);
            cout << "  Choice: ";

            string input; getline(cin, input);
            if (input == "1")      doRegister();
            else if (input == "2") { if (doLogin()) commuterMenu(); }
            else if (input == "3") showMap();
            else if (input == "4") {
                printLine('*', 60);
                printBox("THANK YOU  |  SAFE TRAVELS!");
                printLine('*', 60);
                return;
            }
            else cout << "  [!] Enter 1-4.\n";
        }
    }
};

// ============================================================================
// MAIN
// ============================================================================
int main() {
    TransitSystem app;
    app.run();
    return 0;
}
