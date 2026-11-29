#ifndef ROUTEWISE_SYSTEM_H
#define ROUTEWISE_SYSTEM_H

#include "trees.h"
#include "graph.h"
using namespace std;    

class RouteWise {
private:
    Records records;
    HashTable hashTable;
    Bst bst;
    Avl avl;
    Graph graph;
    Queue<DeliveryRequest> normalQueue;
    DeliveryHeap urgentHeap;
    HistoryList history;
    Stack<Snapshot*> undoStack;
    long long nextSequence;
    bool running;
    bool storageReady;
    bool dirty;
    void openStorage();
    void saveData();
    bool loadData(istream& input);
    void writeRequests(ostream& output, const DeliveryRequest* items, int count) const;
    bool readRequests(istream& input, DeliveryRequest* items, int count, long long sequence, bool urgent) const;
    bool readSection(istream& input, const string& expected, int& count) const;
    bool readLine(istream& input, string& value) const;
    bool validStatus(const string& status) const;
    string readText(const string& prompt);
    int readInt(const string& prompt, int minimum, int maximum);
    double readWeight();
    int selectLocation(const string& prompt);
    bool selectPair(int& source, int& destination);
    Parcel* selectParcel();
    Parcel* createParcel(int trackingId, int customerId, int source, int destination, double weight, int priority);
    void saveSnapshot(Parcel* parcel);
    void enqueueParcel(Parcel* parcel, bool urgent, int priority, bool remember);
    void initialize();
    void showMenu() const;
    void registerCustomer();
    void registerParcel();
    void searchParcel();
    void addRequest(bool urgent);
    void processNext();
    void markDelivered();
    void undo();
    void displayPending() const;
    void displayRecords();
    void networkMenu();
    void traverseNetwork(bool breadthFirst);
    void findRoute();
    void compareTrees();
    void displayStatistics() const;
    RouteWise(const RouteWise&) = delete;
    RouteWise& operator=(const RouteWise&) = delete;
public:               
    RouteWise();
    ~RouteWise();
    void run();
};

#endif
