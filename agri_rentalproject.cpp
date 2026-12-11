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
#include <stdexcept>
#include <cstdio>
using namespace std;

const int MAX_ID = 999999;
const int MAX_CAP = 1000;
const string TEXT_FILE = "data.txt";
const string BIN_FILE = "backup.bin";
const string CONDITIONS[4] = {"Good", "Average", "Poor", "Damaged"};
const string STATES[4] = {"Available", "Rented", "Maintenance", "Retired"};
const bool ALLOWED[4][4] = {{0, 0, 1, 1}, {0, 0, 0, 0}, {1, 0, 0, 1}, {0, 0, 0, 0}};
const string BOOK_STATES[6] = {"Pending", "Booked", "Returned", "Closed", "Cancelled", "Rejected"};

class InputEnd {};

string ask(string msg);
string text(string msg);
double num(string msg, double lo, double hi);
int whole(string msg, int lo, int hi);
void line(char c = '-', int n = 40);
void line(string title);

inline bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}

struct Date {
    int d, m, y;
    int number() const {
        int before[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
        int n = y * 365 + y / 4 - y / 100 + y / 400 + before[m - 1] + d;
        if (isLeap(y) && m <= 2) n--;
        return n;
    }
    string str() const {
        return to_string(d) + "/" + to_string(m) + "/" + to_string(y);
    }
};

Date toDate(string s) {
    Date x;
    char extra;
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (sscanf(s.c_str(), "%d/%d/%d%c", &x.d, &x.m, &x.y, &extra) != 3 || x.y < 2000 || x.y > 2100 ||
        x.m < 1 || x.m > 12 || x.d < 1 || x.d > days[x.m - 1] + (x.m == 2 && isLeap(x.y)))
        throw invalid_argument("Invalid date, use dd/mm/yyyy");
    return x;
}

Date askDate(string msg) {
    return toDate(text(msg + " (dd/mm/yyyy): "));
}

class Record {
protected:
    int id;
    static int count;
public:
    Record() : id(0) { count++; }
    Record(int i) : id(i) { count++; }
    Record(const Record &r) : id(r.id) { count++; }
    Record &operator=(const Record &) = default;
    virtual ~Record() { count--; }
    int getId() const { return id; }
    static int getCount() { return count; }
    virtual void show() const = 0;
    virtual vector<string> fields() const = 0;
};
int Record::count = 0;

class Equipment : public Record {
    string type, condition, status;
    int capacity;
    double rate;
public:
    Equipment() : Record(), capacity(1), rate(1) {}
    Equipment(int i, string t, int c, double r, string cond, string s)
        : Record(i), type(t), condition(cond), status(s), capacity(c), rate(r) {}
    Equipment(const Equipment &e)
        : Record(e), type(e.type), condition(e.condition), status(e.status), capacity(e.capacity), rate(e.rate) {}
    string getType() const { return type; }
    string getStatus() const { return status; }
    int getCapacity() const { return capacity; }
    double getRate() const { return rate; }
    void setStatus(string status) { this->status = status; }
    void setCondition(string condition) { this->condition = condition; }
    void update(string type, int capacity, double rate, string condition) {
        this->type = type;
        this->capacity = capacity;
        this->rate = rate;
        this->condition = condition;
    }
    bool operator<(const Equipment &o) const { return rate < o.rate; }
    friend ostream &operator<<(ostream &out, const Equipment &e) {
        return out << "Equipment " << e.id << " | " << e.type << " | Capacity " << e.capacity << " | Rs."
                   << e.rate << "/day | " << e.condition << " | " << e.status;
    }
    void show() const { cout << *this << endl; }
    vector<string> fields() const {
        return {"E", to_string(id), type, to_string(capacity), to_string(rate), condition, status};
    }
};

class Customer : public Record {
    string name, phone, village;
public:
    Customer(int i, string n, string p, string v) : Record(i), name(n), phone(p), village(v) {}
    string getName() const { return name; }
    void update(string name, string phone, string village) {
        this->name = name;
        this->phone = phone;
        this->village = village;
    }
    void show() const {
        cout << "Customer " << id << " | " << name << " | " << phone << " | " << village << endl;
    }
    vector<string> fields() const { return {"C", to_string(id), name, phone, village}; }
};

class Booking : public Record {
public:
    int custId, equipId, need;
    Date start, end;
    string purpose, status;
    double rent, extra, paid;
    Booking(int i, int c, int e, int n, Date s, Date t, string p, string st, double r, double x, double pd)
        : Record(i), custId(c), equipId(e), need(n), start(s), end(t), purpose(p), status(st), rent(r), extra(x), paid(pd) {}
    int days() const { return end.number() - start.number() + 1; }
    bool active() const { return status != "Cancelled" && status != "Rejected"; }
    double total() const { return rent + extra; }
    double balance() const {
        if (!active()) return 0;
        return static_cast<long long>((total() - paid) * 100 + 0.5) / 100.0;
    }
    void show() const {
        cout << "Booking " << id << " | Customer " << custId << " | Equipment " << equipId << " | "
             << start.str() << " to " << end.str() << " (" << days() << " days) | " << purpose << " | "
             << status << " | Total Rs." << total() << " | Paid Rs." << paid << " | Due Rs." << balance() << endl;
    }
    vector<string> fields() const {
        return {"B", to_string(id), to_string(custId), to_string(equipId), to_string(need), start.str(),
                end.str(), purpose, status, to_string(rent), to_string(extra), to_string(paid)};
    }
};

class Maintenance : public Record {
    int equipId;
    Date date;
    string work, status;
public:
    Maintenance(int i, int e, Date d, string w, string s) : Record(i), equipId(e), date(d), work(w), status(s) {}
    int getEquipId() const { return equipId; }
    string getStatus() const { return status; }
    void complete() { status = "Completed"; }
    void show() const {
        cout << "Maintenance " << id << " | Equipment " << equipId << " | " << date.str() << " | " << work
             << " | " << status << endl;
    }
    vector<string> fields() const {
        return {"M", to_string(id), to_string(equipId), date.str(), work, status};
    }
};

template <class T>
class Repo {
public:
    vector<T> items;
    set<int> ids;
    T *find(int id) {
        auto it = find_if(items.begin(), items.end(), [id](const T &x) { return x.getId() == id; });
        return it == items.end() ? NULL : &*it;
    }
    T *get(int id) {
        T *x = find(id);
        if (!x) throw runtime_error("ID " + to_string(id) + " not found");
        return x;
    }
    int nextId() const { return ids.empty() ? 1 : *ids.rbegin() + 1; }
    int newId() const {
        int id = whole("New ID (0 = auto): ", 0, MAX_ID);
        if (id == 0) id = nextId();
        if (ids.count(id)) throw runtime_error("Duplicate ID rejected");
        return id;
    }
    void add(const T &x) {
        if (!ids.insert(x.getId()).second) throw runtime_error("Duplicate ID rejected");
        items.push_back(x);
    }
    void clear() {
        items.clear();
        ids.clear();
    }
};

template <class T>
void showList(const T &v) {
    if (v.empty()) cout << "No records found\n";
    for (auto it = v.begin(); it != v.end(); ++it) it->show();
}

template <class T>
void print(string label, T value) {
    cout << label << ": " << value << endl;
}

template <>
void print<double>(string label, double value) {
    cout << label << ": Rs." << value << endl;
}

Repo<Equipment> equipments;
Repo<Customer> customers;
Repo<Booking> bookings;
list<Maintenance> repairs;
queue<int> pending;
stack<string> history;
bool loadFailed = false;

string ask(string msg) {
    string s;
    cout << msg;
    if (!getline(cin, s)) throw InputEnd();
    size_t a = s.find_first_not_of(" \t\r");
    if (a == string::npos) return "";
    return s.substr(a, s.find_last_not_of(" \t\r") - a + 1);
}

string text(string msg) {
    string s = ask(msg);
    if (s.empty()) throw invalid_argument("This field cannot be blank");
    if (s.find('|') != string::npos) throw invalid_argument("The | symbol is not allowed");
    return s;
}

double num(string msg, double lo, double hi) {
    string s = text(msg);
    double v;
    size_t used;
    try {
        v = stod(s, &used);
    } catch (const exception &) {
        throw invalid_argument("Please enter a number");
    }
    if (used != s.size()) throw invalid_argument("Please enter a number");
    if (!(v >= lo && v <= hi))
        throw out_of_range("Value must be from " + to_string(lo) + " to " + to_string(hi));
    return v;
}

int whole(string msg, int lo, int hi) {
    double v = num(msg, lo, hi);
    if (v != static_cast<int>(v)) throw invalid_argument("Please enter a whole number");
    return static_cast<int>(v);
}

string choose(string msg, const string options[], int n) {
    for (int i = 0; i < n; i++) cout << i + 1 << "." << options[i] << " ";
    cout << endl;
    return options[whole(msg, 1, n) - 1];
}

void line(char c, int n) {
    cout << string(n, c) << endl;
}

void line(string title) {
    line('=');
    cout << title << endl;
    line('=');
}

string lower(string s) {
    for (char &c : s) c = tolower(c);
    return s;
}

bool isFree(int equipId, Date s, Date e, int ignore) {
    for (const Booking &b : bookings.items)
        if (b.equipId == equipId && b.getId() != ignore && b.status == "Booked" &&
            s.number() <= b.end.number() && e.number() >= b.start.number())
            return false;
    return true;
}

void refresh(Equipment &e) {
    if (e.getStatus() == "Maintenance" || e.getStatus() == "Retired") return;
    long n = count_if(bookings.items.begin(), bookings.items.end(),
                      [&e](const Booking &b) { return b.equipId == e.getId() && b.status == "Booked"; });
    e.setStatus(n ? "Rented" : "Available");
}

void equipmentMenu() {
    int ch = whole("1.Add 2.List 3.Search 4.Modify 5.Change status: ", 1, 5);
    if (ch == 1) {
        int id = equipments.newId();
        string type = text("Type: ");
        int cap = whole("Capacity: ", 1, MAX_CAP);
        double rate = num("Rate per day: ", 1, 100000);
        string cond = choose("Condition: ", CONDITIONS, 4);
        equipments.add(Equipment(id, type, cap, rate, cond, cond == "Damaged" ? "Maintenance" : "Available"));
        history.push("Added equipment " + to_string(id));
        print("Equipment saved with ID", id);
    } else if (ch == 2) {
        showList(equipments.items);
    } else if (ch == 3) {
        if (whole("Search by 1.ID 2.Type: ", 1, 2) == 1) {
            equipments.get(whole("ID: ", 1, MAX_ID))->show();
        } else {
            string key = lower(text("Type: "));
            vector<Equipment> found;
            for (const Equipment &e : equipments.items)
                if (lower(e.getType()).find(key) != string::npos) found.push_back(e);
            showList(found);
        }
    } else if (ch == 4) {
        Equipment *e = equipments.get(whole("ID: ", 1, MAX_ID));
        string type = text("New type: ");
        int cap = whole("New capacity: ", 1, MAX_CAP);
        for (const Booking &b : bookings.items)
            if (b.equipId == e->getId() && (b.status == "Pending" || b.status == "Booked") && b.need > cap)
                throw runtime_error("An open booking needs more capacity");
        double rate = num("New rate: ", 1, 100000);
        string cond = choose("Condition: ", CONDITIONS, 4);
        e->update(type, cap, rate, cond);
        if (cond == "Damaged" && e->getStatus() == "Available") e->setStatus("Maintenance");
        history.push("Modified equipment " + to_string(e->getId()));
        e->show();
    } else {
        Equipment *e = equipments.get(whole("ID: ", 1, MAX_ID));
        string to = choose("New status: ", STATES, 4);
        int from = find(STATES, STATES + 4, e->getStatus()) - STATES;
        int next = find(STATES, STATES + 4, to) - STATES;
        if (!ALLOWED[from][next]) throw runtime_error("Status change not allowed: " + e->getStatus() + " to " + to);
        e->setStatus(to);
        refresh(*e);
        history.push("Changed status of equipment " + to_string(e->getId()));
        e->show();
    }
}

void customerMenu() {
    int ch = whole("1.Add 2.List 3.Search 4.Modify: ", 1, 4);
    if (ch == 2) {
        showList(customers.items);
        return;
    }
    if (ch == 3) {
        if (whole("Search by 1.ID 2.Name: ", 1, 2) == 1) {
            customers.get(whole("ID: ", 1, MAX_ID))->show();
        } else {
            string key = lower(text("Name: "));
            vector<Customer> found;
            for (const Customer &c : customers.items)
                if (lower(c.getName()).find(key) != string::npos) found.push_back(c);
            showList(found);
        }
        return;
    }
    Customer *old = NULL;
    int id;
    if (ch == 1) {
        id = customers.newId();
    } else {
        old = customers.get(whole("ID: ", 1, MAX_ID));
        id = old->getId();
    }
    string name = text("Name: ");
    string phone = text("Phone: ");
    if (phone.size() != 10 || phone[0] < '6' || phone.find_first_not_of("0123456789") != string::npos)
        throw invalid_argument("Phone must be 10 digits starting with 6 to 9");
    string village = text("Village: ");
    if (old) old->update(name, phone, village);
    else customers.add(Customer(id, name, phone, village));
    history.push("Saved customer " + to_string(id));
    print("Customer saved with ID", id);
}

void readBooking(Booking &b, Equipment &e) {
    b.start = askDate("Start date");
    b.end = askDate("End date");
    if (b.days() < 1 || b.days() > 365) throw invalid_argument("Booking must be from 1 to 365 days");
    b.need = whole("Required capacity: ", 1, MAX_CAP);
    if (b.need > e.getCapacity()) throw runtime_error("Required capacity is more than equipment capacity");
    if (!isFree(e.getId(), b.start, b.end, b.getId())) throw runtime_error("Equipment already booked on these dates");
    b.purpose = text("Purpose: ");
    b.rent = b.days() * e.getRate();
}

void processRequests() {
    if (pending.empty()) cout << "No pending requests\n";
    while (!pending.empty()) {
        Booking *b = bookings.find(pending.front());
        pending.pop();
        if (!b || b->status != "Pending") continue;
        Equipment *e = equipments.get(b->equipId);
        bool ok = e->getStatus() != "Maintenance" && e->getStatus() != "Retired" &&
                  b->need <= e->getCapacity() && isFree(b->equipId, b->start, b->end, b->getId());
        b->status = ok ? "Booked" : "Rejected";
        refresh(*e);
        history.push("Booking " + to_string(b->getId()) + " " + b->status);
        print("Request " + to_string(b->getId()), b->status);
    }
}

void bookingMenu() {
    int ch = whole("1.New request 2.Process requests 3.List 4.Search 5.Modify 6.Cancel: ", 1, 6);
    if (ch == 1) {
        int id = bookings.newId();
        int custId = whole("Customer ID: ", 1, MAX_ID);
        customers.get(custId);
        Equipment *e = equipments.get(whole("Equipment ID: ", 1, MAX_ID));
        if (e->getStatus() == "Maintenance" || e->getStatus() == "Retired")
            throw runtime_error("Equipment is " + e->getStatus());
        Date today = {1, 1, 2000};
        Booking b(id, custId, e->getId(), 1, today, today, "", "Pending", 0, 0, 0);
        readBooking(b, *e);
        bookings.add(b);
        pending.push(id);
        history.push("New booking request " + to_string(id));
        print("Request queued with ID", id);
        print("Rent", b.rent);
    } else if (ch == 2) {
        processRequests();
    } else if (ch == 3) {
        showList(bookings.items);
    } else if (ch == 4) {
        int by = whole("Search by 1.Booking ID 2.Customer ID 3.Equipment ID: ", 1, 3);
        int key = whole("ID: ", 1, MAX_ID);
        vector<Booking> found;
        for (const Booking &b : bookings.items)
            if ((by == 1 && b.getId() == key) || (by == 2 && b.custId == key) || (by == 3 && b.equipId == key))
                found.push_back(b);
        showList(found);
    } else {
        Booking *b = bookings.get(whole("Booking ID: ", 1, MAX_ID));
        if (b->status != "Pending" && b->status != "Booked")
            throw runtime_error("Not allowed for a " + b->status + " booking");
        Equipment *e = equipments.get(b->equipId);
        if (ch == 5) {
            Booking copy = *b;
            readBooking(copy, *e);
            if (copy.paid > copy.rent) throw runtime_error("New rent is less than the amount already paid");
            *b = copy;
            history.push("Modified booking " + to_string(b->getId()));
        } else {
            b->status = "Cancelled";
            refresh(*e);
            history.push("Cancelled booking " + to_string(b->getId()));
            print("Refund", b->paid);
        }
        b->show();
    }
}

double standardFee(double rate, int days) {
    return rate * days;
}

double peakFee(double rate, int days) {
    return rate * days * 1.5;
}

void returnEquipment() {
    Booking *b = bookings.get(whole("Booking ID: ", 1, MAX_ID));
    if (b->status != "Booked") throw runtime_error("Only a Booked booking can be returned");
    Equipment *e = equipments.get(b->equipId);
    Date ret = askDate("Return date");
    if (ret.number() < b->start.number()) throw invalid_argument("Return date is before start date");
    double (*fee[2])(double, int) = {standardFee, peakFee};
    int season = whole("Late fee 1.Standard 2.Peak season: ", 1, 2);
    double late = fee[season - 1](e->getRate(), max(0, ret.number() - b->end.number()));
    double damage = num("Damage charge (0 if none): ", 0, 1000000);
    string cond = choose("Condition after return: ", CONDITIONS, 4);
    b->extra = late + damage;
    b->status = b->balance() <= 0 ? "Closed" : "Returned";
    e->setCondition(cond);
    if (cond == "Damaged") e->setStatus("Maintenance");
    else refresh(*e);
    history.push("Returned booking " + to_string(b->getId()));
    print("Late fee", late);
    print("Damage charge", damage);
    b->show();
}

void payment() {
    Booking *b = bookings.get(whole("Booking ID: ", 1, MAX_ID));
    if (b->status != "Booked" && b->status != "Returned")
        throw runtime_error("Payment not allowed for a " + b->status + " booking");
    if (b->balance() <= 0) throw runtime_error("Nothing is due");
    print("Due", b->balance());
    b->paid += num("Amount: ", 0.01, b->balance());
    if (b->status == "Returned" && b->balance() <= 0) b->status = "Closed";
    history.push("Payment for booking " + to_string(b->getId()));
    b->show();
}

void maintenanceMenu() {
    int ch = whole("1.Schedule 2.List 3.Search 4.Complete: ", 1, 4);
    if (ch == 2) {
        showList(repairs);
        return;
    }
    if (ch == 1) {
        int next = 1;
        for (const Maintenance &m : repairs) next = max(next, m.getId() + 1);
        Equipment *e = equipments.get(whole("Equipment ID: ", 1, MAX_ID));
        if (e->getStatus() == "Rented" || e->getStatus() == "Retired")
            throw runtime_error("Equipment is " + e->getStatus());
        Date d = askDate("Maintenance date");
        repairs.push_back(Maintenance(next, e->getId(), d, text("Work: "), "Scheduled"));
        e->setStatus("Maintenance");
        history.push("Scheduled maintenance " + to_string(next));
        print("Maintenance ID", next);
        return;
    }
    int id = whole("Maintenance ID: ", 1, MAX_ID);
    auto it = find_if(repairs.begin(), repairs.end(), [id](const Maintenance &m) { return m.getId() == id; });
    if (it == repairs.end()) throw runtime_error("ID " + to_string(id) + " not found");
    if (ch == 4) {
        if (it->getStatus() != "Scheduled") throw runtime_error("Already completed");
        it->complete();
        int equipId = it->getEquipId();
        bool more = any_of(repairs.begin(), repairs.end(), [equipId](const Maintenance &m) {
            return m.getEquipId() == equipId && m.getStatus() == "Scheduled";
        });
        Equipment *e = equipments.get(equipId);
        if (!more && e->getStatus() == "Maintenance") {
            e->setStatus("Available");
            e->setCondition("Good");
            refresh(*e);
        }
        history.push("Completed maintenance " + to_string(id));
    }
    it->show();
}

void dateReport() {
    Date from = askDate("From");
    Date to = askDate("To");
    if (to.number() < from.number()) throw invalid_argument("To date is before From date");
    vector<Booking> found;
    for (const Booking &b : bookings.items)
        if (b.start.number() <= to.number() && b.end.number() >= from.number()) found.push_back(b);
    showList(found);
}

void categoryReport() {
    string key = lower(text("Category (or all): "));
    map<string, int> units, used;
    for (const Equipment &e : equipments.items) {
        if (key != "all" && lower(e.getType()) != key) continue;
        units[e.getType()]++;
        used[e.getType()] += count_if(bookings.items.begin(), bookings.items.end(),
                                      [&e](const Booking &b) { return b.equipId == e.getId() && b.active(); });
    }
    if (units.empty()) cout << "No records found\n";
    for (auto it = units.begin(); it != units.end(); ++it)
        cout << it->first << " | Units " << it->second << " | Bookings " << used[it->first] << endl;
}

void overdueReport() {
    Date today = askDate("Today");
    vector<Booking> found;
    for (const Booking &b : bookings.items)
        if (b.status == "Booked" && b.end.number() < today.number()) found.push_back(b);
    showList(found);
}

void pendingReport() {
    vector<Booking> found;
    for (const Booking &b : bookings.items)
        if ((b.status == "Booked" || b.status == "Returned") && b.balance() > 0) found.push_back(b);
    showList(found);
}

double collected(size_t i) {
    if (i >= bookings.items.size()) return 0;
    const Booking &b = bookings.items[i];
    return (b.active() ? b.paid : 0) + collected(i + 1);
}

void revenueReport() {
    double billed = accumulate(bookings.items.begin(), bookings.items.end(), 0.0,
                               [](double s, const Booking &b) { return s + (b.active() ? b.total() : 0); });
    print("Billed", billed);
    print("Collected", collected(0));
}

void usageReport() {
    int n = equipments.items.size();
    if (n == 0) {
        cout << "No records found\n";
        return;
    }
    int *days = new int[n]();
    for (int i = 0; i < n; i++) {
        for (const Booking &b : bookings.items)
            if (b.equipId == equipments.items[i].getId() && b.active() && b.status != "Pending")
                *(days + i) += b.days();
        cout << equipments.items[i] << " | Booked days " << *(days + i) << endl;
    }
    int best = max_element(days, days + n) - days;
    if (days[best] > 0) print("Most used equipment ID", equipments.items[best].getId());
    delete[] days;
}

bool byRate(const Equipment &a, const Equipment &b) { return a < b; }
bool byType(const Equipment &a, const Equipment &b) { return lower(a.getType()) < lower(b.getType()); }
bool byCapacity(const Equipment &a, const Equipment &b) { return a.getCapacity() < b.getCapacity(); }

void sortReport() {
    int ch = whole("Sort by 1.Rate 2.Type 3.Capacity 4.Booking date: ", 1, 4);
    if (ch == 4) {
        vector<Booking> v = bookings.items;
        sort(v.begin(), v.end(), [](const Booking &a, const Booking &b) { return a.start.number() < b.start.number(); });
        showList(v);
        return;
    }
    bool (*compare[3])(const Equipment &, const Equipment &) = {byRate, byType, byCapacity};
    vector<Equipment> v = equipments.items;
    sort(v.begin(), v.end(), compare[ch - 1]);
    showList(v);
}

void filterReport() {
    vector<Booking> found;
    if (whole("Filter 1.Equipment status 2.Booking status: ", 1, 2) == 1) {
        string s = choose("Status: ", STATES, 4);
        vector<Equipment> matched;
        for (const Equipment &e : equipments.items)
            if (e.getStatus() == s) matched.push_back(e);
        showList(matched);
        return;
    }
    string s = choose("Status: ", BOOK_STATES, 6);
    for (const Booking &b : bookings.items)
        if (b.status == s) found.push_back(b);
    showList(found);
}

void reportMenu() {
    void (*report[8])() = {dateReport, categoryReport, overdueReport, pendingReport,
                           revenueReport, usageReport, sortReport, filterReport};
    cout << "1.Date range 2.Category 3.Overdue 4.Pending payments 5.Revenue 6.Utilization 7.Sort 8.Filter\n";
    report[whole("Choice: ", 1, 8) - 1]();
}

vector<vector<string>> allRows() {
    vector<vector<string>> rows;
    for (const Equipment &e : equipments.items) rows.push_back(e.fields());
    for (const Customer &c : customers.items) rows.push_back(c.fields());
    for (const Booking &b : bookings.items) rows.push_back(b.fields());
    for (const Maintenance &m : repairs) rows.push_back(m.fields());
    return rows;
}

void clearAll() {
    equipments.clear();
    customers.clear();
    bookings.clear();
    repairs.clear();
    pending = queue<int>();
}

void loadRows(const vector<vector<string>> &rows) {
    clearAll();
    try {
        for (const vector<string> &f : rows) {
            if (f.at(0) == "E") {
                equipments.add(Equipment(stoi(f.at(1)), f.at(2), stoi(f.at(3)), stod(f.at(4)), f.at(5), f.at(6)));
            } else if (f[0] == "C") {
                customers.add(Customer(stoi(f.at(1)), f.at(2), f.at(3), f.at(4)));
            } else if (f[0] == "B") {
                bookings.add(Booking(stoi(f.at(1)), stoi(f.at(2)), stoi(f.at(3)), stoi(f.at(4)), toDate(f.at(5)),
                                     toDate(f.at(6)), f.at(7), f.at(8), stod(f.at(9)), stod(f.at(10)), stod(f.at(11))));
                if (f[8] == "Pending") pending.push(stoi(f[1]));
            } else if (f[0] == "M") {
                repairs.push_back(Maintenance(stoi(f.at(1)), stoi(f.at(2)), toDate(f.at(3)), f.at(4), f.at(5)));
            } else {
                throw runtime_error("Unknown record in file");
            }
        }
    } catch (const exception &) {
        clearAll();
        throw;
    }
}

void saveText() {
    if (loadFailed) throw runtime_error("Not saving, so that the damaged " + TEXT_FILE + " is not overwritten");
    ofstream out(TEXT_FILE);
    if (!out) throw runtime_error("Cannot open " + TEXT_FILE);
    for (const vector<string> &row : allRows()) {
        for (size_t i = 0; i < row.size(); i++) out << (i ? "|" : "") << row[i];
        out << endl;
    }
    if (!out) throw runtime_error("Writing " + TEXT_FILE + " failed");
    cout << "Records saved to " << TEXT_FILE << endl;
}

void loadText() {
    ifstream in(TEXT_FILE);
    if (!in) {
        cout << "File " << TEXT_FILE << " not found, starting empty\n";
        return;
    }
    vector<vector<string>> rows;
    string row, field;
    while (getline(in, row)) {
        stringstream ss(row);
        vector<string> f;
        while (getline(ss, field, '|')) f.push_back(field);
        rows.push_back(f);
    }
    loadRows(rows);
    print("Records loaded", rows.size());
}

void writeSize(ofstream &out, size_t n) {
    out.write(reinterpret_cast<const char *>(&n), sizeof n);
}

size_t readSize(ifstream &in) {
    size_t n;
    if (!in.read(reinterpret_cast<char *>(&n), sizeof n) || n > 100000) throw runtime_error("Damaged binary file");
    return n;
}

vector<vector<string>> readBinary() {
    ifstream in(BIN_FILE, ios::binary);
    if (!in) throw runtime_error("File " + BIN_FILE + " not found");
    vector<vector<string>> rows(readSize(in));
    for (vector<string> &row : rows) {
        row.resize(readSize(in));
        for (string &f : row) {
            f.resize(readSize(in));
            if (!f.empty() && !in.read(&f[0], f.size())) throw runtime_error("Damaged binary file");
        }
    }
    return rows;
}

void writeBinary() {
    ofstream out(BIN_FILE, ios::binary);
    if (!out) throw runtime_error("Cannot open " + BIN_FILE);
    vector<vector<string>> rows = allRows();
    writeSize(out, rows.size());
    for (const vector<string> &row : rows) {
        writeSize(out, row.size());
        for (const string &f : row) {
            writeSize(out, f.size());
            out.write(f.data(), f.size());
        }
    }
    out.close();
    if (!out) throw runtime_error("Writing " + BIN_FILE + " failed");
    if (readBinary() != rows) throw runtime_error("Binary check failed");
    print("Binary saved and verified, records", rows.size());
}

void fileMenu() {
    int ch = whole("1.Save text 2.Save and verify binary 3.Load binary: ", 1, 3);
    if (ch == 1) {
        saveText();
    } else if (ch == 2) {
        writeBinary();
    } else {
        loadRows(readBinary());
        loadFailed = false;
        cout << "Records restored from binary\n";
    }
}

void displayAll() {
    vector<const Record *> all;
    for (const Equipment &e : equipments.items) all.push_back(&e);
    for (const Customer &c : customers.items) all.push_back(&c);
    for (const Booking &b : bookings.items) all.push_back(&b);
    for (const Maintenance &m : repairs) all.push_back(&m);
    if (all.empty()) cout << "No records found\n";
    for (const Record *r : all) r->show();
    print("Record objects in memory", Record::getCount());
}

void showHistory() {
    stack<string> copy = history;
    if (copy.empty()) cout << "No activity yet\n";
    while (!copy.empty()) {
        cout << copy.top() << endl;
        copy.pop();
    }
}

int main() {
    cout << fixed << setprecision(2);
    try {
        loadText();
    } catch (const exception &e) {
        loadFailed = true;
        cout << "Load error: " << e.what() << endl;
    }
    while (true) {
        try {
            line("AGRICULTURAL EQUIPMENT RENTAL");
            cout << "1.Equipment\n2.Customers\n3.Bookings\n4.Return\n5.Payment\n6.Maintenance\n"
                 << "7.Reports\n8.Display all\n9.Files\n10.History\n0.Save and exit\n";
            int ch = whole("Choice: ", 0, 10);
            if (ch == 0) break;
            void (*menu[10])() = {equipmentMenu, customerMenu, bookingMenu, returnEquipment, payment,
                                  maintenanceMenu, reportMenu, displayAll, fileMenu, showHistory};
            menu[ch - 1]();
        } catch (const InputEnd &) {
            break;
        } catch (const exception &e) {
            cout << "Error: " << e.what() << endl;
        }
    }
    try {
        saveText();
        writeBinary();
    } catch (const exception &e) {
        cout << "Error: " << e.what() << endl;
    }
    return 0;
}