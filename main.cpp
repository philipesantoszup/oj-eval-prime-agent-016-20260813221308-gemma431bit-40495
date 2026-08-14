#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <fstream>
#include <algorithm>

using namespace std;

typedef map<string, set<int>> Database;

void save_db(const Database& db, const string& filename) {
    ofstream outfile(filename, ios::binary);
    for (auto const& [idx, values] : db) {
        uint32_t idx_len = idx.length();
        outfile.write(reinterpret_cast<const char*>(&idx_len), sizeof(idx_len));
        outfile.write(idx.c_str(), idx_len);
        uint32_t val_count = values.size();
        outfile.write(reinterpret_cast<const char*>(&val_count), sizeof(val_count));
        for (int v : values) {
            outfile.write(reinterpret_cast<const char*>(&v), sizeof(v));
        }
    }
}

void load_db(Database& db, const string& filename) {
    ifstream infile(filename, ios::binary);
    if (!infile) return;
    while (infile.peek() != EOF) {
        uint32_t idx_len;
        if (!infile.read(reinterpret_cast<char*>(&idx_len), sizeof(idx_len))) break;
        string idx(idx_len, ' ');
        infile.read(&idx[0], idx_len);
        uint32_t val_count;
        infile.read(reinterpret_cast<char*>(&val_count), sizeof(val_count));
        for (uint32_t i = 0; i < val_count; ++i) {
            int v;
            infile.read(reinterpret_cast<char*>(&v), sizeof(v));
            db[idx].insert(v);
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    Database db;
    string filename = "database.bin";
    load_db(db, filename);

    int n;
    if (!(cin >> n)) return 0;

    while (n--) {
        string cmd;
        cin >> cmd;
        if (cmd == "insert") {
            string idx;
            int val;
            cin >> idx >> val;
            db[idx].insert(val);
        } else if (cmd == "delete") {
            string idx;
            int val;
            cin >> idx >> val;
            if (db.count(idx)) {
                db[idx].erase(val);
                if (db[idx].empty()) {
                    db.erase(idx);
                }
            }
        } else if (cmd == "find") {
            string idx;
            cin >> idx;
            if (db.count(idx)) {
                const auto& values = db[idx];
                bool first = true;
                for (int v : values) {
                    if (!first) cout << " ";
                    cout << v;
                    first = false;
                }
                cout << "\n";
            } else {
                cout << "null\n";
            }
        }
    }

    save_db(db, filename);

    return 0;
}
