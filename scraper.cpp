#include <iostream>
#include <string>
#include <regex>
#include <curl/curl.h>
#include <fstream>
#include <thread>
#include <chrono>

using namespace std;

// --- Custom Dynamic Array ---
class ArrayList {
private:
    string* data;
    int capacity;
    int length;

public:
    ArrayList(int initCap = 10) {
        capacity = initCap;
        length = 0;
        data = new string[capacity];
    }

    void add(const string& value) {
        if (length >= capacity) {
            capacity *= 2;
            string* newData = new string[capacity];
            for (int i = 0; i < length; i++) newData[i] = data[i];
            delete[] data;
            data = newData;
        }
        data[length++] = value;
    }

    string get(int index) const {
        return data[index];
    }

    int size() const { return length; }

    ~ArrayList() {
        delete[] data;
    }
};

// --- Custom Queue ---
class Queue {
private:
    struct Node {
        string value;
        Node* next;
    };
    Node* front;
    Node* rear;

public:
    Queue() : front(nullptr), rear(nullptr) {}

    void push(const string& val) {
        Node* temp = new Node{val, nullptr};
        if (!rear) front = rear = temp;
        else {
            rear->next = temp;
            rear = temp;
        }
    }

    string pop() {
        if (!front) return "";
        Node* temp = front;
        string val = temp->value;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
        return val;
    }

    bool empty() const {
        return front == nullptr;
    }

    ~Queue() {
        while (!empty()) pop();
    }
};

// --- Custom Visited List ---
class VisitedList {
private:
    ArrayList visited;
public:
    bool contains(const string& url) {
        for (int i = 0; i < visited.size(); ++i) {
            if (visited.get(i) == url) return true;
        }
        return false;
    }

    void add(const string& url) {
        if (!contains(url)) visited.add(url);
    }
};

// --- Curl Write Callback ---
size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

// --- Struct for scraped data ---
struct PageData {
    string url;
    string title;
    string description;
    ArrayList headers;
};

// --- Extractors ---
string extractTitle(const string& html) {
    regex titleRegex("<title>(.*?)</title>");
    smatch match;
    return regex_search(html, match, titleRegex) ? match[1].str() : "No title found";
}

string extractMetaDescription(const string& html) {
    regex metaRegex("<meta\\s+name=\"description\"\\s+content=\"(.*?)\".*?>");
    smatch match;
    return regex_search(html, match, metaRegex) ? match[1].str() : "No description found";
}

ArrayList extractHeaders(const string& html) {
    ArrayList headers;
    regex headerRegex("<h[1-6]>(.*?)</h[1-6]>");
    smatch match;
    string::const_iterator start(html.cbegin());

    while (regex_search(start, html.cend(), match, headerRegex)) {
        headers.add(match[1].str());
        start = match.suffix().first;
    }
    return headers;
}

ArrayList extractLinks(const string& html) {
    ArrayList links;
    regex linkRegex("<a\\s+(?:[^>]*?\\s+)?href=\"([^\"]*)\"");
    smatch match;
    string::const_iterator start(html.cbegin());

    while (regex_search(start, html.cend(), match, linkRegex)) {
        links.add(match[1].str());
        start = match.suffix().first;
    }
    return links;
}

// --- Save to CSV ---
void saveToCSV(const PageData& data) {
    ofstream out("scraped_data.csv", ios::app);
    if (out.is_open()) {
        out << data.url << "," << data.title << "," << data.description << ",\"";
        for (int i = 0; i < data.headers.size(); ++i)
            out << data.headers.get(i) << " ";
        out << "\"\n";
        out.close();
    }
}

// --- URL resolver ---
string resolveURL(const string& baseURL, const string& relativeURL) {
    if (relativeURL.find("http://") == 0 || relativeURL.find("https://") == 0)
        return relativeURL;
    if (relativeURL.empty()) return baseURL;

    if (relativeURL[0] == '/') {
        size_t pos = baseURL.find("://") + 3;
        return baseURL.substr(0, baseURL.find("/", pos)) + relativeURL;
    } else {
        size_t lastSlash = baseURL.find_last_of('/');
        return baseURL.substr(0, lastSlash + 1) + relativeURL;
    }
}

// --- Main crawler logic ---
void crawlWebsite(const string& startUrl) {
    Queue urlQueue;
    VisitedList visited;
    urlQueue.push(startUrl);
    visited.add(startUrl);

    CURL* curl = curl_easy_init();
    if (!curl) {
        cerr << "CURL init failed\n";
        return;
    }

    while (!urlQueue.empty()) {
        string url = urlQueue.pop();

        string html;
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &html);

        CURLcode res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            cerr << "Curl failed for " << url << endl;
            continue;
        }

        // Extract page data
        PageData page{url, extractTitle(html), extractMetaDescription(html), extractHeaders(html)};
        saveToCSV(page);

        // Add new links
        ArrayList links = extractLinks(html);
        for (int i = 0; i < links.size(); ++i) {
            string full = resolveURL(url, links.get(i));
            if (!visited.contains(full)) {
                visited.add(full);
                urlQueue.push(full);
            }
        }

        this_thread::sleep_for(chrono::seconds(2));
    }

    curl_easy_cleanup(curl);
}

// --- Main Function ---
int main() {
    string startUrl = "example.com";
    crawlWebsite(startUrl);
    return 0;
}
