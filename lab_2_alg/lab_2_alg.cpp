#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

struct Pipe {
    int id;
    string name;
    double length;
    int diameter;
    bool in_repair;
};

struct Station {
    int id;
    string name;
    int total_shops;
    int working_shops;
    int station_class;
};

int next_pipe_id = 1;
int next_station_id = 1;

void log_action(const string& action) {
    ofstream log("log.txt", ios::app);
    log << action << endl;
}

int get_nonneg_int(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (!cin.fail() && value >= 0) {
            cin.ignore(1000, '\n');
            return value;
        }
        cout << "Please enter a non-negative integer.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

double get_nonneg_double(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (!cin.fail() && value >= 0) {
            cin.ignore(1000, '\n');
            return value;
        }
        cout << "Please enter a non-negative number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

bool get_bool(const string& prompt) {
    int v;
    while (true) {
        cout << prompt << " (0 - No, 1 - Yes): ";
        cin >> v;
        if (!cin.fail() && (v == 0 || v == 1)) {
            cin.ignore(1000, '\n');
            return v == 1;
        }
        cout << "Please enter 0 or 1.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

void save_to_file(const vector<Pipe>& pipes, const vector<Station>& stations, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Error opening file!\n";
        return;
    }
    file << pipes.size() << endl;
    for (const Pipe& pipe : pipes) {
        file << pipe.id << "\n" << pipe.name << "\n" << pipe.length << "\n" << pipe.diameter << "\n" << pipe.in_repair << endl;
    }
    file << stations.size() << endl;
    for (const Station& st : stations) {
        file << st.id << "\n" << st.name << "\n"
            << st.total_shops << "\n"
            << st.working_shops << "\n"
            << st.station_class << endl;
    }
    file.close();
    cout << "Saved!\n";
    log_action("Saved data to " + filename);
}

void load_from_file(vector<Pipe>& pipes, vector<Station>& stations, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error opening file!\n";
        return;
    }
    pipes.clear(); stations.clear();
    int pipecount, stationcount;
    file >> pipecount;
    file.ignore();
    for (int i = 0; i < pipecount; ++i) {
        Pipe p;
        file >> p.id;
        file.ignore();
        getline(file, p.name);
        file >> p.length >> p.diameter >> p.in_repair;
        pipes.push_back(p);
        file.ignore();
    }
    file >> stationcount;
    file.ignore();
    for (int i = 0; i < stationcount; ++i) {
        Station st;
        file >> st.id;
        file.ignore();
        getline(file, st.name);
        file >> st.total_shops >> st.working_shops >> st.station_class;
        stations.push_back(st);
        file.ignore();
    }
    file.close();
    cout << "Loaded!\n";
    log_action("Loaded data from " + filename);
}

void print_pipes(const vector<Pipe>& pipes) {
    for (const Pipe& p : pipes)
        cout << "[" << p.id << "] " << p.name << " | Length: " << p.length << " | Diameter: "
        << p.diameter << " | Under repair: " << (p.in_repair ? "Yes" : "No") << endl;
}

void print_stations(const vector<Station>& stations) {
    for (const Station& s : stations)
        cout << "[" << s.id << "] " << s.name << " | Total shops: " << s.total_shops
        << " | Working: " << s.working_shops << " | Class: " << s.station_class << endl;
}

vector<Pipe*> filter_pipes(vector<Pipe>& pipes, const string& name, int repair = -1) {
    vector<Pipe*> result;
    for (Pipe& p : pipes) {
        if ((name.empty() || p.name == name) && (repair == -1 || p.in_repair == (repair == 1))) {
            result.push_back(&p);
        }
    }
    return result;
}

vector<Station*> filter_stations(vector<Station>& stations, const string& name, double min_unused = -1) {
    vector<Station*> result;
    for (Station& s : stations) {
        double unused = s.total_shops > 0 ? 100.0 * (s.total_shops - s.working_shops) / s.total_shops : 0;
        if ((name.empty() || s.name == name) && (min_unused < 0 || unused >= min_unused)) {
            result.push_back(&s);
        }
    }
    return result;
}

void batch_edit_pipes(vector<Pipe*>& selected) {
    if (selected.empty()) { cout << "No items for batch editing.\n"; return; }
    cout << "Batch pipe editing:\n";
    int set_repair = get_nonneg_int("Set 'under repair'? (1–Yes, 0–No, -1–No change): ");
    for (Pipe* p : selected) {
        if (set_repair != -1) p->in_repair = (set_repair == 1);
        log_action("Batch edit pipe " + to_string(p->id));
    }
    cout << "Done!\n";
}

int main() {
    vector<Pipe> pipes;
    vector<Station> stations;
    string filename = "data.txt";

    while (true) {
        cout << "\n1. Add pipe\n2. Add station\n3. Show all\n"
            "4. Search pipes\n5. Search stations\n6. Batch pipe editing\n"
            "7. Save\n8. Load\n9. File name\n0. Exit\nSelect option: ";
        int choice = get_nonneg_int("");

        if (choice == 1) {
            Pipe p;
            p.id = next_pipe_id++;
            cout << "Pipe name: "; getline(cin, p.name);
            p.length = get_nonneg_double("Length (km): ");
            p.diameter = get_nonneg_int("Diameter (mm): ");
            p.in_repair = get_bool("Under repair?");
            pipes.push_back(p);
            log_action("Pipe added " + p.name);
        }
        else if (choice == 2) {
            Station s;
            s.id = next_station_id++;
            cout << "Station name: "; getline(cin, s.name);
            s.total_shops = get_nonneg_int("Total shops: ");
            s.working_shops = get_nonneg_int("Working shops: ");
            s.station_class = get_nonneg_int("Station class: ");
            stations.push_back(s);
            log_action("Station added " + s.name);
        }
        else if (choice == 3) {
            print_pipes(pipes);
            print_stations(stations);
        }
        else if (choice == 4) {
            cout << "Filter: name (Enter to skip): ";
            string fname; getline(cin, fname);
            int frepair = get_nonneg_int("Filter by repair (1–Yes, 0–No, -1–Skip): ");
            vector<Pipe*> found = filter_pipes(pipes, fname, frepair);
            if (found.empty()) cout << "No matches found.\n";
            else for (Pipe* p : found) cout << "[" << p->id << "] " << p->name << endl;
        }
        else if (choice == 5) {
            cout << "Filter: name (Enter to skip): ";
            string fname; getline(cin, fname);
            double minunused = get_nonneg_double("Min. percent of unused (% or -1 to skip): ");
            vector<Station*> found = filter_stations(stations, fname, minunused);
            if (found.empty()) cout << "No matches found.\n";
            else for (Station* s : found) cout << "[" << s->id << "] " << s->name << endl;
        }
        else if (choice == 6) {
            cout << "Filter for batch pipe editing\n";
            string fname; getline(cin, fname);
            int frepair = get_nonneg_int("Filter by repair (1–Yes, 0–No, -1–Skip): ");
            vector<Pipe*> found = filter_pipes(pipes, fname, frepair);
            batch_edit_pipes(found);
        }
        else if (choice == 7) {
            save_to_file(pipes, stations, filename);
        }
        else if (choice == 8) {
            load_from_file(pipes, stations, filename);
        }
        else if (choice == 9) {
            cout << "New file name: ";
            getline(cin, filename);
        }
        else if (choice == 0) {
            cout << "Goodbye!\n";
            break;
        }
    }
    return 0;
}
