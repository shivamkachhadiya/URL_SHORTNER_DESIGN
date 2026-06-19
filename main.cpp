#include <iostream>
#include<string>
#include<cstdint>
#include <unordered_map>
#include<algorithm>
using namespace std;

struct UrlRecord {
    string shortCode;
    string longUrl;
    uint64_t clickCount;
};

class Base62Encoder {
private:
    static constexpr const char *ALPHABET = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";

public:
    static string encode(uint64_t id);

    static uint64_t decode(const string &shortCode);
};

class UrlShortener {
private:
    uint64_t nextId;
    unordered_map<string, UrlRecord> storage;

public:
    UrlShortener() : nextId(1) {
    }

    string shorten(const string &longUrl);
    //resolve
    string resolve(const string& shortCode);
    //analysis
    uint64_t getClickCount(const string& shortCode) const;
};

string Base62Encoder::encode(uint64_t id) {
    if (id == 0) {
        return "0";
    }
    string result;
    while (id > 0) {
        uint64_t remainder = id % 62;
        result.push_back(ALPHABET[remainder]);
        id /= 62;
    }
    reverse(result.begin(), result.end());
    return result;
}

uint64_t Base62Encoder::decode(const string &shortCode) {
    uint64_t result = 0;
    for (char ch: shortCode) {
        result *= 62;
        if (ch >= '0' && ch <= '9') {
            result += ch - '0';
        } else if (ch >= 'a' && ch <= 'z') {
            result += ch - 'a' + 10;
        } else {
            result += ch - 'A' + 36;
        }
    }
    return result;
}

string UrlShortener::shorten(const string &longUrl) {
    uint64_t id = nextId++;
    string shortCode = Base62Encoder::encode(id);
    UrlRecord record;
    record.shortCode = shortCode;
    record.longUrl = longUrl;
    record.clickCount = 0;

    storage[shortCode] = record;
    return shortCode;
}

string UrlShortener::resolve(const string &shortCode) {
    auto it=storage.find(shortCode);
    if (it==storage.end()) {
        return "";
    }
    it->second.clickCount++;
    return it->second.longUrl;
//     storage
//
// "1"
//   -> google.com
//   -> clicks = 0
//
// "2"
//   -> amazon.com
//   -> clicks = 0
}

uint64_t UrlShortener::getClickCount(const string &shortCode) const {
    auto it=storage.find(shortCode);
    if (it==storage.end()) {
        return 0;
    }
    return it->second.clickCount;
}

int main()
{
    UrlShortener service;

    string code1 = service.shorten("https://google.com");
    string code2 = service.shorten("https://amazon.com");

    cout << "Google Code : " << code1 << '\n';
    cout << "Amazon Code : " << code2 << '\n';

    cout << '\n';

    cout << service.resolve(code1) << '\n';
    cout << service.resolve(code1) << '\n';
    cout << service.resolve(code2) << '\n';

    cout << '\n';

    cout << "Google Clicks : "
         << service.getClickCount(code1)
         << '\n';

    cout << "Amazon Clicks : "
         << service.getClickCount(code2)
         << '\n';

    return 0;
}