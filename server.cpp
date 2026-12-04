
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>

#include "httplib.h"
#include "Linked_List.h"

using namespace std;

static CollectionManger manager(10, 10);

// Escape special characters for JSON
static string esc(const string& s) {
    string out;

    for (char c : s) {
        switch (c) {
        case '"':
            out += "\\\"";
            break;

        case '\\':
            out += "\\\\";
            break;

        case '\n':
            out += "\\n";
            break;

        case '\r':
            out += "\\r";
            break;

        default:
            out += c;
        }
    }

    return out;
}

// Convert bins into JSON
static string binsJson() {
    string s = "[";

    const Bin* bins = manager.getBins();

    for (int i = 0; i < manager.getBinCount(); ++i) {
        if (i) s += ",";

        s += "{\"binId\":" + to_string(bins[i].BinId) +
             ",\"location\":\"" + esc(bins[i].Location) +
             "\",\"type\":\"" + esc(bins[i].type) + "\"}";
    }

    s += "]";
    return s;
}

// Convert requests into JSON
static string requestsJson() {
    string s = "[";

    const CollectionRequest* requests = manager.getRequests();

    for (int i = 0; i < manager.getReqCount(); ++i) {
        if (i) s += ",";

        s += "{\"requestId\":" + to_string(requests[i].RequestId) +
             ",\"binId\":" + to_string(requests[i].BinId) +
             ",\"priority\":" + to_string(requests[i].priority) +
             ",\"status\":\"" + esc(requests[i].status) + "\"" +
             ",\"assignedTruckId\":" +
             to_string(requests[i].assignedTruckId) + "}";
    }

    s += "]";
    return s;
}

// Convert trucks into JSON
static string trucksJson() {
    string s = "[";
    bool first = true;

    for (const Truck* p = manager.getTrucksHead();
         p != nullptr;
         p = p->next) {

        if (!first) s += ",";
        first = false;

        s += "{\"truckId\":" + to_string(p->TruckId) +
             ",\"driver\":\"" + esc(p->Driver) + "\"" +
             ",\"available\":" + (p->isAvailable ? "true" : "false") +
             ",\"locationId\":" + to_string(p->locationId) + "}";
    }

    s += "]";
    return s;
}

// API data handler
static void getData(
    const httplib::Request&,
    httplib::Response& res
) {
    string body =
        "{\"bins\":" + binsJson() +
        ",\"requests\":" + requestsJson() +
        ",\"trucks\":" + trucksJson() + "}";

    res.set_content(body, "application/json");
}

int main() {

    httplib::Server srv;

    // Serve frontend HTML
    srv.Get("/", [](const httplib::Request&, httplib::Response& res) {

        ifstream f("./frontend/EcoSort.html", ios::binary);

        if (!f) {
            res.status = 404;
            res.set_content("EcoSort.html not found", "text/plain");
            return;
        }

        stringstream ss;
        ss << f.rdbuf();

        res.set_content(ss.str(), "text/html");
    });

    // Backend API
    srv.Get("/api/data", getData);

    // Serve static frontend assets
    srv.Get(R"(/(.*))",
        [](const httplib::Request& req, httplib::Response& res) {

            string path = "./frontend" + req.matches[1].str();

            ifstream f(path, ios::binary);

            if (!f) {
                res.status = 404;
                res.set_content("Not found", "text/plain");
                return;
            }

            stringstream ss;
            ss << f.rdbuf();

            string mime = "application/octet-stream";

            if (path.find(".html") != string::npos)
                mime = "text/html";

            else if (path.find(".css") != string::npos)
                mime = "text/css";

            else if (path.find(".js") != string::npos)
                mime = "application/javascript";

            else if (path.find(".png") != string::npos)
                mime = "image/png";

            else if (path.find(".jpg") != string::npos ||
                     path.find(".jpeg") != string::npos)
                mime = "image/jpeg";

            else if (path.find(".svg") != string::npos)
                mime = "image/svg+xml";

            res.set_content(ss.str(), mime);
        });

    cout << "EcoSort backend running at http://localhost:8080\n";

    return srv.listen("localhost", 8080) ? 0 : 1;
}
