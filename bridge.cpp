#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <cctype>
#include <functional>
#include <cstdio>

#include "Linked_List.h"

using namespace std;

static string trim(const string& s) {
    size_t start = 0;
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) {
        start++;
    }
    size_t end = s.size();
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r' || s[end - 1] == '\n')) {
        end--;
    }
    return s.substr(start, end - start);
}

static string jsonEsc(const string& s) {
    string out;
    out.reserve(s.size() + 8);
    for (unsigned char c : s) {
        switch (c) {
        case '"': out += "\\\""; break;
        case '\\': out += "\\\\"; break;
        case '\b': out += "\\b"; break;
        case '\f': out += "\\f"; break;
        case '\n': out += "\\n"; break;
        case '\r': out += "\\r"; break;
        case '\t': out += "\\t"; break;
        default:
            if (c < 0x20) {
                char buf[8];
                snprintf(buf, sizeof(buf), "\\u%04x", c);
                out += buf;
            } else {
                out += static_cast<char>(c);
            }
        }
    }
    return out;
}

static vector<string> splitTabs(const string& line) {
    vector<string> parts;
    size_t start = 0;
    while (true) {
        size_t pos = line.find('\t', start);
        if (pos == string::npos) {
            parts.push_back(line.substr(start));
            break;
        }
        parts.push_back(line.substr(start, pos - start));
        start = pos + 1;
    }
    return parts;
}

static string captureStdout(const function<void()>& fn) {
    ostringstream oss;
    streambuf* oldBuf = cout.rdbuf(oss.rdbuf());
    fn();
    cout.rdbuf(oldBuf);
    return oss.str();
}

static int binIdFromLocationId(const CollectionManger& mgr, int locationId) {
    const Bin* bins = mgr.getBins();
    int count = mgr.getBinCount();
    if (locationId >= 0 && locationId < count) {
        return bins[locationId].BinId;
    }
    return -1;
}

static string parseGraphJson(CollectionManger& mgr) {
    string raw = captureStdout([&]() { mgr.DisplayGraph(); });
    const Bin* bins = mgr.getBins();
    int binCount = mgr.getBinCount();

    struct EdgeInfo {
        int uLoc;
        int vLoc;
        int uBin;
        int vBin;
        int weight;
    };

    vector<vector<pair<int, int>>> adj(binCount);
    vector<EdgeInfo> edges;

    istringstream iss(raw);
    string line;
    while (getline(iss, line)) {
        size_t colon = line.find(':');
        if (colon == string::npos) continue;
        int u = -1;
        try {
            u = stoi(trim(line.substr(0, colon)));
        } catch (...) {
            continue;
        }
        if (u < 0 || u >= binCount) continue;

        string rest = line.substr(colon + 1);
        size_t pos = 0;
        while ((pos = rest.find('(', pos)) != string::npos) {
            size_t close = rest.find(')', pos);
            if (close == string::npos) break;
            string inner = rest.substr(pos + 1, close - pos - 1);
            size_t comma = inner.find(',');
            if (comma != string::npos) {
                try {
                    int v = stoi(trim(inner.substr(0, comma)));
                    int w = stoi(trim(inner.substr(comma + 1)));
                    if (v >= 0 && v < binCount) {
                        adj[u].push_back({ v, w });
                        if (u < v) {
                            edges.push_back({ u, v, bins[u].BinId, bins[v].BinId, w });
                        }
                    }
                } catch (...) {}
            }
            pos = close + 1;
        }
    }

    ostringstream out;
    out << "{\"edges\":[";
    for (size_t i = 0; i < edges.size(); ++i) {
        if (i) out << ",";
        out << "{\"fromLocationId\":" << edges[i].uLoc
            << ",\"toLocationId\":" << edges[i].vLoc
            << ",\"fromBinId\":" << edges[i].uBin
            << ",\"toBinId\":" << edges[i].vBin
            << ",\"weight\":" << edges[i].weight << "}";
    }
    out << "],\"adjList\":[";
    for (int i = 0; i < binCount; ++i) {
        if (i) out << ",";
        out << "{\"locationId\":" << i
            << ",\"binId\":" << bins[i].BinId
            << ",\"neighbors\":[";
        for (size_t j = 0; j < adj[i].size(); ++j) {
            if (j) out << ",";
            out << "{\"locationId\":" << adj[i][j].first
                << ",\"binId\":" << bins[adj[i][j].first].BinId
                << ",\"weight\":" << adj[i][j].second << "}";
        }
        out << "]}";
    }
    out << "]}";
    return out.str();
}

static string parseHeapJson(CollectionManger& mgr) {
    string raw = captureStdout([&]() { mgr.DisplayPriorityQueue(); });
    ostringstream out;
    out << "[";
    bool first = true;

    istringstream iss(raw);
    string line;
    while (getline(iss, line)) {
        line = trim(line);
        if (line.empty() || line[0] != '|') continue;
        string inner = trim(line.substr(1, line.size() >= 2 && line.back() == '|' ? line.size() - 2 : line.size() - 1));
        istringstream row(inner);
        string tok1, tok2, tok3;
        if (!(row >> tok1 >> tok2 >> tok3)) continue;
        if (!isdigit(static_cast<unsigned char>(tok1[0]))) continue;
        try {
            int idx = stoi(tok1);
            int reqId = stoi(tok2);
            int prio = stoi(tok3);
            if (!first) out << ",";
            first = false;
            out << "{\"index\":" << idx
                << ",\"requestId\":" << reqId
                << ",\"priority\":" << prio << "}";
        } catch (...) {}
    }

    out << "]";
    return out.str();
}

static string parseQueueJson(CollectionManger& mgr) {
    string raw = captureStdout([&]() { mgr.DisplayPendingQueue(); });
    ostringstream out;
    out << "[";
    bool first = true;

    istringstream iss(raw);
    string line;
    while (getline(iss, line)) {
        string t = trim(line);
        if (t.empty() || !isdigit(static_cast<unsigned char>(t[0]))) continue;
        istringstream row(t);
        int reqId, binId, locId;
        if (row >> reqId >> binId >> locId) {
            if (!first) out << ",";
            first = false;
            out << "{\"requestId\":" << reqId
                << ",\"binId\":" << binId
                << ",\"locationId\":" << locId << "}";
        }
    }

    out << "]";
    return out.str();
}

static string parseHashTablesJson(CollectionManger& mgr) {
    string raw = captureStdout([&]() { mgr.DisplayHashTables(); });
    vector<vector<int>> binBuckets(17);
    vector<vector<int>> reqBuckets(17);

    int currentTable = 0; // 1 = bins, 2 = requests
    istringstream iss(raw);
    string line;
    while (getline(iss, line)) {
        if (line.find("Hash Table: Bins") != string::npos) {
            currentTable = 1;
            continue;
        }
        if (line.find("Hash Table: Requests") != string::npos) {
            currentTable = 2;
            continue;
        }
        if (currentTable == 0) continue;
        if (line.find("Bucket [") == string::npos) continue;

        size_t lb = line.find('[');
        size_t rb = line.find(']', lb);
        size_t colon = line.find(':', rb);
        if (lb == string::npos || rb == string::npos || colon == string::npos) continue;

        int bucketIdx = -1;
        try {
            bucketIdx = stoi(trim(line.substr(lb + 1, rb - lb - 1)));
        } catch (...) {
            continue;
        }
        if (bucketIdx < 0 || bucketIdx >= 17) continue;

        string rest = line.substr(colon + 1);
        if (rest.find("Empty") != string::npos) continue;

        size_t pos = 0;
        while ((pos = rest.find('[', pos)) != string::npos) {
            size_t close = rest.find(']', pos);
            if (close == string::npos) break;
            try {
                int key = stoi(trim(rest.substr(pos + 1, close - pos - 1)));
                if (currentTable == 1) binBuckets[bucketIdx].push_back(key);
                else reqBuckets[bucketIdx].push_back(key);
            } catch (...) {}
            pos = close + 1;
        }
    }

    auto serializeTable = [](const vector<vector<int>>& buckets) {
        ostringstream s;
        s << "[";
        for (size_t i = 0; i < buckets.size(); ++i) {
            if (i) s << ",";
            s << "{\"bucket\":" << i << ",\"keys\":[";
            for (size_t j = 0; j < buckets[i].size(); ++j) {
                if (j) s << ",";
                s << buckets[i][j];
            }
            s << "]}";
        }
        s << "]";
        return s.str();
    };

    return "{\"bins\":" + serializeTable(binBuckets) + ",\"requests\":" + serializeTable(reqBuckets) + "}";
}

static string serializeState(CollectionManger& mgr) {
    ostringstream out;
    out << "{";

    // Bins
    out << "\"bins\":[";
    const Bin* bins = mgr.getBins();
    int binCount = mgr.getBinCount();
    for (int i = 0; i < binCount; ++i) {
        if (i) out << ",";
        out << "{\"binId\":" << bins[i].BinId
            << ",\"location\":\"" << jsonEsc(bins[i].Location) << "\""
            << ",\"type\":\"" << jsonEsc(bins[i].type) << "\""
            << ",\"locationId\":" << bins[i].locationId << "}";
    }
    out << "],";

    // Requests
    out << "\"requests\":[";
    const CollectionRequest* requests = mgr.getRequests();
    int reqCount = mgr.getReqCount();
    for (int i = 0; i < reqCount; ++i) {
        if (i) out << ",";
        out << "{\"requestId\":" << requests[i].RequestId
            << ",\"binId\":" << requests[i].BinId
            << ",\"locationId\":" << requests[i].locationId
            << ",\"priority\":" << requests[i].priority
            << ",\"status\":\"" << jsonEsc(requests[i].status) << "\""
            << ",\"assignedTruckId\":" << requests[i].assignedTruckId << "}";
    }
    out << "],";

    // Trucks (circular linked list)
    out << "\"trucks\":[";
    const Truck* head = mgr.getTrucksHead();
    if (head != nullptr) {
        const Truck* p = head;
        bool first = true;
        int guard = 0;
        do {
            if (!first) out << ",";
            first = false;
            int truckBinId = binIdFromLocationId(mgr, p->locationId);
            out << "{\"truckId\":" << p->TruckId
                << ",\"driver\":\"" << jsonEsc(p->Driver) << "\""
                << ",\"status\":\"" << jsonEsc(p->status) << "\""
                << ",\"available\":" << (p->isAvailable ? "true" : "false")
                << ",\"locationId\":" << p->locationId
                << ",\"binId\":" << truckBinId << "}";
            p = p->next;
            guard++;
        } while (p != nullptr && p != head && guard < 200);
    }
    out << "],";

    out << "\"graph\":" << parseGraphJson(mgr) << ",";
    out << "\"heap\":" << parseHeapJson(mgr) << ",";
    out << "\"queue\":" << parseQueueJson(mgr) << ",";
    out << "\"hashTables\":" << parseHashTablesJson(mgr);

    out << "}";
    return out.str();
}

static string parseRouteExtra(const string& consoleOut) {
    vector<int> routeBins;
    int totalDistance = -1;
    int startBin = -1;
    int destBin = -1;

    istringstream iss(consoleOut);
    string line;
    while (getline(iss, line)) {
        if (line.find("Starting Bin :") != string::npos) {
            try { startBin = stoi(trim(line.substr(line.find(':') + 1))); } catch (...) {}
        } else if (line.find("Destination  :") != string::npos) {
            try { destBin = stoi(trim(line.substr(line.find(':') + 1))); } catch (...) {}
        } else if (line.find("Shortest Route:") != string::npos) {
            string rhs = line.substr(line.find(':') + 1);
            size_t pos = 0;
            while (pos < rhs.size()) {
                size_t arrow = rhs.find("->", pos);
                string tok = (arrow == string::npos) ? rhs.substr(pos) : rhs.substr(pos, arrow - pos);
                tok = trim(tok);
                if (!tok.empty()) {
                    try { routeBins.push_back(stoi(tok)); } catch (...) {}
                }
                if (arrow == string::npos) break;
                pos = arrow + 2;
            }
        } else if (line.find("Total Distance:") != string::npos) {
            try { totalDistance = stoi(trim(line.substr(line.find(':') + 1))); } catch (...) {}
        }
    }

    if (routeBins.empty()) return "null";

    ostringstream out;
    out << "{\"startBin\":" << startBin
        << ",\"destBin\":" << destBin
        << ",\"totalDistance\":" << totalDistance
        << ",\"route\":[";
    for (size_t i = 0; i < routeBins.size(); ++i) {
        if (i) out << ",";
        out << routeBins[i];
    }
    out << "]}";
    return out.str();
}

static string seedDemo(CollectionManger& mgr) {
    return captureStdout([&]() {
        mgr.AddBin(101, "Area A", "Plastic");
        mgr.AddBin(102, "Area B", "Paper");
        mgr.AddBin(103, "Area C", "Glass");
        mgr.AddBin(104, "Area D", "Metal");
        mgr.AddBin(105, "Area E", "Organic");

        mgr.AddRoad(101, 102, 5);
        mgr.AddRoad(102, 103, 3);
        mgr.AddRoad(101, 104, 8);
        mgr.AddRoad(104, 103, 2);
        mgr.AddRoad(103, 105, 4);
        mgr.AddRoad(104, 105, 10);

        mgr.InsertTruck(1, "Ali", true, 101);
        mgr.InsertTruck(2, "Ahmed", true, 103);
        mgr.InsertTruck(3, "Usman", true, 105);

        mgr.createRequest(1, 104, 5, "Pending");
        mgr.createRequest(2, 102, 4, "Pending");
    });
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unique_ptr<CollectionManger> manager = make_unique<CollectionManger>(25, 100);
    seedDemo(*manager);

    string line;
    while (getline(cin, line)) {
        line = trim(line);
        if (line.empty()) continue;

        vector<string> parts = splitTabs(line);
        string cmd = parts[0];

        if (cmd == "QUIT") {
            cout << "{\"ok\":true,\"action\":\"QUIT\"}" << endl;
            break;
        }

        bool ok = true;
        string err;
        string consoleOut;
        string extraJson = "null";

        if (cmd == "GET_STATE") {
            consoleOut = "";
        } else if (cmd == "RESET_DEMO") {
            manager = make_unique<CollectionManger>(25, 100);
            consoleOut = seedDemo(*manager);
        } else if (cmd == "RESET_EMPTY") {
            manager = make_unique<CollectionManger>(25, 100);
            consoleOut = "Initialized empty EcoSort workspace (max 25 bins, 100 requests).\n";
        } else if (cmd == "ADD_BIN" && parts.size() >= 4) {
            try {
                int id = stoi(parts[1]);
                string loc = parts[2];
                string type = parts[3];
                consoleOut = captureStdout([&]() { manager->AddBin(id, loc, type); });
            } catch (...) {
                ok = false; err = "Invalid parameters for ADD_BIN";
            }
        } else if (cmd == "ADD_ROAD" && parts.size() >= 4) {
            try {
                int b1 = stoi(parts[1]);
                int b2 = stoi(parts[2]);
                int dist = stoi(parts[3]);
                consoleOut = captureStdout([&]() { manager->AddRoad(b1, b2, dist); });
            } catch (...) {
                ok = false; err = "Invalid parameters for ADD_ROAD";
            }
        } else if (cmd == "INSERT_TRUCK" && parts.size() >= 5) {
            try {
                int id = stoi(parts[1]);
                string driver = parts[2];
                bool avail = (parts[3] == "1" || parts[3] == "true");
                int startBin = stoi(parts[4]);
                consoleOut = captureStdout([&]() { manager->InsertTruck(id, driver, avail, startBin); });
            } catch (...) {
                ok = false; err = "Invalid parameters for INSERT_TRUCK";
            }
        } else if (cmd == "CREATE_REQUEST" && parts.size() >= 4) {
            try {
                int reqId = stoi(parts[1]);
                int binId = stoi(parts[2]);
                int prio = stoi(parts[3]);
                string status = (parts.size() >= 5 && !parts[4].empty()) ? parts[4] : "Pending";
                consoleOut = captureStdout([&]() { manager->createRequest(reqId, binId, prio, status); });
            } catch (...) {
                ok = false; err = "Invalid parameters for CREATE_REQUEST";
            }
        } else if (cmd == "PROCESS_REQUEST" && parts.size() >= 2) {
            try {
                int reqId = stoi(parts[1]);
                consoleOut = captureStdout([&]() { manager->ProcessRequest(reqId); });
                extraJson = parseRouteExtra(consoleOut);
            } catch (...) {
                ok = false; err = "Invalid request ID";
            }
        } else if (cmd == "PROCESS_HIGHEST") {
            consoleOut = captureStdout([&]() { manager->ProcessHighestPriorityRequest(); });
            extraJson = parseRouteExtra(consoleOut);
        } else if (cmd == "COMPLETE_REQUEST" && parts.size() >= 2) {
            try {
                int reqId = stoi(parts[1]);
                consoleOut = captureStdout([&]() { manager->CompleteRequest(reqId); });
            } catch (...) {
                ok = false; err = "Invalid request ID";
            }
        } else if (cmd == "UPDATE_REQUEST_STATUS" && parts.size() >= 3) {
            try {
                int reqId = stoi(parts[1]);
                string st = parts[2];
                consoleOut = captureStdout([&]() { manager->UpdateRequestStatus(reqId, st); });
            } catch (...) {
                ok = false; err = "Invalid parameters for UPDATE_REQUEST_STATUS";
            }
        } else if (cmd == "FIND_BIN" && parts.size() >= 2) {
            try {
                int binId = stoi(parts[1]);
                Bin* b = nullptr;
                consoleOut = captureStdout([&]() { b = manager->findBinFast(binId); });
                if (b) {
                    int bucket = (binId < 0 ? -binId : binId) % 17;
                    ostringstream ex;
                    ex << "{\"found\":true,\"bucket\":" << bucket
                       << ",\"bin\":{\"binId\":" << b->BinId
                       << ",\"location\":\"" << jsonEsc(b->Location) << "\""
                       << ",\"type\":\"" << jsonEsc(b->type) << "\""
                       << ",\"locationId\":" << b->locationId << "}}";
                    extraJson = ex.str();
                } else {
                    int bucket = (binId < 0 ? -binId : binId) % 17;
                    extraJson = "{\"found\":false,\"bucket\":" + to_string(bucket) + "}";
                }
            } catch (...) {
                ok = false; err = "Invalid bin ID";
            }
        } else if (cmd == "FIND_REQUEST" && parts.size() >= 2) {
            try {
                int reqId = stoi(parts[1]);
                CollectionRequest* r = nullptr;
                consoleOut = captureStdout([&]() { r = manager->findRequestFast(reqId); });
                if (r) {
                    int bucket = (reqId < 0 ? -reqId : reqId) % 17;
                    ostringstream ex;
                    ex << "{\"found\":true,\"bucket\":" << bucket
                       << ",\"request\":{\"requestId\":" << r->RequestId
                       << ",\"binId\":" << r->BinId
                       << ",\"locationId\":" << r->locationId
                       << ",\"priority\":" << r->priority
                       << ",\"status\":\"" << jsonEsc(r->status) << "\""
                       << ",\"assignedTruckId\":" << r->assignedTruckId << "}}";
                    extraJson = ex.str();
                } else {
                    int bucket = (reqId < 0 ? -reqId : reqId) % 17;
                    extraJson = "{\"found\":false,\"bucket\":" + to_string(bucket) + "}";
                }
            } catch (...) {
                ok = false; err = "Invalid request ID";
            }
        } else if (cmd == "SHORTEST_DISTANCES" && parts.size() >= 2) {
            try {
                int sourceBinId = stoi(parts[1]);
                consoleOut = captureStdout([&]() { manager->DisplayShortestDistances(sourceBinId); });
                ostringstream ex;
                ex << "{\"sourceBinId\":" << sourceBinId << ",\"distances\":[";
                istringstream iss(consoleOut);
                string dline;
                bool first = true;
                while (getline(iss, dline)) {
                    if (dline.rfind("Bin ", 0) == 0) {
                        size_t colon = dline.find(':');
                        if (colon == string::npos) continue;
                        int bid = stoi(trim(dline.substr(4, colon - 4)));
                        string val = trim(dline.substr(colon + 1));
                        if (!first) ex << ",";
                        first = false;
                        if (val == "Not Reachable") {
                            ex << "{\"binId\":" << bid << ",\"distance\":null,\"reachable\":false}";
                        } else {
                            ex << "{\"binId\":" << bid << ",\"distance\":" << stoi(val) << ",\"reachable\":true}";
                        }
                    }
                }
                ex << "]}";
                extraJson = ex.str();
            } catch (...) {
                ok = false; err = "Invalid source bin ID";
            }
        } else {
            ok = false;
            err = "Unknown or malformed command: " + cmd;
        }

        string stateJson = serializeState(*manager);
        cout << "{\"ok\":" << (ok ? "true" : "false")
             << ",\"action\":\"" << jsonEsc(cmd) << "\""
             << ",\"error\":\"" << jsonEsc(err) << "\""
             << ",\"console\":\"" << jsonEsc(consoleOut) << "\""
             << ",\"extra\":" << extraJson
             << ",\"state\":" << stateJson
             << "}" << endl;
    }

    return 0;
}
