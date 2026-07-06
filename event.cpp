#include <iostream>
#include <map>
#include <set>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

struct Event {
    int         id;
    string      name;
    string      date;
    string      venue;
    set<int>    participants;
};

void printLine(char c = '-', int n = 60) {
    cout << string(n, c) << "\n";
}

void printHeader(const string& title) {
    printLine('=');
    cout << "  " << title << "\n";
    printLine('=');
}

void printEvent(const Event& e) {
    printLine();
    cout << "  Event ID   : " << e.id                  << "\n";
    cout << "  Name       : " << e.name                << "\n";
    cout << "  Date       : " << e.date                << "\n";
    cout << "  Venue      : " << e.venue               << "\n";
    cout << "  Registered : " << e.participants.size() << " participant(s)\n";
    if (!e.participants.empty()) {
        cout << "  IDs        : ";
        for (int p : e.participants) cout << p << " ";
        cout << "\n";
    }
}

// ── THE FIX: one function to flush leftover '\n' before getline ──
void flushCin() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Safe integer input
int readInt(const string& prompt) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val) {
            flushCin();   // always flush after every cin >>
            return val;
        }
        cin.clear();
        flushCin();
        cout << "  [ERROR] Please enter a valid number.\n";
    }
}

// Safe string input
string readLine(const string& prompt) {
    string val;
    cout << prompt;
    getline(cin, val);
    return val;
}

class EventManager {
    map<int, Event> events;

public:

    // ── 1. Add Event ──────────────────────────
    void addEvent() {
        printHeader("ADD EVENT");

        int id = readInt("  Enter Event ID   : ");
        if (events.count(id)) {
            cout << "  [ERROR] Event ID " << id << " already exists!\n";
            return;
        }

        // No flushCin() needed here — readInt already flushed
        string name  = readLine("  Enter Event Name : ");
        string date  = readLine("  Enter Date       : ");
        string venue = readLine("  Enter Venue      : ");

        Event e;
        e.id    = id;
        e.name  = name;
        e.date  = date;
        e.venue = venue;
        events[id] = e;

        cout << "\n  [SUCCESS] Event '" << name << "' added!\n";
    }

    // ── 2. Register Participant ───────────────
    void registerParticipant() {
        printHeader("REGISTER PARTICIPANT");

        int eventId = readInt("  Enter Event ID       : ");
        map<int, Event>::iterator it = events.find(eventId);
        if (it == events.end()) {
            cout << "  [ERROR] Event ID " << eventId << " not found!\n";
            return;
        }

        int pid = readInt("  Enter Participant ID : ");
        set<int>& pset = it->second.participants;
        if (pset.count(pid)) {
            cout << "  [ERROR] Participant " << pid << " is already registered!\n";
            return;
        }
        pset.insert(pid);
        cout << "  [SUCCESS] Participant " << pid
             << " registered for '" << it->second.name << "'!\n";
    }

    // ── 3. Display & Sort Events ──────────────
    void displayEvents() {
        printHeader("DISPLAY & SORT EVENTS");
        if (events.empty()) { cout << "  No events found.\n"; return; }

        cout << "  Sort by: [1] ID  [2] Name  [3] Date  [4] Participants\n";
        int choice = readInt("  Choice : ");

        vector<Event> vec;
        for (map<int,Event>::iterator it = events.begin(); it != events.end(); ++it) {
            vec.push_back(it->second);
        }

        switch (choice) {
            case 2:
                sort(vec.begin(), vec.end(), [](const Event& a, const Event& b) {
                    string la = a.name, lb = b.name;
                    transform(la.begin(), la.end(), la.begin(), ::tolower);
                    transform(lb.begin(), lb.end(), lb.begin(), ::tolower);
                    return la < lb;
                });
                cout << "  (Sorted by Name)\n";
                break;
            case 3:
                sort(vec.begin(), vec.end(), [](const Event& a, const Event& b) {
                    return a.date < b.date;
                });
                cout << "  (Sorted by Date)\n";
                break;
            case 4:
                sort(vec.begin(), vec.end(), [](const Event& a, const Event& b) {
                    return a.participants.size() > b.participants.size();
                });
                cout << "  (Sorted by Participants - Descending)\n";
                break;
            default:
                cout << "  (Sorted by ID - default map order)\n";
                break;
        }

        for (int i = 0; i < (int)vec.size(); i++) printEvent(vec[i]);
    }

    // ── 4. Search Event ───────────────────────
    void searchEvent() {
        printHeader("SEARCH EVENT");
        cout << "  Search by: [1] Event ID   [2] Event Name\n";
        int choice = readInt("  Choice   : ");

        if (choice == 1) {
            int id = readInt("  Enter Event ID : ");
            map<int,Event>::iterator it = events.find(id);
            if (it != events.end()) {
                cout << "\n  [FOUND]\n";
                printEvent(it->second);
            } else {
                cout << "  [NOT FOUND] No event with ID " << id << "\n";
            }

        } else {
            // readInt already flushed, so getline is safe
            string query = readLine("  Enter Event Name (partial OK) : ");
            string lq = query;
            transform(lq.begin(), lq.end(), lq.begin(), ::tolower);

            bool found = false;
            for (map<int,Event>::iterator it = events.begin(); it != events.end(); ++it) {
                Event& ev = it->second;
                string ln = ev.name;
                transform(ln.begin(), ln.end(), ln.begin(), ::tolower);
                if (ln.find(lq) != string::npos) {
                    if (!found) cout << "\n  [RESULTS]\n";
                    printEvent(ev);
                    found = true;
                }
            }
            if (!found) cout << "  [NOT FOUND] No match for '" << query << "'\n";
        }
    }

    // ── 5. Remove Participant ─────────────────
    void removeParticipant() {
        printHeader("REMOVE PARTICIPANT");

        int eventId = readInt("  Enter Event ID       : ");
        map<int,Event>::iterator it = events.find(eventId);
        if (it == events.end()) {
            cout << "  [ERROR] Event ID " << eventId << " not found!\n";
            return;
        }

        int pid = readInt("  Enter Participant ID : ");
        set<int>& pset = it->second.participants;
        if (!pset.count(pid)) {
            cout << "  [ERROR] Participant " << pid << " not registered here!\n";
            return;
        }
        pset.erase(pid);
        cout << "  [SUCCESS] Participant " << pid
             << " removed from '" << it->second.name << "'!\n";
    }

    // ── 6. Count Participants ─────────────────
    void countParticipants() {
        printHeader("COUNT PARTICIPANTS");
        if (events.empty()) { cout << "  No events found.\n"; return; }

        cout << left
             << setw(8)  << "ID"
             << setw(30) << "Event Name"
             << setw(12) << "Count" << "\n";
        printLine();

        for (map<int,Event>::iterator it = events.begin(); it != events.end(); ++it) {
            Event& ev = it->second;
            cout << left
                 << setw(8)  << ev.id
                 << setw(30) << ev.name
                 << setw(12) << ev.participants.size()
                 << "\n";
        }
    }

    // ── 7. Analytics ──────────────────────────
    void analytics() {
        printHeader("EVENT SUMMARY & ANALYTICS");
        if (events.empty()) { cout << "  No events to analyse.\n"; return; }

        int    totalEvents       = (int)events.size();
        int    totalParticipants = 0;
        int    maxCount          = -1;
        Event* topEvent          = NULL;

        for (map<int,Event>::iterator it = events.begin(); it != events.end(); ++it) {
            Event& ev = it->second;
            int cnt   = (int)ev.participants.size();
            totalParticipants += cnt;
            if (cnt > maxCount) {
                maxCount = cnt;
                topEvent = &ev;
            }
        }

        double avg = (double)totalParticipants / totalEvents;

        printLine();
        cout << "  Total Events          : " << totalEvents       << "\n";
        cout << "  Total Participants    : " << totalParticipants << "\n";
        cout << fixed << setprecision(2);
        cout << "  Avg Participants/Evt  : " << avg               << "\n";
        printLine();
        if (topEvent) {
            cout << "  TOP EVENT (most registrations):\n";
            printEvent(*topEvent);
        }
    }

    // ── 8. Delete Event ───────────────────────
    void deleteEvent() {
        printHeader("DELETE EVENT");
        int id = readInt("  Enter Event ID : ");
        map<int,Event>::iterator it = events.find(id);
        if (it == events.end()) {
            cout << "  [ERROR] Event ID " << id << " not found!\n";
            return;
        }
        string name = it->second.name;
        events.erase(it);
        cout << "  [SUCCESS] Event '" << name << "' deleted.\n";
    }
};

// ─────────────────────────────────────────────
//  Main Menu
// ─────────────────────────────────────────────
int main() {
    EventManager em;

    while (true) {
        printLine('-');
        cout << "       EVENT MANAGEMENT SYSTEM (C++ STL)\n";
        printLine('-');
        cout << "   1. Add Event\n";
        cout << "   2. Register Participant\n";
        cout << "   3. Display & Sort Events\n";
        cout << "   4. Search Event\n";
        cout << "   5. Remove Participant\n";
        cout << "   6. Count Participants\n";
        cout << "   7. View Analytics & Summary\n";
        cout << "   8. Delete Event\n";
        cout << "   9. Exit\n";
        printLine();

        int choice = readInt("   Choice : ");
        cout << "\n";

        switch (choice) {
            case 1: em.addEvent();            break;
            case 2: em.registerParticipant(); break;
            case 3: em.displayEvents();       break;
            case 4: em.searchEvent();         break;
            case 5: em.removeParticipant();   break;
            case 6: em.countParticipants();   break;
            case 7: em.analytics();           break;
            case 8: em.deleteEvent();         break;
            case 0:
                cout << "  Goodbye!\n";
                return 0;
            default:
                cout << "  [ERROR] Invalid choice. Try again.\n";
        }
        cout << "\n";
    }
}
