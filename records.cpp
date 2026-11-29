#include "records.h"
using namespace std;

Records::Records() 
{
    customerCapacity = 4;
    parcelCapacity = 4;
    customerCount = 0;
    parcelCount = 0;
    customers = new Customer*[customerCapacity];
    parcels = new Parcel*[parcelCapacity];
}

Records::~Records()
{
    for (int i = 0; i < customerCount; i++) 
    {
        delete customers[i];
    }
    for (int i = 0; i < parcelCount; i++)
    {
        delete parcels[i];
    }
    delete[] customers;
    delete[] parcels;
}

// Increase customer array capacity when it becomes full.
void Records::growCustomers()
{
    customerCapacity *= 2;
    Customer** next = new Customer*[customerCapacity];
    for (int i = 0; i < customerCount; i++) 
    {
        next[i] = customers[i];
    }
    delete[] customers;
    customers = next;
}

// Increase parcel array capacity 
void Records::growParcels()
{
    parcelCapacity *= 2;
    Parcel** next = new Parcel*[parcelCapacity];
    for (int i = 0; i < parcelCount; i++)
    {
        next[i] = parcels[i];
    }
    delete[] parcels;
    parcels = next;
}

// Find a customer using their customer ID.
Customer* Records::findCustomer(int customerId) const 
{
    for (int i = 0; i < customerCount; i++) 
    {
        if (customers[i]->customerId == customerId)
        {
            return customers[i];
        }
    }
    return nullptr;
}

// Add a new customer after checking for duplicate IDs
Customer* Records::addCustomer(int customerId, const string& name, const string& phoneNumber, const string& address) {
    if (findCustomer(customerId) != nullptr)
    {
        return nullptr;
    }
    if (customerCount == customerCapacity)
    {
        growCustomers();
    }
    Customer* customer = new Customer;
    customer->customerId = customerId;
    customer->name = name;
    customer->phoneNumber = phoneNumber;
    customer->address = address;
    customers[customerCount] = customer;
    customerCount++;
    return customer;
}


bool Records::trackingIdExists(int trackingId) const
{
    for (int i = 0; i < parcelCount; i++)
    {
        if (parcels[i]->trackingId == trackingId)
        {
            return true;
        }
    }
    return false;
}

// Add a parcel after validating its customer and tracking ID.
Parcel* Records::addParcel(int trackingId, int customerId, const string& source, const string& destination, double weight, int priority)
{
    if (findCustomer(customerId) == nullptr)
    {
        return nullptr;
    }
    if (trackingIdExists(trackingId))
    {
        return nullptr;
    }
    if (parcelCount == parcelCapacity) {
        growParcels();
    }
    Parcel* parcel = new Parcel;
    parcel->trackingId = trackingId;
    parcel->customerId = customerId;
    parcel->source = source;
    parcel->destination = destination;
    parcel->weight = weight;
    parcel->priority = priority;
    parcel->status = "Registered";
    parcels[parcelCount] = parcel;
    parcelCount++;
    return parcel;
}

int Records::getCustomerCount() const
{
    return customerCount;
}

int Records::getParcelCount() const 
{
    return parcelCount;
}

Customer* Records::getCustomer(int index) const 
{
    if (index < 0 || index >= customerCount)
    {
        return nullptr;
    }
    return customers[index];
}

Parcel* Records::getParcel(int index) const 
{
    if (index < 0 || index >= parcelCount)
    {
        return nullptr;
    }
    return parcels[index];
}

bool Records::removeParcel(int trackingId)
{
    for (int i = 0; i < parcelCount; i++)
    {
        if (parcels[i]->trackingId == trackingId)
        {
            delete parcels[i];

            for (int j = i; j < parcelCount - 1; j++)
            {
                parcels[j] = parcels[j + 1];
            }

            parcelCount--;
            return true;
        }
    }
    return false;
}

HashTable::HashTable()
{
    capacity = 16;
    count = 0;
    slots = new Parcel*[capacity]();
}

HashTable::~HashTable()
{
    delete[] slots;
}

// Find an empty slot or an existing tracking ID using linear probing
int HashTable::findSlot(int trackingId) const
{
    int index = trackingId % capacity;
    for (int i = 0; i < capacity; i++) 
    {
        if (slots[index] == nullptr || slots[index]->trackingId == trackingId) 
        {
            return index;
        }
        index = (index + 1) % capacity;
    }
    return -1;
}

// Double the hash table capacity and reinsert existing parcels.
void HashTable::grow()
{
    int oldCapacity = capacity;
    Parcel** oldSlots = slots;
    capacity *= 2;
    slots = new Parcel*[capacity]();
    for (int i = 0; i < oldCapacity; i++)
    {
        if (oldSlots[i] != nullptr) 
        {
            slots[findSlot(oldSlots[i]->trackingId)] = oldSlots[i];
        }
    }
    delete[] oldSlots;
}

// Insert a parcel into the hash table if its tracking ID is valid and unique.
bool HashTable::insert(Parcel* parcel)
{
    if (parcel == nullptr || parcel->trackingId <= 0 || search(parcel->trackingId) != nullptr) 
    {
        return false;
    }
    if (count + 1 > capacity / 2)
    {
        grow();
    }
    slots[findSlot(parcel->trackingId)] = parcel;
    count++;
    return true;
}

Parcel* HashTable::search(int trackingId) const 
{
    if (trackingId <= 0) 
    {
        return nullptr;
    }
    int index = findSlot(trackingId);
    if (index == -1)
    {
        return nullptr;
    }
    return slots[index];
}

int HashTable::getCapacity() const
{
    return capacity;
}

int HashTable::getCount() const 
{
    return count;
}

void displayParcelHeader() 
{
    cout << "Tracking ID\tCustomer ID\tWeight (kg)\tPriority\tStatus" << endl;
}

void displayParcel(const Parcel* parcel) 
{
    cout << parcel->trackingId << "\t\t" << parcel->customerId << "\t\t" << parcel->weight << "\t\t" << parcel->priority << "\t\t" << parcel->status << endl;
    cout << "\tRoute: " << parcel->source << " -> " << parcel->destination << endl;
}
