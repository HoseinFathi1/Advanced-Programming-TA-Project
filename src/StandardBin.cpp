#include "StandardBin.hpp"

using namespace std;

StandardBin::StandardBin(const string &id, int capacity)
    : Bin(id, capacity, 1.0) {}

bool StandardBin::canAccept(const shared_ptr<Shipment> &shipment) const
{
    return getRemainingCapacity() >= shipment->getQuantity();
}

string StandardBin::getType() const { return "standard"; }
