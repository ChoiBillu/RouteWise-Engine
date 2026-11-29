#ifndef ROUTEWISE_RECORDS_H
#define ROUTEWISE_RECORDS_H

#include <iostream>
#include <string>
using namespace std;

struct Customer {
    int customerId;
    string name;
    string phoneNumber;
    string address;
};

struct Parcel {
    int trackingId;
    int customerId;
    string source;
    string destination;
    double weight;
    int priority;
    string status;
};

class Records {
private:
    Customer** customers;
    Parcel** parcels;
    int customerCount;
    int parcelCount;
    int customerCapacity;
    int parcelCapacity;
    void growCustomers();
    void growParcels();
    bool trackingIdExists(int trackingId) const;
    Records(const Records&) = delete;
    Records& operator=(const Records&) = delete;
public:
    Records();
    ~Records();
    Customer* findCustomer(int customerId) const;
    Customer* addCustomer(int customerId, const string& name, const string& phoneNumber, const string& address);
    Parcel* addParcel(int trackingId, int customerId, const string& source, const string& destination, double weight, int priority);
    int getCustomerCount() const;
    int getParcelCount() const;
    bool removeParcel(int trackingId);
    Customer* getCustomer(int index) const;
    Parcel* getParcel(int index) const;
};

class HashTable {
private:
    Parcel** slots;
    int capacity;
    int count;
    int findSlot(int trackingId) const;
    void grow();
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;
public:
    HashTable();
    ~HashTable();
    bool insert(Parcel* parcel);
    Parcel* search(int trackingId) const;
    int getCapacity() const;
    int getCount() const;
};

void displayParcelHeader();
void displayParcel(const Parcel* parcel);

#endif
