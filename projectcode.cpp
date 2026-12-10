#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <algorithm>
#include <numeric>
#include <memory>
#include <stdexcept>
#include <climits>
#include <cctype>
#include <cmath>
using namespace std;

const string TEXT_FILE = "agri_rental_data.txt";
const string BINARY_FILE = "agri_rental_backup.bin";
const string FILE_TAG = "AGRI3";
const unsigned int BIN_MAGIC = 0x41475233;
const int MAX_ID = 999999;
const int MAX_CAPACITY = 1000;
const double MAX_RATE = 100000.0;
const double MAX_DAMAGE = 1000000.0;
const int MAX_BOOKING_DAYS = 365;
const int MAX_RECORDS = 100000;
const double EPS = 0.005;

struct InputEnded : runtime_error {
    InputEnded() : runtime_error("Input stream closed") {}
};

inline bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}

inline double money(double v) {
    return round(v * 100.0) / 100.0;
}

inline bool validPhone(const string& p) {
    return p.size() == 10 && p[0] >= '6' &&
           all_of(p.begin(), p.end(), [](unsigned char c) { return isdigit(c); });
}

const int DAYS_IN_MONTH[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

struct Date {
    int d = 1;
    int m = 1;
    int y = 2000;

    bool valid() const {
        if (y < 2000 || y > 2100 || m < 1 || m > 12 || d < 1) {
            return false;
        }
        int dim = DAYS_IN_MONTH[m - 1] + ((m == 2 && isLeap(y)) ? 1 : 0);
        return d <= dim;
    }

    long long value() const {
        int yy = y - (m <= 2 ? 1 : 0);
        long long era = yy / 400;
        long long yoe = yy - era * 400;
        long long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
        long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
        return era * 146097 + doe;
    }

    string str() const {
        ostringstream o;
        o << setfill('0') << setw(2) << d << '/' << setw(2) << m << '/' << y;
        return o.str();
    }
};

long long operator-(const Date& a, const Date& b) {
    return a.value() - b.value();
}

bool operator<(const Date& a, const Date& b) {
    return a.value() < b.value();
}

bool operator<=(const Date& a, const Date& b) {
    return a.value() <= b.value();
}

ostream& operator<<(ostream& o, const Date& dt) {
    return o << dt.str();
}

string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) {
        return "";
    }
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

string lower(string s) {
    for (char& c : s) {
        c = (char)tolower((unsigned char)c);
    }
    return s;
}

string readLine(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) {
        throw InputEnded();
    }
    return trim(s);
}

string readText(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (s.empty()) {
            cout << "  Error: this field is mandatory and cannot be blank.\n";
            continue;
        }
        if (s.find('|') != string::npos) {
            cout << "  Error: the '|' character is not allowed.\n";
            continue;
        }
        if (s.size() > 100) {
            cout << "  Error: maximum 100 characters.\n";
            continue;
        }
        return s;
    }
}

int readInt(const string& prompt, int lo = INT_MIN, int hi = INT_MAX) {
    while (true) {
        string s = readLine(prompt);
        if (s.empty()) {
            cout << "  Error: a value is required.\n";
            continue;
        }
        try {
            size_t pos;
            long long v = stoll(s, &pos);
            if (pos != s.size()) {
                throw invalid_argument("trailing characters");
            }
            if (v < lo || v > hi) {
                cout << "  Error: value must be between " << lo << " and " << hi << ".\n";
                continue;
            }
            return (int)v;
        } catch (const invalid_argument&) {
            cout << "  Error: please enter a whole number.\n";
        } catch (const out_of_range&) {
            cout << "  Error: number is too large.\n";
        }
    }
}

double readDouble(const string& prompt, double lo, double hi) {
    while (true) {
        string s = readLine(prompt);
        if (s.empty()) {
            cout << "  Error: a value is required.\n";
            continue;
        }
        try {
            size_t pos;
            double v = stod(s, &pos);
            if (pos != s.size() || !isfinite(v)) {
                throw invalid_argument("bad number");
            }
            v = money(v);
            if (v < lo || v > hi) {
                cout << "  Error: value must be between " << fixed << setprecision(2)
                     << lo << " and " << hi << ".\n";
                continue;
            }
            return v;
        } catch (const invalid_argument&) {
            cout << "  Error: please enter a valid number.\n";
        } catch (const out_of_range&) {
            cout << "  Error: number is out of range.\n";
        }
    }
}

Date readDate(const string& label) {
    while (true) {
        string s = readLine(label + " (dd/mm/yyyy): ");
        if (s.empty()) {
            cout << "  Error: date is required.\n";
            continue;
        }
        for (char& c : s) {
            if (c == '/' || c == '-') {
                c = ' ';
            }
        }
        istringstream in(s);
        Date dt;
        string extra;
        if (!(in >> dt.d >> dt.m >> dt.y) || (in >> extra)) {
            cout << "  Error: use the format dd/mm/yyyy.\n";
            continue;
        }
        if (!dt.valid()) {
            cout << "  Error: not a valid calendar date (years 2000-2100).\n";
            continue;
        }
        return dt;
    }
}

string readOption(const string& prompt, const string options[], int n) {
    while (true) {
        string s = lower(readLine(prompt));
        if (s.empty()) {
            cout << "  Error: a value is required.\n";
            continue;
        }
        for (int i = 0; i < n; ++i) {
            if (lower(options[i]) == s) {
                return options[i];
            }
        }
        cout << "  Error: choose one of: ";
        for (int i = 0; i < n; ++i) {
            cout << options[i] << (i + 1 < n ? ", " : ".\n");
        }
    }
}

void printLine(char ch = '-', int n = 64) {
    cout << string(n, ch) << '\n';
}

void printLine(const string& title) {
    printLine('=');
    cout << "  " << title << '\n';
    printLine('=');
}

const string EQUIP_STATUS[4] = {"Available", "Rented", "Maintenance", "Retired"};

const bool EQUIP_TRANSITION[4][4] = {
    {false, false, true, true},
    {false, false, false, false},
    {true, false, false, true},
    {false, false, false, false}
};

const string CONDITIONS[4] = {"Good", "Average", "Poor", "Damaged"};
const string METHODS[3] = {"Cash", "UPI", "Card"};
const string BOOKING_STATUS[6] = {"Pending", "Booked", "Returned", "Closed", "Cancelled", "Rejected"};

int equipStatusIndex(const string& s) {
    for (int i = 0; i < 4; ++i) {
        if (EQUIP_STATUS[i] == s) {
            return i;
        }
    }
    return -1;
}

class Record {
protected:
    int id;
    static int liveObjects;

public:
    explicit Record(int i = 0) : id(i) {
        ++liveObjects;
    }

    Record(const Record& r) : id(r.id) {
        ++liveObjects;
    }

    Record& operator=(const Record&) = default;

    virtual ~Record() {
        --liveObjects;
    }

    int getId() const { return id; }

    bool operator==(int otherId) const {
        return id == otherId;
    }

    virtual void display() const = 0;
    virtual string kind() const = 0;

    static int objectsInMemory() {
        return liveObjects;
    }
};

int Record::liveObjects = 0;

class Equipment : public Record {
    string name;
    string type;
    int capacity;
    double rate;
    string condition;
    string status;

public:
    Equipment()
        : Record(0), name(""), type(""), capacity(1), rate(1.0),
          condition("Good"), status("Available") {}

    Equipment(int i, const string& n, const string& t, int cap, double r,
              const string& cond = "Good", const string& st = "Available")
        : Record(i), name(n), type(t), capacity(cap), rate(r),
          condition(cond), status(st) {}

    Equipment(const Equipment& e)
        : Record(e), name(e.name), type(e.type), capacity(e.capacity), rate(e.rate),
          condition(e.condition), status(e.status) {}

    Equipment& operator=(const Equipment&) = default;

    ~Equipment() override {}

    string getName() const { return name; }
    string getType() const { return type; }
    int getCapacity() const { return capacity; }
    double getRate() const { return rate; }
    string getCondition() const { return condition; }
    string getStatus() const { return status; }

    void setStatus(const string& status) {
        this->status = status;
    }

    void setCondition(const string& condition) {
        this->condition = condition;
    }

    Equipment& update(const string& name, const string& type, int capacity,
                      double rate, const string& condition) {
        this->name = name;
        this->type = type;
        this->capacity = capacity;
        this->rate = rate;
        this->condition = condition;
        return *this;
    }

    void display() const override {
        cout << "Equipment " << id << " | " << name << " | " << type
             << " | Capacity " << capacity
             << " | Rs." << fixed << setprecision(2) << rate << "/day | "
             << condition << " | " << status << '\n';
    }

    string kind() const override {
        return "Equipment";
    }

    bool operator<(const Equipment& o) const {
        return rate < o.rate;
    }

    friend ostream& operator<<(ostream& out, const Equipment& e) {
        return out << e.id << " - " << e.name << " (" << e.type << ")";
    }
};

class Customer : public Record {
    string name;
    string phone;
    string village;

public:
    Customer() : Record(0) {}

    Customer(int i, const string& n, const string& p, const string& v)
        : Record(i), name(n), phone(p), village(v) {}

    ~Customer() override {}

    string getName() const { return name; }
    string getPhone() const { return phone; }
    string getVillage() const { return village; }

    Customer& update(const string& name, const string& phone, const string& village) {
        this->name = name;
        this->phone = phone;
        this->village = village;
        return *this;
    }

    void display() const override {
        cout << "Customer " << id << " | " << name << " | Ph " << phone
             << " | " << village << '\n';
    }

    string kind() const override {
        return "Customer";
    }
};

class Billing;

class Booking : public Record {
    int cid;
    int eid;
    int reqCap;
    Date start;
    Date end;
    string purpose;
    string status;
    double rent;
    double late;
    double damage;

public:
    Booking(int i = 0, int c = 0, int e = 0, Date s = Date(), Date t = Date(), int rc = 1,
            const string& p = "", const string& st = "Pending",
            double r = 0, double l = 0, double d = 0)
        : Record(i), cid(c), eid(e), reqCap(rc), start(s), end(t), purpose(p),
          status(st), rent(r), late(l), damage(d) {}

    ~Booking() override {}

    int getCustomerId() const { return cid; }
    int getEquipmentId() const { return eid; }
    int getRequiredCapacity() const { return reqCap; }
    Date getStart() const { return start; }
    Date getEnd() const { return end; }
    string getPurpose() const { return purpose; }
    string getStatus() const { return status; }
    double getRent() const { return rent; }
    double getLate() const { return late; }
    double getDamage() const { return damage; }

    int days() const {
        return (int)(end - start) + 1;
    }

    double getTotal() const {
        return money(rent + late + damage);
    }

    void setStatus(const string& status) {
        this->status = status;
    }

    void reschedule(Date s, Date t, int rc, const string& p, double r) {
        start = s;
        end = t;
        reqCap = rc;
        purpose = p;
        rent = r;
    }

    void display() const override {
        cout << "Booking " << id << " | Cust " << cid << " | Equip " << eid
             << " | " << start << " -> " << end << " (" << days() << " d)"
             << " | Need " << reqCap << " | " << purpose << " | " << status
             << " | Rent " << fixed << setprecision(2) << rent
             << " Late " << late << " Damage " << damage
             << " | Total Rs." << getTotal() << '\n';
    }

    string kind() const override {
        return "Booking";
    }

    friend class Billing;
};

class Billing {
public:
    static void applyReturnCharges(Booking& b, double late, double damage) {
        b.late = money(late);
        b.damage = money(damage);
    }

    static double balance(const Booking& b, double paid) {
        return money(b.rent + b.late + b.damage - paid);
    }
};

class Payment : public Record {
    int bid;
    double amount;
    string method;

public:
    Payment(int i = 0, int b = 0, double a = 0, const string& m = "Cash")
        : Record(i), bid(b), amount(a), method(m) {}

    ~Payment() override {}

    int getBookingId() const { return bid; }
    double getAmount() const { return amount; }
    string getMethod() const { return method; }

    void display() const override {
        cout << "Payment " << id << " | Booking " << bid << " | Rs."
             << fixed << setprecision(2) << amount << " | " << method << '\n';
    }

    string kind() const override {
        return "Payment";
    }
};

class Maintenance : public Record {
    int eid;
    Date date;
    string note;
    string status;

public:
    Maintenance(int i = 0, int e = 0, Date d = Date(), const string& n = "",
                const string& s = "Scheduled")
        : Record(i), eid(e), date(d), note(n), status(s) {}

    ~Maintenance() override {}

    int getEquipmentId() const { return eid; }
    Date getDate() const { return date; }
    string getNote() const { return note; }
    string getStatus() const { return status; }

    void complete() {
        status = "Completed";
    }

    void display() const override {
        cout << "Maintenance " << id << " | Equip " << eid << " | " << date
             << " | " << note << " | " << status << '\n';
    }

    string kind() const override {
        return "Maintenance";
    }
};

class ChargePolicy {
public:
    virtual double lateCharge(double rate, int days) const = 0;
    virtual string name() const = 0;
    virtual ~ChargePolicy() {}
};

class StandardCharge : public ChargePolicy {
public:
    double lateCharge(double rate, int days) const override {
        return rate * days;
    }

    string name() const override {
        return "Standard (1x daily rate)";
    }
};

class PeakSeasonCharge : public ChargePolicy {
public:
    double lateCharge(double rate, int days) const override {
        return rate * days * 1.5;
    }

    string name() const override {
        return "Peak season (1.5x daily rate)";
    }
};

template <class T>
class Repository {
    vector<T> items;
    set<int> ids;

public:
    bool exists(int id) const {
        return ids.count(id) > 0;
    }

    const set<int>& idSet() const {
        return ids;
    }

    int nextId() const {
        return ids.empty() ? 1 : *ids.rbegin() + 1;
    }

    void add(const T& item) {
        if (item.getId() < 1 || item.getId() > MAX_ID) {
            throw invalid_argument("ID out of range: " + to_string(item.getId()));
        }
        if (exists(item.getId())) {
            throw invalid_argument("Duplicate ID: " + to_string(item.getId()));
        }
        items.push_back(item);
        ids.insert(item.getId());
    }

    T* find(int id) {
        typename vector<T>::iterator it = std::find(items.begin(), items.end(), id);
        if (it == items.end()) {
            return nullptr;
        }
        return &*it;
    }

    vector<T>& all() { return items; }
    const vector<T>& all() const { return items; }
    size_t size() const { return items.size(); }
    bool empty() const { return items.empty(); }

    void clear() {
        items.clear();
        ids.clear();
    }
};

template <class T>
void showRecords(const vector<T>& v, const string& emptyMsg = "No records found.") {
    if (v.empty()) {
        cout << emptyMsg << '\n';
        return;
    }
    for (typename vector<T>::const_iterator it = v.begin(); it != v.end(); ++it) {
        it->display();
    }
}

template <class T>
double recursiveTotal(const vector<T>& v, size_t i = 0) {
    if (i >= v.size()) {
        return 0.0;
    }
    return v[i].getAmount() + recursiveTotal(v, i + 1);
}

template <class T>
void printValue(const string& label, const T& v) {
    cout << "  " << left << setw(24) << label << right << ": " << v << '\n';
}

template <>
void printValue<double>(const string& label, const double& v) {
    cout << "  " << left << setw(24) << label << right << ": Rs."
         << fixed << setprecision(2) << v << '\n';
}

Repository<Equipment> equipment;
Repository<Customer> customers;
Repository<Booking> bookings;
Repository<Payment> payments;
list<Maintenance> maintenanceList;
set<int> maintenanceIds;
map<int, double> paidTotals;
queue<int> pendingQueue;
stack<string> activityLog;

void logActivity(const string& s) {
    activityLog.push(s);
}

double paidFor(int bid) {
    map<int, double>::const_iterator it = paidTotals.find(bid);
    if (it == paidTotals.end()) {
        return 0.0;
    }
    return it->second;
}

double balanceOf(const Booking& b) {
    if (b.getStatus() == "Cancelled" || b.getStatus() == "Rejected") {
        return 0.0;
    }
    return Billing::balance(b, paidFor(b.getId()));
}

bool available(int eid, Date s, Date e, int ignoreId = -1) {
    for (const Booking& b : bookings.all()) {
        if (b.getEquipmentId() == eid && b.getStatus() == "Booked" && b.getId() != ignoreId &&
            s <= b.getEnd() && b.getStart() <= e) {
            return false;
        }
    }
    return true;
}

bool hasActiveBooking(int eid) {
    long n = count_if(bookings.all().begin(), bookings.all().end(), [eid](const Booking& b) {
        return b.getEquipmentId() == eid && b.getStatus() == "Booked";
    });
    return n > 0;
}

void refreshEquipmentStatus(Equipment& e) {
    if (e.getStatus() == "Maintenance" || e.getStatus() == "Retired") {
        return;
    }
    e.setStatus(hasActiveBooking(e.getId()) ? "Rented" : "Available");
}

int readNewId(const string& label, int next, const set<int>& used) {
    int id = readInt(label + " ID (0 = auto-assign " + to_string(next) + "): ", 0, MAX_ID);
    if (id == 0) {
        id = next;
    }
    if (used.count(id)) {
        cout << "Error: " << label << " ID " << id << " already exists. Duplicate rejected.\n";
        return -1;
    }
    return id;
}

bool matches(const Equipment& e, const string& key) {
    string k = lower(key);
    return lower(e.getName()).find(k) != string::npos ||
           lower(e.getType()).find(k) != string::npos;
}

bool matches(const Customer& c, const string& key) {
    string k = lower(key);
    return lower(c.getName()).find(k) != string::npos ||
           c.getPhone().find(k) != string::npos ||
           lower(c.getVillage()).find(k) != string::npos;
}

void addEquipment() {
    int id = readNewId("Equipment", equipment.nextId(), equipment.idSet());
    if (id < 0) {
        return;
    }
    string name = readText("Name: ");
    string type = readText("Type/Category (Tractor, Harvester, Pump...): ");
    int cap = readInt("Capacity (1-" + to_string(MAX_CAPACITY) + "): ", 1, MAX_CAPACITY);
    double rate = readDouble("Daily rental rate (Rs.): ", 0.01, MAX_RATE);
    string cond = readOption("Condition (Good/Average/Poor/Damaged): ", CONDITIONS, 4);
    string status = (cond == "Damaged") ? "Maintenance" : "Available";
    equipment.add(Equipment(id, name, type, cap, rate, cond, status));
    logActivity("Added equipment " + to_string(id));
    cout << "Equipment saved with ID " << id << " (status " << status << ").\n";
}

void searchEquipment() {
    int c = readInt("Search by: 1 ID  2 Name/Type keyword  3 Status : ");
    if (c == 1) {
        int id = readInt("Equipment ID: ", 1, MAX_ID);
        Equipment* e = equipment.find(id);
        if (e) {
            e->display();
        } else {
            cout << "Equipment " << id << " not found.\n";
        }
    } else if (c == 2) {
        string k = readText("Keyword: ");
        int n = 0;
        for (const Equipment& e : equipment.all()) {
            if (matches(e, k)) {
                e.display();
                ++n;
            }
        }
        if (!n) {
            cout << "No equipment matches \"" << k << "\".\n";
        }
    } else if (c == 3) {
        string st = readOption("Status (Available/Rented/Maintenance/Retired): ", EQUIP_STATUS, 4);
        int n = 0;
        for (const Equipment& e : equipment.all()) {
            if (e.getStatus() == st) {
                e.display();
                ++n;
            }
        }
        if (!n) {
            cout << "No equipment with status " << st << ".\n";
        }
    } else {
        cout << "Invalid search option.\n";
    }
}

void modifyEquipment() {
    int id = readInt("Equipment ID: ", 1, MAX_ID);
    Equipment* e = equipment.find(id);
    if (!e) {
        cout << "Equipment " << id << " not found.\n";
        return;
    }
    e->display();
    string name = readText("New name: ");
    string type = readText("New type/category: ");
    int cap = readInt("New capacity (1-" + to_string(MAX_CAPACITY) + "): ", 1, MAX_CAPACITY);
    int needed = 0;
    for (const Booking& b : bookings.all()) {
        if (b.getEquipmentId() == id &&
            (b.getStatus() == "Booked" || b.getStatus() == "Pending")) {
            needed = max(needed, b.getRequiredCapacity());
        }
    }
    if (cap < needed) {
        cout << "Error: open bookings need capacity " << needed << ". Update rejected.\n";
        return;
    }
    double rate = readDouble("New daily rate (Rs.): ", 0.01, MAX_RATE);
    string cond = readOption("Condition (Good/Average/Poor/Damaged): ", CONDITIONS, 4);
    e->update(name, type, cap, rate, cond);
    logActivity("Modified equipment " + to_string(id));
    cout << "Equipment updated:\n";
    e->display();
}

void changeEquipmentStatus() {
    int id = readInt("Equipment ID: ", 1, MAX_ID);
    Equipment* e = equipment.find(id);
    if (!e) {
        cout << "Equipment " << id << " not found.\n";
        return;
    }
    string to = readOption("New status (Available/Maintenance/Retired): ", EQUIP_STATUS, 4);
    int f = equipStatusIndex(e->getStatus());
    int t = equipStatusIndex(to);
    if (f < 0 || t < 0 || !EQUIP_TRANSITION[f][t]) {
        cout << "Invalid status transition: " << e->getStatus() << " -> " << to
             << " is not allowed.\n";
        return;
    }
    e->setStatus(to);
    logActivity("Equipment " + to_string(id) + " status -> " + to);
    cout << "Status updated: " << EQUIP_STATUS[f] << " -> " << to << ".\n";
}

void addCustomer() {
    int id = readNewId("Customer", customers.nextId(), customers.idSet());
    if (id < 0) {
        return;
    }
    string name = readText("Name: ");
    string phone = readText("Phone (10 digits): ");
    if (!validPhone(phone)) {
        cout << "Error: phone must be 10 digits starting with 6-9. Registration rejected.\n";
        return;
    }
    string village = readText("Village/Address: ");
    customers.add(Customer(id, name, phone, village));
    logActivity("Registered customer " + to_string(id));
    cout << "Customer registered with ID " << id << ".\n";
}

void searchCustomer() {
    int c = readInt("Search by: 1 ID  2 Name/Phone/Village keyword : ");
    if (c == 1) {
        int id = readInt("Customer ID: ", 1, MAX_ID);
        Customer* cu = customers.find(id);
        if (cu) {
            cu->display();
        } else {
            cout << "Customer " << id << " not found.\n";
        }
    } else if (c == 2) {
        string k = readText("Keyword: ");
        int n = 0;
        for (const Customer& cu : customers.all()) {
            if (matches(cu, k)) {
                cu.display();
                ++n;
            }
        }
        if (!n) {
            cout << "No customer matches \"" << k << "\".\n";
        }
    } else {
        cout << "Invalid search option.\n";
    }
}

void modifyCustomer() {
    int id = readInt("Customer ID: ", 1, MAX_ID);
    Customer* cu = customers.find(id);
    if (!cu) {
        cout << "Customer " << id << " not found.\n";
        return;
    }
    cu->display();
    string name = readText("New name: ");
    string phone = readText("New phone (10 digits): ");
    if (!validPhone(phone)) {
        cout << "Error: invalid phone. Update rejected.\n";
        return;
    }
    string village = readText("New village/address: ");
    cu->update(name, phone, village);
    logActivity("Modified customer " + to_string(id));
    cout << "Customer updated:\n";
    cu->display();
}

void submitBookingRequest() {
    int id = readNewId("Booking", bookings.nextId(), bookings.idSet());
    if (id < 0) {
        return;
    }
    int cid = readInt("Customer ID: ", 1, MAX_ID);
    if (!customers.find(cid)) {
        cout << "Error: customer " << cid << " does not exist. Request rejected.\n";
        return;
    }
    int eid = readInt("Equipment ID: ", 1, MAX_ID);
    Equipment* eq = equipment.find(eid);
    if (!eq) {
        cout << "Error: equipment " << eid << " does not exist. Request rejected.\n";
        return;
    }
    if (eq->getStatus() == "Maintenance" || eq->getStatus() == "Retired") {
        cout << "Error: equipment is " << eq->getStatus() << " and cannot be booked.\n";
        return;
    }
    Date s = readDate("Start date");
    Date e = readDate("End date");
    if (e < s) {
        cout << "Error: end date is before start date. Request rejected.\n";
        return;
    }
    long long days = (e - s) + 1;
    if (days > MAX_BOOKING_DAYS) {
        cout << "Error: booking cannot exceed " << MAX_BOOKING_DAYS << " days.\n";
        return;
    }
    int need = readInt("Required capacity (1-" + to_string(MAX_CAPACITY) + "): ", 1, MAX_CAPACITY);
    if (need > eq->getCapacity()) {
        cout << "Error: requested capacity " << need << " exceeds equipment capacity "
             << eq->getCapacity() << ". Request rejected.\n";
        return;
    }
    if (!available(eid, s, e)) {
        cout << "Error: equipment already booked for overlapping dates. Request rejected.\n";
        return;
    }
    string purpose = readText("Purpose: ");
    double rent = money(days * eq->getRate());
    bookings.add(Booking(id, cid, eid, s, e, need, purpose, "Pending", rent));
    pendingQueue.push(id);
    logActivity("Booking request " + to_string(id) + " queued");
    cout << "Request " << id << " queued at position " << pendingQueue.size()
         << ". Duration " << days << " day(s), rent Rs." << fixed << setprecision(2)
         << rent << ".\n";
}

void processPendingRequests() {
    if (pendingQueue.empty()) {
        cout << "No pending booking requests.\n";
        return;
    }
    while (!pendingQueue.empty()) {
        int id = pendingQueue.front();
        pendingQueue.pop();
        Booking* b = bookings.find(id);
        if (!b || b->getStatus() != "Pending") {
            cout << "Request " << id << ": skipped (no longer pending).\n";
            continue;
        }
        Equipment* eq = equipment.find(b->getEquipmentId());
        string reason;
        if (!eq) {
            reason = "equipment no longer exists";
        } else if (eq->getStatus() == "Maintenance" || eq->getStatus() == "Retired") {
            reason = "equipment is " + eq->getStatus();
        } else if (b->getRequiredCapacity() > eq->getCapacity()) {
            reason = "capacity no longer sufficient";
        } else if (!available(eq->getId(), b->getStart(), b->getEnd(), id)) {
            reason = "overlaps a confirmed booking";
        }
        if (reason.empty()) {
            b->setStatus("Booked");
            eq->setStatus("Rented");
            cout << "Request " << id << ": CONFIRMED (Booked).\n";
            logActivity("Booking " + to_string(id) + " confirmed");
        } else {
            b->setStatus("Rejected");
            cout << "Request " << id << ": REJECTED - " << reason << ".\n";
            logActivity("Booking " + to_string(id) + " rejected");
        }
    }
}

void searchBookings() {
    int c = readInt("Search by: 1 Booking ID  2 Customer ID  3 Equipment ID : ");
    if (c < 1 || c > 3) {
        cout << "Invalid search option.\n";
        return;
    }
    int key = readInt("ID: ", 1, MAX_ID);
    int n = 0;
    for (const Booking& b : bookings.all()) {
        int field;
        if (c == 1) {
            field = b.getId();
        } else if (c == 2) {
            field = b.getCustomerId();
        } else {
            field = b.getEquipmentId();
        }
        if (field == key) {
            b.display();
            ++n;
        }
    }
    if (!n) {
        cout << "No booking found for that ID.\n";
    }
}

void modifyBooking() {
    int id = readInt("Booking ID: ", 1, MAX_ID);
    Booking* b = bookings.find(id);
    if (!b) {
        cout << "Booking " << id << " not found.\n";
        return;
    }
    if (b->getStatus() != "Pending" && b->getStatus() != "Booked") {
        cout << "Only Pending or Booked bookings can be modified (current: "
             << b->getStatus() << ").\n";
        return;
    }
    Equipment* eq = equipment.find(b->getEquipmentId());
    if (!eq) {
        cout << "Linked equipment missing.\n";
        return;
    }
    Date s = readDate("New start date");
    Date e = readDate("New end date");
    if (e < s) {
        cout << "Error: end date is before start date.\n";
        return;
    }
    if ((e - s) + 1 > MAX_BOOKING_DAYS) {
        cout << "Error: booking too long.\n";
        return;
    }
    int need = readInt("Required capacity (1-" + to_string(MAX_CAPACITY) + "): ", 1, MAX_CAPACITY);
    if (need > eq->getCapacity()) {
        cout << "Error: exceeds equipment capacity " << eq->getCapacity() << ".\n";
        return;
    }
    if (!available(eq->getId(), s, e, id)) {
        cout << "Error: new dates overlap another booking.\n";
        return;
    }
    string purpose = readText("New purpose: ");
    b->reschedule(s, e, need, purpose, money(((e - s) + 1) * eq->getRate()));
    logActivity("Modified booking " + to_string(id));
    cout << "Booking updated:\n";
    b->display();
}

void cancelBooking() {
    int id = readInt("Booking ID: ", 1, MAX_ID);
    Booking* b = bookings.find(id);
    if (!b) {
        cout << "Booking " << id << " not found.\n";
        return;
    }
    if (b->getStatus() != "Pending" && b->getStatus() != "Booked") {
        cout << "Only Pending or Booked bookings can be cancelled (current: "
             << b->getStatus() << ").\n";
        return;
    }
    string old = b->getStatus();
    b->setStatus("Cancelled");
    Equipment* eq = equipment.find(b->getEquipmentId());
    if (eq) {
        refreshEquipmentStatus(*eq);
    }
    cout << "Booking " << id << ": " << old << " -> Cancelled.";
    if (eq) {
        cout << " Equipment " << eq->getId() << " is now " << eq->getStatus() << ".";
    }
    cout << " Outstanding balance cleared.\n";
    if (paidFor(id) > EPS) {
        cout << "Advance of Rs." << fixed << setprecision(2) << paidFor(id)
             << " is refundable to the customer.\n";
    }
    logActivity("Cancelled booking " + to_string(id));
}

void processReturn() {
    int id = readInt("Booking ID: ", 1, MAX_ID);
    Booking* b = bookings.find(id);
    if (!b) {
        cout << "Booking " << id << " not found.\n";
        return;
    }
    if (b->getStatus() != "Booked") {
        cout << "Only a Booked (confirmed) booking can be returned (current: "
             << b->getStatus() << ").\n";
        return;
    }
    Date ret = readDate("Actual return date");
    if (ret < b->getStart()) {
        cout << "Error: return date is before the booking start.\n";
        return;
    }
    Equipment* eq = equipment.find(b->getEquipmentId());
    double rate = eq ? eq->getRate() : 0.0;
    int p = readInt("Late-charge policy: 1 Standard  2 Peak season : ", 1, 2);
    unique_ptr<ChargePolicy> policy;
    if (p == 1) {
        policy.reset(new StandardCharge());
    } else {
        policy.reset(new PeakSeasonCharge());
    }
    const ChargePolicy* base = policy.get();
    int lateDays = (int)max(0LL, ret - b->getEnd());
    double late = base->lateCharge(rate, lateDays);
    double damage = readDouble("Damage charge (0 if none): ", 0.0, MAX_DAMAGE);
    string cond = readOption("Condition after inspection (Good/Average/Poor/Damaged): ",
                             CONDITIONS, 4);

    Billing::applyReturnCharges(*b, late, damage);
    b->setStatus("Returned");
    if (eq) {
        eq->setCondition(cond);
        if (cond == "Damaged") {
            eq->setStatus("Maintenance");
        } else {
            refreshEquipmentStatus(*eq);
        }
    }

    printLine("RETURN BILL - Booking " + to_string(id));
    printValue("Policy", base->name());
    printValue("Late days", lateDays);
    printValue("Rent", b->getRent());
    printValue("Late charge", b->getLate());
    printValue("Damage charge", b->getDamage());
    printValue("Total", b->getTotal());
    printValue("Paid", paidFor(id));
    printValue("Balance", balanceOf(*b));

    if (balanceOf(*b) <= EPS) {
        b->setStatus("Closed");
        cout << "Booking fully paid and CLOSED.\n";
    }
    if (eq && cond == "Damaged") {
        cout << "Equipment moved to Maintenance because it was returned damaged.\n";
    }
    logActivity("Processed return for booking " + to_string(id));
}

void addPayment() {
    int id = readNewId("Payment", payments.nextId(), payments.idSet());
    if (id < 0) {
        return;
    }
    int bid = readInt("Booking ID: ", 1, MAX_ID);
    Booking* b = bookings.find(bid);
    if (!b) {
        cout << "Error: booking " << bid << " does not exist. Payment rejected.\n";
        return;
    }
    if (b->getStatus() != "Booked" && b->getStatus() != "Returned") {
        cout << "Error: payments are accepted only for Booked or Returned bookings (current: "
             << b->getStatus() << ").\n";
        return;
    }
    double bal = balanceOf(*b);
    if (bal <= EPS) {
        cout << "No outstanding balance for this booking.\n";
        return;
    }
    cout << "Outstanding balance: Rs." << fixed << setprecision(2) << bal << '\n';
    double amt = readDouble("Amount: ", 0.01, bal);
    string method = readOption("Method (Cash/UPI/Card): ", METHODS, 3);
    payments.add(Payment(id, bid, amt, method));
    paidTotals[bid] = money(paidTotals[bid] + amt);
    double newBal = balanceOf(*b);
    cout << "Payment " << id << " recorded. Paid so far Rs." << paidFor(bid)
         << ", outstanding Rs." << newBal << ".\n";
    if (newBal <= EPS && b->getStatus() == "Returned") {
        b->setStatus("Closed");
        cout << "Booking " << bid << " is now CLOSED.\n";
    }
    logActivity("Payment " + to_string(id) + " for booking " + to_string(bid));
}

void checkBalance() {
    int id = readInt("Booking ID: ", 1, MAX_ID);
    Booking* b = bookings.find(id);
    if (!b) {
        cout << "Booking " << id << " not found.\n";
        return;
    }
    b->display();
    printValue("Total", b->getTotal());
    printValue("Paid", paidFor(id));
    printValue("Balance", balanceOf(*b));
}

void scheduleMaintenance() {
    int next = maintenanceIds.empty() ? 1 : *maintenanceIds.rbegin() + 1;
    int id = readNewId("Maintenance", next, maintenanceIds);
    if (id < 0) {
        return;
    }
    int eid = readInt("Equipment ID: ", 1, MAX_ID);
    Equipment* eq = equipment.find(eid);
    if (!eq) {
        cout << "Error: equipment " << eid << " not found.\n";
        return;
    }
    if (eq->getStatus() == "Rented") {
        cout << "Error: cannot schedule maintenance while equipment has an active booking.\n";
        return;
    }
    if (eq->getStatus() == "Retired") {
        cout << "Error: equipment is retired.\n";
        return;
    }
    Date d = readDate("Maintenance date");
    string note = readText("Work required: ");
    maintenanceList.push_back(Maintenance(id, eid, d, note));
    maintenanceIds.insert(id);
    eq->setStatus("Maintenance");
    logActivity("Scheduled maintenance " + to_string(id));
    cout << "Maintenance " << id << " scheduled. Equipment " << eid
         << " is now under Maintenance.\n";
}

void listMaintenance() {
    if (maintenanceList.empty()) {
        cout << "No maintenance records.\n";
        return;
    }
    for (list<Maintenance>::const_iterator it = maintenanceList.begin();
         it != maintenanceList.end(); ++it) {
        it->display();
    }
}

void completeMaintenance() {
    int id = readInt("Maintenance ID: ", 1, MAX_ID);
    list<Maintenance>::iterator it = find_if(
        maintenanceList.begin(), maintenanceList.end(),
        [id](const Maintenance& m) { return m.getId() == id; });
    if (it == maintenanceList.end()) {
        cout << "Maintenance " << id << " not found.\n";
        return;
    }
    if (it->getStatus() != "Scheduled") {
        cout << "Invalid status transition: maintenance is already " << it->getStatus() << ".\n";
        return;
    }
    it->complete();
    int eid = it->getEquipmentId();
    bool more = any_of(maintenanceList.begin(), maintenanceList.end(), [eid](const Maintenance& m) {
        return m.getEquipmentId() == eid && m.getStatus() == "Scheduled";
    });
    Equipment* eq = equipment.find(eid);
    if (eq && !more && eq->getStatus() == "Maintenance") {
        eq->setStatus("Available");
        eq->setCondition("Good");
    }
    logActivity("Completed maintenance " + to_string(id));
    cout << "Maintenance " << id << " completed.";
    if (eq) {
        cout << " Equipment " << eid << " is now " << eq->getStatus() << ".";
    }
    cout << '\n';
}

struct CategorySummary {
    int units = 0;
    int bookings = 0;
    double billed = 0;
};

bool isBillable(const Booking& b) {
    return b.getStatus() != "Cancelled" && b.getStatus() != "Rejected";
}

void reportDateRange() {
    Date from = readDate("From date");
    Date to = readDate("To date");
    if (to < from) {
        cout << "Error: 'To' date is before 'From' date.\n";
        return;
    }
    int n = 0;
    double total = 0;
    for (const Booking& b : bookings.all()) {
        if (b.getStart() <= to && from <= b.getEnd()) {
            b.display();
            ++n;
            if (isBillable(b)) {
                total += b.getTotal();
            }
        }
    }
    if (!n) {
        cout << "No bookings found between " << from << " and " << to << ".\n";
        return;
    }
    printValue("Bookings in range", n);
    printValue("Billed (excl. cancelled)", total);
}

void reportCategory() {
    if (equipment.empty()) {
        cout << "No equipment records available.\n";
        return;
    }
    string filter = lower(readText("Category (or ALL): "));
    map<string, CategorySummary> summary;
    for (const Equipment& e : equipment.all()) {
        if (filter != "all" && lower(e.getType()) != filter) {
            continue;
        }
        CategorySummary& cs = summary[e.getType()];
        cs.units++;
        for (const Booking& b : bookings.all()) {
            if (b.getEquipmentId() == e.getId() && isBillable(b)) {
                cs.bookings++;
                cs.billed += b.getTotal();
            }
        }
    }
    if (summary.empty()) {
        cout << "No equipment in that category.\n";
        return;
    }
    cout << left << setw(18) << "Category" << setw(8) << "Units" << setw(10) << "Bookings"
         << "Billed (Rs.)\n" << right;
    for (map<string, CategorySummary>::const_iterator it = summary.begin();
         it != summary.end(); ++it) {
        cout << left << setw(18) << it->first << setw(8) << it->second.units
             << setw(10) << it->second.bookings << right
             << fixed << setprecision(2) << it->second.billed << '\n';
    }
}

void reportOverdue() {
    Date today = readDate("Today's date");
    StandardCharge standard;
    int n = 0;
    for (const Booking& b : bookings.all()) {
        if (b.getStatus() == "Booked" && b.getEnd() < today) {
            Equipment* eq = equipment.find(b.getEquipmentId());
            int late = (int)(today - b.getEnd());
            b.display();
            cout << "   -> overdue by " << late << " day(s), estimated late fee Rs."
                 << fixed << setprecision(2)
                 << standard.lateCharge(eq ? eq->getRate() : 0, late) << '\n';
            ++n;
        }
    }
    if (!n) {
        cout << "No overdue returns as of " << today << ".\n";
    }
}

void reportPendingPayments() {
    int n = 0;
    for (const Booking& b : bookings.all()) {
        if ((b.getStatus() == "Booked" || b.getStatus() == "Returned") && balanceOf(b) > EPS) {
            cout << "Booking " << b.getId() << " | Customer " << b.getCustomerId()
                 << " | Total Rs." << fixed << setprecision(2) << b.getTotal()
                 << " | Paid Rs." << paidFor(b.getId())
                 << " | Due Rs." << balanceOf(b) << '\n';
            ++n;
        }
    }
    if (!n) {
        cout << "No pending payments.\n";
    }
}

void reportRevenue() {
    if (payments.empty()) {
        cout << "No payments recorded yet.\n";
        return;
    }
    double loopTotal = accumulate(payments.all().begin(), payments.all().end(), 0.0,
                                  [](double s, const Payment& p) { return s + p.getAmount(); });
    map<string, double> byMethod;
    for (const Payment& p : payments.all()) {
        byMethod[p.getMethod()] += p.getAmount();
    }
    double rent = 0;
    double late = 0;
    double damage = 0;
    for (const Booking& b : bookings.all()) {
        if (isBillable(b)) {
            rent += b.getRent();
            late += b.getLate();
            damage += b.getDamage();
        }
    }
    printValue("Collected (accumulate)", loopTotal);
    printValue("Collected (recursive)", recursiveTotal(payments.all()));
    for (map<string, double>::const_iterator it = byMethod.begin(); it != byMethod.end(); ++it) {
        printValue("  via " + it->first, it->second);
    }
    printValue("Rent billed", rent);
    printValue("Late fees billed", late);
    printValue("Damage billed", damage);
}

void reportUtilization() {
    size_t n = equipment.size();
    if (n == 0) {
        cout << "No equipment records available.\n";
        return;
    }
    int* bookedDays = new int[n]();
    int* cursor = bookedDays;
    for (const Equipment& e : equipment.all()) {
        for (const Booking& b : bookings.all()) {
            if (b.getEquipmentId() == e.getId() &&
                (b.getStatus() == "Booked" || b.getStatus() == "Returned" ||
                 b.getStatus() == "Closed")) {
                *cursor += b.days();
            }
        }
        ++cursor;
    }
    for (size_t i = 0; i < n; ++i) {
        const Equipment& e = equipment.all()[i];
        long cnt = count_if(bookings.all().begin(), bookings.all().end(), [&e](const Booking& b) {
            return b.getEquipmentId() == e.getId() && isBillable(b);
        });
        cout << e << " | bookings: " << cnt << " | booked days: " << *(bookedDays + i) << '\n';
    }
    int* best = max_element(bookedDays, bookedDays + n);
    if (*best > 0) {
        cout << "Most utilised: " << equipment.all()[best - bookedDays]
             << " (" << *best << " days)\n";
    } else {
        cout << "No equipment has been used yet.\n";
    }
    delete[] bookedDays;
}

bool byRate(const Equipment& a, const Equipment& b) {
    return a < b;
}

bool byName(const Equipment& a, const Equipment& b) {
    return lower(a.getName()) < lower(b.getName());
}

bool byCapacity(const Equipment& a, const Equipment& b) {
    return a.getCapacity() < b.getCapacity();
}

bool byId(const Equipment& a, const Equipment& b) {
    return a.getId() < b.getId();
}

void reportSorted() {
    int c = readInt("Sort by: 1 Rate  2 Name  3 Capacity  4 ID  5 Bookings by start date : ");
    if (c == 5) {
        vector<Booking> copy = bookings.all();
        sort(copy.begin(), copy.end(), [](const Booking& a, const Booking& b) {
            return a.getStart() < b.getStart();
        });
        showRecords(copy, "No bookings to sort.");
        return;
    }
    bool (*cmp[4])(const Equipment&, const Equipment&) = {byRate, byName, byCapacity, byId};
    if (c < 1 || c > 4) {
        cout << "Invalid sort option.\n";
        return;
    }
    vector<Equipment> copy = equipment.all();
    sort(copy.begin(), copy.end(), cmp[c - 1]);
    showRecords(copy, "No equipment to sort.");
}

using Filter = bool (*)(const Booking&);

bool isPending(const Booking& b) {
    return b.getStatus() == "Pending";
}

bool isBooked(const Booking& b) {
    return b.getStatus() == "Booked";
}

bool isReturned(const Booking& b) {
    return b.getStatus() == "Returned";
}

bool isClosed(const Booking& b) {
    return b.getStatus() == "Closed";
}

bool isCancelled(const Booking& b) {
    return b.getStatus() == "Cancelled";
}

bool isRejected(const Booking& b) {
    return b.getStatus() == "Rejected";
}

void reportFilter() {
    Filter filters[6] = {isPending, isBooked, isReturned, isClosed, isCancelled, isRejected};
    cout << "Filter: 1 Pending 2 Booked(active) 3 Returned 4 Closed 5 Cancelled 6 Rejected\n";
    int c = readInt("Choice: ");
    if (c < 1 || c > 6) {
        cout << "Invalid filter option.\n";
        return;
    }
    int n = 0;
    for (const Booking& b : bookings.all()) {
        if (filters[c - 1](b)) {
            b.display();
            ++n;
        }
    }
    if (!n) {
        cout << "No " << BOOKING_STATUS[c - 1] << " bookings found.\n";
    }
}

void reportsMenu() {
    using ReportFn = void (*)();
    ReportFn table[] = {reportDateRange, reportCategory, reportOverdue, reportPendingPayments,
                        reportRevenue, reportUtilization, reportSorted, reportFilter};
    const char* names[] = {"Bookings by date range", "Category-wise summary", "Overdue returns",
                           "Pending payments", "Revenue", "Utilization", "Sort records",
                           "Filter bookings by status"};
    for (int i = 0; i < 8; ++i) {
        cout << i + 1 << " " << names[i] << '\n';
    }
    int c = readInt("Choice: ");
    if (c < 1 || c > 8) {
        cout << "Invalid report choice.\n";
        return;
    }
    table[c - 1]();
}

void displayAll() {
    vector<const Record*> all;
    for (const Equipment& e : equipment.all()) {
        all.push_back(&e);
    }
    for (const Customer& c : customers.all()) {
        all.push_back(&c);
    }
    for (const Booking& b : bookings.all()) {
        all.push_back(&b);
    }
    for (const Payment& p : payments.all()) {
        all.push_back(&p);
    }
    for (const Maintenance& m : maintenanceList) {
        all.push_back(&m);
    }
    if (all.empty()) {
        cout << "No records available.\n";
        return;
    }
    string current;
    for (const Record* r : all) {
        if (r->kind() != current) {
            current = r->kind();
            cout << "\n[" << current << "]\n";
        }
        r->display();
    }
    cout << "\nPending requests in queue: " << pendingQueue.size()
         << " | Record objects in memory: " << Record::objectsInMemory() << '\n';
}

void showRecentActivity() {
    if (activityLog.empty()) {
        cout << "No activity in this session.\n";
        return;
    }
    stack<string> copy = activityLog;
    for (int i = 0; i < 10 && !copy.empty(); ++i) {
        cout << i + 1 << ". " << copy.top() << '\n';
        copy.pop();
    }
}

void clearAll() {
    equipment.clear();
    customers.clear();
    bookings.clear();
    payments.clear();
    maintenanceList.clear();
    maintenanceIds.clear();
    paidTotals.clear();
    while (!pendingQueue.empty()) {
        pendingQueue.pop();
    }
}

vector<string> splitFields(const string& line, size_t expected, const string& what) {
    vector<string> v;
    string f;
    istringstream in(line);
    while (getline(in, f, '|')) {
        v.push_back(f);
    }
    if (!line.empty() && line.back() == '|') {
        v.push_back("");
    }
    if (v.size() != expected) {
        throw runtime_error("Corrupt " + what + " record: \"" + line + "\"");
    }
    return v;
}

int toInt(const string& s) {
    size_t p;
    int v = stoi(s, &p);
    if (p != s.size()) {
        throw invalid_argument("bad integer \"" + s + "\"");
    }
    return v;
}

double toDouble(const string& s) {
    size_t p;
    double v = stod(s, &p);
    if (p != s.size()) {
        throw invalid_argument("bad number \"" + s + "\"");
    }
    return v;
}

Date toDate(const string& d, const string& m, const string& y) {
    Date dt;
    dt.d = toInt(d);
    dt.m = toInt(m);
    dt.y = toInt(y);
    if (!dt.valid()) {
        throw runtime_error("Invalid date in data file");
    }
    return dt;
}

void saveText() {
    ofstream out(TEXT_FILE);
    if (!out) {
        throw runtime_error("Cannot open " + TEXT_FILE + " for writing");
    }
    out << fixed << setprecision(2) << FILE_TAG << '\n';

    out << equipment.size() << '\n';
    for (const Equipment& e : equipment.all()) {
        out << e.getId() << '|' << e.getName() << '|' << e.getType() << '|'
            << e.getCapacity() << '|' << e.getRate() << '|' << e.getCondition() << '|'
            << e.getStatus() << '\n';
    }

    out << customers.size() << '\n';
    for (const Customer& c : customers.all()) {
        out << c.getId() << '|' << c.getName() << '|' << c.getPhone() << '|'
            << c.getVillage() << '\n';
    }

    out << bookings.size() << '\n';
    for (const Booking& b : bookings.all()) {
        Date s = b.getStart();
        Date e = b.getEnd();
        out << b.getId() << '|' << b.getCustomerId() << '|' << b.getEquipmentId() << '|'
            << s.d << '|' << s.m << '|' << s.y << '|'
            << e.d << '|' << e.m << '|' << e.y << '|'
            << b.getRequiredCapacity() << '|' << b.getPurpose() << '|' << b.getStatus() << '|'
            << b.getRent() << '|' << b.getLate() << '|' << b.getDamage() << '\n';
    }

    out << payments.size() << '\n';
    for (const Payment& p : payments.all()) {
        out << p.getId() << '|' << p.getBookingId() << '|' << p.getAmount() << '|'
            << p.getMethod() << '\n';
    }

    out << maintenanceList.size() << '\n';
    for (const Maintenance& m : maintenanceList) {
        Date d = m.getDate();
        out << m.getId() << '|' << m.getEquipmentId() << '|'
            << d.d << '|' << d.m << '|' << d.y << '|'
            << m.getNote() << '|' << m.getStatus() << '\n';
    }

    queue<int> q = pendingQueue;
    out << q.size() << '\n';
    while (!q.empty()) {
        out << q.front() << '\n';
        q.pop();
    }

    out.flush();
    if (!out) {
        throw runtime_error("Writing " + TEXT_FILE + " failed");
    }
}

bool loadText() {
    ifstream in(TEXT_FILE);
    if (!in) {
        cout << "No saved data file (" << TEXT_FILE << ") found. Starting with empty records.\n";
        return false;
    }
    try {
        clearAll();
        string line;

        auto next = [&](const string& what) -> string {
            if (!getline(in, line)) {
                throw runtime_error("Unexpected end of file while reading " + what);
            }
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            return line;
        };

        auto count = [&](const string& what) -> int {
            int v = toInt(trim(next(what + " count")));
            if (v < 0 || v > MAX_RECORDS) {
                throw runtime_error("Invalid " + what + " count");
            }
            return v;
        };

        if (trim(next("header")) != FILE_TAG) {
            throw runtime_error("Unsupported or corrupt data file header");
        }

        int n = count("equipment");
        for (int i = 0; i < n; ++i) {
            vector<string> f = splitFields(next("equipment"), 7, "equipment");
            if (equipStatusIndex(f[6]) < 0) {
                throw runtime_error("Unknown equipment status " + f[6]);
            }
            equipment.add(Equipment(toInt(f[0]), f[1], f[2], toInt(f[3]), toDouble(f[4]),
                                    f[5], f[6]));
        }

        n = count("customer");
        for (int i = 0; i < n; ++i) {
            vector<string> f = splitFields(next("customer"), 4, "customer");
            customers.add(Customer(toInt(f[0]), f[1], f[2], f[3]));
        }

        n = count("booking");
        for (int i = 0; i < n; ++i) {
            vector<string> f = splitFields(next("booking"), 15, "booking");
            bookings.add(Booking(toInt(f[0]), toInt(f[1]), toInt(f[2]),
                                 toDate(f[3], f[4], f[5]), toDate(f[6], f[7], f[8]),
                                 toInt(f[9]), f[10], f[11],
                                 toDouble(f[12]), toDouble(f[13]), toDouble(f[14])));
        }

        n = count("payment");
        for (int i = 0; i < n; ++i) {
            vector<string> f = splitFields(next("payment"), 4, "payment");
            int bid = toInt(f[1]);
            double amount = toDouble(f[2]);
            payments.add(Payment(toInt(f[0]), bid, amount, f[3]));
            paidTotals[bid] = money(paidTotals[bid] + amount);
        }

        n = count("maintenance");
        for (int i = 0; i < n; ++i) {
            vector<string> f = splitFields(next("maintenance"), 7, "maintenance");
            int id = toInt(f[0]);
            if (maintenanceIds.count(id)) {
                throw runtime_error("Duplicate maintenance ID in file");
            }
            maintenanceList.push_back(Maintenance(id, toInt(f[1]), toDate(f[2], f[3], f[4]),
                                                  f[5], f[6]));
            maintenanceIds.insert(id);
        }

        n = count("queue");
        for (int i = 0; i < n; ++i) {
            pendingQueue.push(toInt(trim(next("queue entry"))));
        }
    } catch (const exception& e) {
        cout << "Load error: " << e.what() << ". Discarding partially loaded data.\n";
        clearAll();
        throw;
    }
    cout << "Loaded " << equipment.size() << " equipment, " << customers.size()
         << " customers, " << bookings.size() << " bookings, " << payments.size()
         << " payments, " << maintenanceList.size() << " maintenance records.\n";
    return true;
}

void writeInt(ofstream& o, int v) {
    o.write(reinterpret_cast<const char*>(&v), sizeof v);
}

void writeDouble(ofstream& o, double v) {
    o.write(reinterpret_cast<const char*>(&v), sizeof v);
}

void writeString(ofstream& o, const string& s) {
    unsigned int n = (unsigned int)s.size();
    o.write(reinterpret_cast<const char*>(&n), sizeof n);
    o.write(s.data(), n);
}

int readIntB(ifstream& in) {
    int v;
    in.read(reinterpret_cast<char*>(&v), sizeof v);
    if (!in) {
        throw runtime_error("Corrupt binary file (truncated)");
    }
    return v;
}

double readDoubleB(ifstream& in) {
    double v;
    in.read(reinterpret_cast<char*>(&v), sizeof v);
    if (!in) {
        throw runtime_error("Corrupt binary file (truncated)");
    }
    return v;
}

string readStringB(ifstream& in) {
    unsigned int n = 0;
    in.read(reinterpret_cast<char*>(&n), sizeof n);
    if (!in || n > 10000) {
        throw runtime_error("Corrupt binary file (bad string length)");
    }
    string s(n, '\0');
    if (n) {
        in.read(&s[0], n);
    }
    if (!in) {
        throw runtime_error("Corrupt binary file (truncated string)");
    }
    return s;
}

void saveBinary() {
    ofstream out(BINARY_FILE, ios::binary);
    if (!out) {
        throw runtime_error("Cannot open " + BINARY_FILE + " for writing");
    }
    out.write(reinterpret_cast<const char*>(&BIN_MAGIC), sizeof BIN_MAGIC);

    writeInt(out, (int)equipment.size());
    for (const Equipment& e : equipment.all()) {
        writeInt(out, e.getId());
        writeString(out, e.getName());
        writeString(out, e.getType());
        writeInt(out, e.getCapacity());
        writeDouble(out, e.getRate());
        writeString(out, e.getCondition());
        writeString(out, e.getStatus());
    }

    writeInt(out, (int)customers.size());
    for (const Customer& c : customers.all()) {
        writeInt(out, c.getId());
        writeString(out, c.getName());
        writeString(out, c.getPhone());
        writeString(out, c.getVillage());
    }

    out.flush();
    if (!out) {
        throw runtime_error("Writing binary backup failed");
    }
}

bool readBinary(vector<Equipment>& eq, vector<Customer>& cu) {
    ifstream in(BINARY_FILE, ios::binary);
    if (!in) {
        cout << "Binary backup file (" << BINARY_FILE << ") not found.\n";
        return false;
    }
    unsigned int magic = 0;
    in.read(reinterpret_cast<char*>(&magic), sizeof magic);
    if (!in || magic != BIN_MAGIC) {
        throw runtime_error("Not a valid binary backup file");
    }

    int n = readIntB(in);
    if (n < 0 || n > MAX_RECORDS) {
        throw runtime_error("Invalid equipment count in binary file");
    }
    for (int i = 0; i < n; ++i) {
        int id = readIntB(in);
        string name = readStringB(in);
        string type = readStringB(in);
        int cap = readIntB(in);
        double rate = readDoubleB(in);
        string cond = readStringB(in);
        string st = readStringB(in);
        eq.push_back(Equipment(id, name, type, cap, rate, cond, st));
    }

    n = readIntB(in);
    if (n < 0 || n > MAX_RECORDS) {
        throw runtime_error("Invalid customer count in binary file");
    }
    for (int i = 0; i < n; ++i) {
        int id = readIntB(in);
        string name = readStringB(in);
        string phone = readStringB(in);
        string village = readStringB(in);
        cu.push_back(Customer(id, name, phone, village));
    }
    return true;
}

void restoreBinary() {
    vector<Equipment> eq;
    vector<Customer> cu;
    if (!readBinary(eq, cu)) {
        return;
    }
    int addedE = 0;
    int addedC = 0;
    for (const Equipment& e : eq) {
        if (!equipment.exists(e.getId())) {
            equipment.add(e);
            ++addedE;
        }
    }
    for (const Customer& c : cu) {
        if (!customers.exists(c.getId())) {
            customers.add(c);
            ++addedC;
        }
    }
    cout << "Binary backup read: " << eq.size() << " equipment, " << cu.size()
         << " customers. Restored " << addedE << " missing equipment and " << addedC
         << " missing customers.\n";
}

void verifyBinary() {
    vector<Equipment> eq;
    vector<Customer> cu;
    if (!readBinary(eq, cu)) {
        return;
    }
    int mismatches = 0;
    if (eq.size() != equipment.size() || cu.size() != customers.size()) {
        cout << "Record counts differ (backup " << eq.size() << "/" << cu.size()
             << ", memory " << equipment.size() << "/" << customers.size() << ").\n";
        ++mismatches;
    }
    for (const Equipment& b : eq) {
        Equipment* m = equipment.find(b.getId());
        if (!m || m->getName() != b.getName() || m->getType() != b.getType() ||
            m->getCapacity() != b.getCapacity() || fabs(m->getRate() - b.getRate()) > EPS ||
            m->getCondition() != b.getCondition() || m->getStatus() != b.getStatus()) {
            cout << "Mismatch in equipment " << b.getId() << '\n';
            ++mismatches;
        }
    }
    for (const Customer& b : cu) {
        Customer* m = customers.find(b.getId());
        if (!m || m->getName() != b.getName() || m->getPhone() != b.getPhone() ||
            m->getVillage() != b.getVillage()) {
            cout << "Mismatch in customer " << b.getId() << '\n';
            ++mismatches;
        }
    }
    if (!mismatches) {
        cout << "Binary verification passed: all " << eq.size() << " equipment and "
             << cu.size() << " customer records match field-by-field.\n";
    }
}

void saveAll() {
    saveText();
    saveBinary();
    cout << "Records saved to " << TEXT_FILE << " and binary backup " << BINARY_FILE << ".\n";
}

void equipmentMenu() {
    cout << "1 Add  2 List  3 Search  4 Modify  5 Change status\n";
    int x = readInt("Choice: ");
    if (x == 1) {
        addEquipment();
    } else if (x == 2) {
        showRecords(equipment.all(), "No equipment records.");
    } else if (x == 3) {
        searchEquipment();
    } else if (x == 4) {
        modifyEquipment();
    } else if (x == 5) {
        changeEquipmentStatus();
    } else {
        cout << "Invalid choice.\n";
    }
}

void customerMenu() {
    cout << "1 Register  2 List  3 Search  4 Modify\n";
    int x = readInt("Choice: ");
    if (x == 1) {
        addCustomer();
    } else if (x == 2) {
        showRecords(customers.all(), "No customer records.");
    } else if (x == 3) {
        searchCustomer();
    } else if (x == 4) {
        modifyCustomer();
    } else {
        cout << "Invalid choice.\n";
    }
}

void bookingMenu() {
    cout << "1 Submit request  2 Process pending requests (FIFO)  3 List  4 Search  5 Modify  6 Cancel\n";
    int x = readInt("Choice: ");
    if (x == 1) {
        submitBookingRequest();
    } else if (x == 2) {
        processPendingRequests();
    } else if (x == 3) {
        showRecords(bookings.all(), "No booking records.");
    } else if (x == 4) {
        searchBookings();
    } else if (x == 5) {
        modifyBooking();
    } else if (x == 6) {
        cancelBooking();
    } else {
        cout << "Invalid choice.\n";
    }
}

void paymentMenu() {
    cout << "1 Add payment  2 List payments  3 Check balance\n";
    int x = readInt("Choice: ");
    if (x == 1) {
        addPayment();
    } else if (x == 2) {
        showRecords(payments.all(), "No payment records.");
    } else if (x == 3) {
        checkBalance();
    } else {
        cout << "Invalid choice.\n";
    }
}

void maintenanceMenu() {
    cout << "1 Schedule  2 List  3 Complete\n";
    int x = readInt("Choice: ");
    if (x == 1) {
        scheduleMaintenance();
    } else if (x == 2) {
        listMaintenance();
    } else if (x == 3) {
        completeMaintenance();
    } else {
        cout << "Invalid choice.\n";
    }
}

void binaryMenu() {
    cout << "1 Restore missing records from binary  2 Verify binary against memory\n";
    int x = readInt("Choice: ");
    if (x == 1) {
        restoreBinary();
    } else if (x == 2) {
        verifyBinary();
    } else {
        cout << "Invalid choice.\n";
    }
}

void menu() {
    while (true) {
        cout << '\n';
        printLine("AGRICULTURAL EQUIPMENT RENTAL SYSTEM");
        cout << "1 Equipment catalogue\n"
             << "2 Customers\n"
             << "3 Bookings\n"
             << "4 Return inspection & closure\n"
             << "5 Payments\n"
             << "6 Maintenance\n"
             << "7 Reports\n"
             << "8 Display all records\n"
             << "9 Save (text + binary)\n"
             << "10 Binary backup\n"
             << "11 Recent activity\n"
             << "0 Save and exit\n";
        int c = readInt("Choice: ");
        try {
            switch (c) {
                case 0:
                    saveAll();
                    cout << "Goodbye.\n";
                    return;
                case 1:
                    equipmentMenu();
                    break;
                case 2:
                    customerMenu();
                    break;
                case 3:
                    bookingMenu();
                    break;
                case 4:
                    processReturn();
                    break;
                case 5:
                    paymentMenu();
                    break;
                case 6:
                    maintenanceMenu();
                    break;
                case 7:
                    reportsMenu();
                    break;
                case 8:
                    displayAll();
                    break;
                case 9:
                    saveAll();
                    break;
                case 10:
                    binaryMenu();
                    break;
                case 11:
                    showRecentActivity();
                    break;
                default:
                    cout << "Invalid menu option. Please choose 0-11.\n";
            }
        } catch (const InputEnded&) {
            throw;
        } catch (const invalid_argument& e) {
            cout << "Validation error: " << e.what() << '\n';
        } catch (const exception& e) {
            cout << "Operation error: " << e.what() << '\n';
        }
    }
}

int main() {
    cout << fixed << setprecision(2);
    try {
        loadText();
    } catch (const exception& e) {
        cout << "Could not load saved data (" << e.what() << "). Starting with empty records.\n";
    }
    try {
        menu();
    } catch (const InputEnded&) {
        cout << "\nInput ended. Saving records...\n";
        try {
            saveAll();
        } catch (const exception& e) {
            cerr << "Save failed: " << e.what() << '\n';
            return 1;
        }
    } catch (const exception& e) {
        cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}