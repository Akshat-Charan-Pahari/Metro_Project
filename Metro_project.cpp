#include <bits/stdc++.h>
using namespace std;

struct Station {
    string name;
    vector<string> neighbors;
};
map<string, Station> metro;
map<string, set<string>> stationLines;
map<string, vector<string>> linesDef;

int costPerStation = 10;
int minsPerStation = 3;

void populateAllLines() {
    linesDef["Yellow"] = {
        "Samaypur Badli","Rohini Sector 18-19","Haiderpur Badli Mor","Jahangirpuri",
        "Adarsh Nagar","Azadpur","Model Town","GTB Nagar","Vishwavidyalaya","Vidhan Sabha",
        "Civil Lines","Kashmere Gate","Chandni Chowk","New Delhi","Rajiv Chowk","Patel Chowk",
        "Central Secretariat","Udyog Bhawan","Lok Kalyan Marg","Jor Bagh","INA","AIIMS",
        "Green Park","Hauz Khas","Malviya Nagar","Saket","Qutab Minar","Chhattarpur","Sultanpur",
        "Ghitorni","Arjan Garh","Guru Dronacharya","Sikandarpur","MG Road","IFFCO Chowk","HUDA City Centre"
    };

    linesDef["Blue"] = {
        "Dwarka Sector 21","Dwarka Sector 8","Dwarka Sector 9","Dwarka Sector 10","Dwarka Sector 11",
        "Dwarka Sector 12","Dwarka Sector 13","Dwarka Sector 14","Dwarka","Dwarka Mor","Nawada",
        "Uttam Nagar West","Uttam Nagar East","Janakpuri West","Janakpuri East","Tilak Nagar",
        "Subhash Nagar","Tagore Garden","Rajouri Garden","Ramesh Nagar","Moti Nagar","Kirti Nagar",
        "Shadipur","Patel Nagar","Rajendra Place","Karol Bagh","Jhandewalan","RK Ashram Marg",
        "Rajiv Chowk","Barakhamba Road","Mandi House","Pragati Maidan","Indraprastha","Yamuna Bank",
        "Akshardham","Mayur Vihar Phase I","Mayur Vihar Extension","New Ashok Nagar","Noida Sector 15",
        "Noida Sector 16","Noida Sector 18","Botanical Garden"
    };

    linesDef["Blue-Branch"] = {
        "Yamuna Bank","Laxmi Nagar","Nirman Vihar","Preet Vihar","Karkarduma","Anand Vihar","Kaushambi","Vaishali"
    };

    linesDef["Violet"] = {
        "Kashmere Gate","Lal Qila","Jama Masjid","Delhi Gate","ITO","Mandi House","Janpath","Central Secretariat",
        "Khan Market","JLN Stadium","Jangpura","Lajpat Nagar","Moolchand","Kailash Colony","Nehru Place",
        "Kalkaji Mandir","Govindpuri","Harkesh Nagar","Jasola","Sarita Vihar","Mohan Estate","Tughlakabad",
        "Badarpur Border","Faridabad Sector 28","Badkal Mor","Old Faridabad","Neelam Chowk Ajronda","Bata Chowk",
        "Escorts Mujesar","Sant Surdas","Raja Nahar Singh"
    };

    linesDef["Magenta"] = {
        "Janakpuri West","Dabri Mor","Dashrath Puri","Palam","Sadar Bazaar Cantonment","IGI Airport","Shankar Vihar",
        "Vasant Vihar","Munirka","RK Puram","IIT Delhi","Hauz Khas","Panchsheel Park","Chirag Delhi","Greater Kailash",
        "Nehru Enclave","Kalkaji Mandir","Okhla NSIC","Sukhdev Vihar","Jamia Millia Islamia","Okhla Vihar",
        "Jasola Vihar Shaheen Bagh","Kalindi Kunj","Botanical Garden"
    };

    linesDef["Pink"] = {
        "Majlis Park","Azadpur","Shalimar Bagh","Netaji Subhash Place","Shakurpur","Punjabi Bagh West",
        "EESL","Rajouri Garden","Maya Puri","Naraina Vihar","Delhi Cantt","Durgabai Deshmukh South Campus",
        "Bhikaji Cama Place","Sarojini Nagar","INA","South Extension","Lajpat Nagar","Ashram",
        "Hazrat Nizamuddin","Mayur Vihar I","Mayur Vihar Pocket I","Trilokpuri","Vinod Nagar East",
        "Maujpur","Welcome"
    };

    linesDef["Red"] = {
        "Rithala","Rohini West","Rohini East","Pitampura","Kohat Enclave","Netaji Subhash Place",
        "Keshav Puram","Kanhiya Nagar","Inderlok","Shastri Nagar","Pratap Nagar","Pulbangash","Tis Hazari",
        "Kashmere Gate","Shastri Park","Seelampur","Welcome","Shahdara","Mansarovar Park","Jhilmil","Dilshad Garden"
    };

    linesDef["Green"] = {
        "Inderlok","Ashok Park Main","Punjabi Bagh","Shivaji Park","Madipur","Paschim Vihar East","Paschim Vihar West",
        "Peera Garhi","Udyog Nagar","Surajmal Stadium","Nangloi","Nangloi Railway Station","Rajdhani Park","Mundka"
    };

    linesDef["Green-Branch"] = {
        "Ashok Park Main","Satguru Ram Singh Marg","Kirti Nagar"
    };

    linesDef["Grey"] = {
        "Dwarka","Nangli","Najafgarh","Dhansa Bus Stand"
    };

    linesDef["Airport"] = {
        "New Delhi","Shivaji Stadium","Dhaula Kuan","Delhi Aerocity","IGI Airport T3","Dwarka Sector 21"
    };

    linesDef["Aqua"] = {
        "Noida Sector 51","Noida Sector 50","Noida Sector 76","Noida Sector 101","Noida Sector 137",
        "Noida Sector 142","Noida Sector 143","Noida Sector 144","Noida Sector 145","Noida Sector 146",
        "Noida Sector 147","Noida Sector 148","Knowledge Park II","Pari Chowk","Alpha 1","Delta 1","Depot Noida"
    };

    linesDef["Rapid"] = {
        "Sector 55-56","Sector 54 Chowk","Sector 53-54","Sector 42-43","Phase 1","Sikandarpur"
    };
}

void addEdge(const string &a, const string &b) {
    metro[a].name = a;
    metro[b].name = b;
    metro[a].neighbors.push_back(b);
    metro[b].neighbors.push_back(a);
}

void buildGraphIndex() {
    for (auto &ln : linesDef) {
        const string &lineName = ln.first;
        const vector<string> &st = ln.second;
        for (size_t i = 0; i < st.size(); ++i) {
            stationLines[st[i]].insert(lineName);
            if (metro.find(st[i]) == metro.end()) metro[st[i]] = Station{st[i], {}};
            if (i + 1 < st.size()) addEdge(st[i], st[i+1]);
        }
    }
}

vector<string> bfsPath(const string &src, const string &dest) {
    if (metro.find(src) == metro.end() || metro.find(dest) == metro.end()) return {};
    queue<vector<string>> q;
    unordered_set<string> visited;
    q.push({src});
    visited.insert(src);

    while (!q.empty()) {
        vector<string> path = q.front(); q.pop();
        string last = path.back();
        if (last == dest) return path;
        for (auto &ne : metro[last].neighbors) {
            if (!visited.count(ne)) {
                visited.insert(ne);
                vector<string> np = path;
                np.push_back(ne);
                q.push(np);
            }
        }
    }
    return {};
}

string chooseCommonLine(const string &a, const string &b, const string &prevLine) {
    vector<string> A, B;
    if (stationLines.count(a)) A.assign(stationLines[a].begin(), stationLines[a].end());
    if (stationLines.count(b)) B.assign(stationLines[b].begin(), stationLines[b].end());

    if (!prevLine.empty()) {
        for (auto &x : A) if (x == prevLine) return prevLine;
        for (auto &x : B) if (x == prevLine) return prevLine;
    }

    for (auto &x : A) for (auto &y : B) if (x == y) return x;

    if (!A.empty()) return A.front();
    if (!B.empty()) return B.front();
    return "";
}

void printRouteWithInterchanges(const vector<string> &route) {
    if (route.empty()) { cout << "No route to display.\n"; return; }
    cout << "\n===== ROUTE =====\n\n";
    string prevLine = "";
    for (size_t i = 0; i < route.size(); ++i) {
        if (i < route.size() - 1) {
            string a = route[i], b = route[i+1];
            string lineBetween = chooseCommonLine(a, b, prevLine);
            if (!prevLine.empty() && !lineBetween.empty() && lineBetween != prevLine) {
                cout << "---- CHANGE TO " << lineBetween << " LINE ----\n";
            }
            string showLabel = lineBetween.empty() ? (stationLines.count(a)? *stationLines[a].begin() : "Unknown") : lineBetween;
            cout << route[i] << " (" << showLabel << ")\n";
            prevLine = lineBetween.empty() ? prevLine : lineBetween;
        } else {
            string label = stationLines.count(route[i]) ? *stationLines[route[i]].begin() : (prevLine.empty() ? "Unknown" : prevLine);
            cout << route[i] << " (" << label << ")\n";
        }
    }
    cout << "\n===== END =====\n";
}

int fareSlab(int stops) {
    if (stops <= 2) return 10;
    if (stops <= 5) return 20;
    if (stops <= 12) return 30;
    if (stops <= 20) return 40;
    return 50;
}

void logTrip(const string &src, const string &dst, int fare, int mins, const vector<string> &route) {
    ofstream fout("trip_log.txt", ios::app);
    if (!fout.is_open()) return;
    time_t t = time(nullptr);
    fout << ctime(&t);
    fout << src << " -> " << dst << " | Stops: " << max(0, (int)route.size()-1) << " | Fare: Rs " << fare << " | Time: " << mins << " mins\n";
    fout << "Path: ";
    for (size_t i = 0; i < route.size(); ++i) {
        fout << route[i];
        if (i + 1 < route.size()) fout << " -> ";
    }
    fout << "\n\n";
    fout.close();
}

vector<string> getAllStationsSorted() {
    vector<string> out;
    out.reserve(metro.size());
    for (auto &p : metro) out.push_back(p.first);
    sort(out.begin(), out.end(), [](const string &a, const string &b){
        string A=a, B=b;
        transform(A.begin(), A.end(), A.begin(), ::tolower);
        transform(B.begin(), B.end(), B.begin(), ::tolower);
        return A < B;
    });
    return out;
}

int main() {
    populateAllLines();
    buildGraphIndex();

    vector<string> stations = getAllStationsSorted();

    cout << "===== Delhi Metro Planner =====\n\n";
    cout << "Stations: " << stations.size() << " nodes loaded.\n";
    cout << "Enter SOURCE/DEST as index or name.\n\n";

    for (size_t i = 0; i < stations.size(); ++i) {
        cout << setw(4) << i << ": " << setw(35) << left << stations[i];
        if ((i+1) % 2 == 0) cout << "\n";
    }
    cout << "\n\n";

    cout << "Enter SOURCE (index or name): ";
    string input;
    getline(cin, input);
    if (input.empty()) getline(cin, input);

    string src;
    auto isNumeric = [](const string &s)->bool {
        if (s.empty()) return false;
        return all_of(s.begin(), s.end(), [](unsigned char c){ return isdigit(c); });
    };

    if (isNumeric(input)) {
        int idx = stoi(input);
        if (idx < 0 || idx >= (int)stations.size()) {
            cout << "Invalid index.\n";
            return 0;
        }
        src = stations[idx];
    } else {
        string low = input; transform(low.begin(), low.end(), low.begin(), ::tolower);
        bool found = false;
        for (auto &s : stations) {
            string L = s; transform(L.begin(), L.end(), L.begin(), ::tolower);
            if (L == low) { src = s; found = true; break; }
        }
        if (!found) {
            for (auto &s : stations) {
                string L = s; transform(L.begin(), L.end(), L.begin(), ::tolower);
                if (L.find(low) != string::npos) { src = s; found = true; break; }
            }
        }
        if (!found) {
            cout << "Source not found.\n";
            return 0;
        }
    }

    cout << "Enter DESTINATION (index or name): ";
    getline(cin, input);
    string dst;
    if (isNumeric(input)) {
        int idx = stoi(input);
        if (idx < 0 || idx >= (int)stations.size()) {
            cout << "Invalid index.\n";
            return 0;
        }
        dst = stations[idx];
    } else {
        string low = input; transform(low.begin(), low.end(), low.begin(), ::tolower);
        bool found = false;
        for (auto &s : stations) {
            string L = s; transform(L.begin(), L.end(), L.begin(), ::tolower);
            if (L == low) { dst = s; found = true; break; }
        }
        if (!found) {
            for (auto &s : stations) {
                string L = s; transform(L.begin(), L.end(), L.begin(), ::tolower);
                if (L.find(low) != string::npos) { dst = s; found = true; break; }
            }
        }
        if (!found) {
            cout << "Destination not found.\n";
            return 0;
        }
    }

    if (src == dst) {
        cout << "Source and destination are same. Fare = Rs 0, Time = 0 mins\n";
        return 0;
    }

    cout << "\nFinding route...\n";
    vector<string> route = bfsPath(src, dst);
    if (route.empty()) {
        cout << "No route found between " << src << " and " << dst << ".\n";
        return 0;
    }

    printRouteWithInterchanges(route);

    int stops = max(0, (int)route.size()-1);
    int fare = fareSlab(stops);
    int estTime = stops * minsPerStation;

    cout << "\nSummary:\n";
    cout << "  Stops: " << stops << "\n";
    cout << "  Fare (est): Rs " << fare << "\n";
    cout << "  Time (est): " << estTime << " mins\n";

    logTrip(src, dst, fare, estTime, route);

    if (src.size() > 200 || dst.size() > 200) cout << "(Protection warning) Very long station name.\n";

    return 0;
}
