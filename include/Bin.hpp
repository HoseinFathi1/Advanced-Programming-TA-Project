#pragma once

#include <string>
#include <vector>
#include <memory>
#include "Shipment.hpp"

using namespace std;

class Bin
{
protected:
    string id;
    int capacity;
    int usedCapacity;
    double modifier;
    vector<shared_ptr<Shipment>> shipments;

public:
    Bin(const string &id, int capacity, double modifier);
    virtual ~Bin() = default;
    virtual bool canAccept(const shared_ptr<Shipment> &shipment) const;
    virtual void addShipment(const shared_ptr<Shipment> &shipment);
    void tick();
    virtual vector<shared_ptr<Shipment>> removeSpoiled();
    string getId() const;
    int getCapacity() const;
    int getUsedCapacity() const;
    int getRemainingCapacity() const;
    double getModifier() const;
    string getBinType() const;
    virtual string getType() const = 0;
    const vector<shared_ptr<Shipment>> &getShipments() const;
};
