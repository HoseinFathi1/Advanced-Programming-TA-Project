#pragma once

#include <string>
#include <vector>
#include <memory>
#include <map>
#include "Bin.hpp"
#include "DedicatedBin.hpp"
#include "Shipment.hpp"

using namespace std;

class Warehouse {
private:
    int currentTime;
    map<string, shared_ptr<Bin>> bins;
    vector<shared_ptr<Shipment>> waitingQueue;
    vector<string> allShipmentIds;

    int binIdNum(const string& binId) const;

    string tryPlaceShipment(const shared_ptr<Shipment>& shipment);

    void processQueue();

    bool shipmentIdExists(const string& id) const;

public:
    Warehouse();

    void createBin(const string& binId, int capacity, const string& binType);

    void receiveShipment(const string& shipmentId, const string& deliveryTypeStr,
                         const string& binIdOrProduct,
                         const string& productName,
                         const string& productCategory,
                         int quantity, double freshness, double decayRate,
                         bool hasBinId);

    void tick(int timeUnits);

    void checkSpoilage();
};
