#include "routewise.h"
#include <fstream>
using namespace std;

void RouteWise::openStorage()
{
    ifstream input("routewise-data.txt");
    if (input.is_open()) 
    {
        if (!loadData(input))
        {
            cout << "Unable to load routewise-data.txt. The original file has not been changed." << endl;
            cout << "Restore a valid backup or move the file to start a fresh system." << endl;
            running = false;
            return;
        }
        storageReady = true;
        cout << "Saved data loaded successfully." << endl;
    }
    else
    {
        initialize();
        storageReady = true;
        cout << "New system initialized with the default city network." << endl;
        saveData();
    }
}

bool RouteWise::readLine(istream& input, string& value) const
{
    if (!getline(input, value))
    {
        return false;
    }
    if (!value.empty() && value[value.size() - 1] == '\r') 
    {
        value.erase(value.size() - 1);
    }
    return true;
}

bool RouteWise::readSection(istream& input, const string& expected, int& count) const 
{
    string name;
    string rest;
    return (input >> name >> count) && name == expected && count >= 0 && readLine(input, rest) && rest.empty();
}

bool RouteWise::validStatus(const string& status) const {
    return status == "Registered" || status == "Pending Normal" || status == "Pending Urgent" || status == "Dispatched" || status == "Delivered";
}

void RouteWise::writeRequests(ostream& output, const DeliveryRequest* items, int count) const {
    for (int i = 0; i < count; i++) {
        output << items[i].parcel->trackingId << ' ' << items[i].priority << ' ' << items[i].arrivalSequence << endl;
    }
}

bool RouteWise::readRequests(istream& input, DeliveryRequest* items, int count, long long sequence, bool urgent) const {
    string rest;
    for (int i = 0; i < count; i++) {
        int trackingId;
        if (!(input >> trackingId >> items[i].priority >> items[i].arrivalSequence) || !readLine(input, rest) || !rest.empty()) {
            return false;
        }
        items[i].parcel = hashTable.search(trackingId);
        if (trackingId <= 0 || items[i].parcel == nullptr || items[i].priority < 1 || items[i].priority > 5 || items[i].arrivalSequence < 1 || items[i].arrivalSequence >= sequence) {
            return false;
        }
        if (!urgent && (items[i].priority != 1 || (i > 0 && items[i - 1].arrivalSequence >= items[i].arrivalSequence))) {
            return false;
        }
        if (urgent && i > 0) {
            const DeliveryRequest& parent = items[(i - 1) / 2];
            if (items[i].priority > parent.priority || (items[i].priority == parent.priority && items[i].arrivalSequence < parent.arrivalSequence)) {
                return false;
            }
        }
        for (int j = 0; j < i; j++) {
            if (items[j].parcel == items[i].parcel || items[j].arrivalSequence == items[i].arrivalSequence) {
                return false;
            }
        }
    }
    return true;
}

void RouteWise::saveData() {
    if (!storageReady) {
        return;
    }
    dirty = true;
    ofstream output("routewise-data.txt");
    if (!output.is_open()) {
        cout << "Warning: Unable to open routewise-data.txt for saving." << endl;
        return;
    }
    output.precision(17);
    output << "ROUTEWISE 1" << endl;
    output << "NEXT_SEQUENCE " << nextSequence << endl;
    output << "LOCATIONS " << graph.size() << endl;
    for (int i = 0; i < graph.size(); i++) {
        output << graph.getName(i) << endl;
    }
    output << "ROADS " << graph.getRoadCount() << endl;
    for (int i = 0; i < graph.size(); i++) {
        for (int j = i + 1; j < graph.size(); j++) {
            int weight = graph.getRoadWeight(i, j);
            if (weight > 0) {
                output << i << ' ' << j << ' ' << weight << endl;
            }
        }
    }
    output << "CUSTOMERS " << records.getCustomerCount() << endl;
    for (int i = 0; i < records.getCustomerCount(); i++) {
        const Customer* customer = records.getCustomer(i);
        output << customer->customerId << endl << customer->name << endl << customer->phoneNumber << endl << customer->address << endl;
    }
    output << "PARCELS " << records.getParcelCount() << endl;
    for (int i = 0; i < records.getParcelCount(); i++) {
        const Parcel* parcel = records.getParcel(i);
        output << parcel->trackingId << ' ' << parcel->customerId << ' ' << graph.findLocation(parcel->source) << ' ' << graph.findLocation(parcel->destination) << ' ' << parcel->weight << ' ' << parcel->priority << endl;
        output << parcel->status << endl;
    }
    int normalCount = normalQueue.size();
    int urgentCount = urgentHeap.size();
    DeliveryRequest* normalItems = new DeliveryRequest[normalCount];
    DeliveryRequest* urgentItems = new DeliveryRequest[urgentCount];
    normalQueue.copyTo(normalItems);
    urgentHeap.copyTo(urgentItems);
    output << "NORMAL " << normalCount << endl;
    writeRequests(output, normalItems, normalCount);
    output << "URGENT " << urgentCount << endl;
    writeRequests(output, urgentItems, urgentCount);
    delete[] normalItems;
    delete[] urgentItems;
    output << "HISTORY " << history.size() << endl;
    history.writeRecords(output);
    int undoCount = undoStack.size();
    Snapshot** snapshots = new Snapshot*[undoCount];
    undoStack.copyTo(snapshots);
    output << "UNDO " << undoCount << endl;
    for (int i = undoCount - 1; i >= 0; i--) {
        Snapshot* snapshot = snapshots[i];
        output << snapshot->parcel->trackingId << ' ' << snapshot->previousPriority << ' ' << snapshot->nextSequence << ' ' << snapshot->historyCount << endl;
        output << snapshot->previousStatus << endl;
        output << "NORMAL " << snapshot->normalCount << endl;
        writeRequests(output, snapshot->normalItems, snapshot->normalCount);
        output << "URGENT " << snapshot->urgentCount << endl;
        writeRequests(output, snapshot->urgentItems, snapshot->urgentCount);
    }
    delete[] snapshots;
    output << "END" << endl;
    output.close();
    if (!output) {
        cout << "Warning: Data could not be saved completely." << endl;
        return;
    }
    dirty = false;
}

bool RouteWise::loadData(istream& input) {
    string text;
    string label;
    int count;
    if (!readLine(input, text) || text != "ROUTEWISE 1") {
        return false;
    }
    if (!(input >> label >> nextSequence) || label != "NEXT_SEQUENCE" || nextSequence < 1 || !readLine(input, text) || !text.empty()) {
        return false;
    }
    if (!readSection(input, "LOCATIONS", count)) {
        return false;
    }
    for (int i = 0; i < count; i++) {
        if (!readLine(input, text) || graph.addLocation(text) == -1) {
            return false;
        }
    }
    if (!readSection(input, "ROADS", count)) {
        return false;
    }
    for (int i = 0; i < count; i++) {
        int source;
        int destination;
        int weight;
        if (!(input >> source >> destination >> weight) || !readLine(input, text) || !text.empty() || source < 0 || source >= graph.size() ||destination < 0 || destination >= graph.size() || source == destination || weight <= 0 || weight > 1000000 || graph.getRoadWeight(source, destination) != 0 || !graph.addRoad(source, destination, weight))
        {
            return false;
        }
    }
    if (!readSection(input, "CUSTOMERS", count)) {
        return false;
    }
    for (int i = 0; i < count; i++) {
        int customerId;
        string name;
        string phoneNumber;
        string address;
        if (!(input >> customerId) || customerId <= 0 || !readLine(input, text) || !text.empty() || !readLine(input, name) || !readLine(input, phoneNumber) || !readLine(input, address) || name.empty() || phoneNumber.empty() || address.empty() || records.addCustomer(customerId, name, phoneNumber, address) == nullptr) {
            return false;
        }
    }
    if (!readSection(input, "PARCELS", count)) {
        return false;
    }
    for (int i = 0; i < count; i++) {
        int trackingId;
        int customerId;
        int source;
        int destination;
        double weight;
        int priority;
        string status;
        if (!(input >> trackingId >> customerId >> source >> destination >> weight >> priority) || trackingId <= 0 || customerId <= 0 || source < 0 || source >= graph.size() || destination < 0 || destination >= graph.size() || source == destination || priority < 1 || priority > 5 || !(weight > 0 && weight <= 1000000) || !readLine(input, text) || !text.empty() || !readLine(input, status) || !validStatus(status))
        {
            return false;
        }
        Parcel* parcel = createParcel(trackingId, customerId, source, destination, weight, priority);
        if (parcel == nullptr) {
            return false;
        }
        parcel->status = status;
    }
    int parcelCount = records.getParcelCount();
    int normalCount;
    int urgentCount;
    if (!readSection(input, "NORMAL", normalCount) || normalCount > parcelCount) {
        return false;
    }
    DeliveryRequest* normalItems = new DeliveryRequest[normalCount];
    bool valid = readRequests(input, normalItems, normalCount, nextSequence, false);
    if (valid) {
        for (int i = 0; i < normalCount; i++) {
            if (normalItems[i].parcel->status != "Pending Normal" || normalItems[i].parcel->priority != normalItems[i].priority) {
                valid = false;
            }
        }
    }
    if (valid) {
        normalQueue.restore(normalItems, normalCount);
    }
    delete[] normalItems;
    if (!valid || !readSection(input, "URGENT", urgentCount) || urgentCount > parcelCount - normalCount) {
        return false;
    }
    DeliveryRequest* urgentItems = new DeliveryRequest[urgentCount];
    valid = readRequests(input, urgentItems, urgentCount, nextSequence, true);
    if (valid) {
        for (int i = 0; i < urgentCount; i++) {
            if (urgentItems[i].parcel->status != "Pending Urgent" || urgentItems[i].parcel->priority != urgentItems[i].priority) {
                valid = false;
            }
        }
    }
    if (valid) {
        for (int i = 0; i < normalCount; i++) {
            for (int j = 0; j < urgentCount; j++) {
                if (normalItems[i].arrivalSequence == urgentItems[j].arrivalSequence || normalItems[i].parcel == urgentItems[j].parcel) {
                    valid = false;
                }
            }
        }
    }
    if (valid) {
        urgentHeap.restore(urgentItems, urgentCount);
    }
    delete[] urgentItems;
    if (!valid) {
        return false;
    }
    int pendingNormal = 0;
    int pendingUrgent = 0;
    for (int i = 0; i < parcelCount; i++) {
        const Parcel* parcel = records.getParcel(i);
        if (parcel->status == "Pending Normal") {
            pendingNormal++;
        }
        else if (parcel->status == "Pending Urgent") {
            pendingUrgent++;
        }
    }
    if (pendingNormal != normalCount || pendingUrgent != urgentCount || !readSection(input, "HISTORY", count) || count > 2LL * parcelCount) {
        return false;
    }
    for (int i = 0; i < count; i++) {
        int trackingId;
        string status;
        if (!(input >> trackingId) || trackingId <= 0 || hashTable.search(trackingId) == nullptr || !readLine(input, text) || !text.empty() || !readLine(input, status) || (status != "Dispatched" && status != "Delivered")) {
            return false;
        }
        history.append(trackingId, status);
    }
    if (!readSection(input, "UNDO", count) || count > 3LL * parcelCount) {
        return false;
    }
    for (int i = 0; i < count; i++) {
        Snapshot* snapshot = new Snapshot;
        int trackingId;
        valid = (input >> trackingId >> snapshot->previousPriority >> snapshot->nextSequence >> snapshot->historyCount) && readLine(input, text) && text.empty() && readLine(input, snapshot->previousStatus);
        if (valid) {
            snapshot->parcel = hashTable.search(trackingId);
            valid = trackingId > 0 && snapshot->parcel != nullptr && validStatus(snapshot->previousStatus) && snapshot->previousPriority >= 1 && snapshot->previousPriority <= 5 && snapshot->nextSequence >= 1 && snapshot->nextSequence <= nextSequence && snapshot->historyCount >= 0 && snapshot->historyCount <= history.size();
        }
        if (valid) {
            valid = readSection(input, "NORMAL", snapshot->normalCount) && snapshot->normalCount <= parcelCount;
        }
        if (valid) {
            snapshot->normalItems = new DeliveryRequest[snapshot->normalCount];
            valid = readRequests(input, snapshot->normalItems, snapshot->normalCount, snapshot->nextSequence, false);
        }
        if (valid) {
            valid = readSection(input, "URGENT", snapshot->urgentCount) && snapshot->urgentCount <= parcelCount - snapshot->normalCount;
        }
        if (valid) {
            snapshot->urgentItems = new DeliveryRequest[snapshot->urgentCount];
            valid = readRequests(input, snapshot->urgentItems, snapshot->urgentCount, snapshot->nextSequence, true);
        }
        if (!valid) {
            delete snapshot;
            return false;
        }
        undoStack.push(snapshot);
    }
    if (!readLine(input, text) || text != "END") {
        return false;
    }
    return !(input >> text) && input.eof();
}
