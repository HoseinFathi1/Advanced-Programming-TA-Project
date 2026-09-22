#pragma once

#include "Bin.hpp"

using namespace std;

class DedicatedBin : public Bin
{
private:
    string currentProductName;

public:
    DedicatedBin(const string &id, int capacity);
    bool canAccept(const shared_ptr<Shipment> &shipment) const override;
    void addShipment(const shared_ptr<Shipment> &shipment);
    vector<shared_ptr<Shipment>> removeSpoiled();
    string getType() const override;
    string getCurrentProductName() const;
};
