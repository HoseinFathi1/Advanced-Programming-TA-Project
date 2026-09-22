#include "DedicatedBin.hpp"

using namespace std;

DedicatedBin::DedicatedBin(const string &id, int capacity)
    : Bin(id, capacity, 0.8), currentProductName("") {}

bool DedicatedBin::canAccept(const shared_ptr<Shipment> &shipment) const
{
    if (!currentProductName.empty() && currentProductName != shipment->getProductName())
    {
        return false;
    }
    return getRemainingCapacity() >= shipment->getQuantity();
}

void DedicatedBin::addShipment(const shared_ptr<Shipment> &shipment)
{
    if (currentProductName.empty())
    {
        currentProductName = shipment->getProductName();
    }
    Bin::addShipment(shipment);
}

vector<shared_ptr<Shipment>> DedicatedBin::removeSpoiled()
{
    auto removed = Bin::removeSpoiled();
    if (shipments.empty())
    {
        currentProductName = "";
    }
    return removed;
}

string DedicatedBin::getType() const { return "dedicated"; }
string DedicatedBin::getCurrentProductName() const { return currentProductName; }
