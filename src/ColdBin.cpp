#include "ColdBin.hpp"

using namespace std;

ColdBin::ColdBin(const string &id, int capacity)
    : Bin(id, capacity, 0.5) {}

bool ColdBin::canAccept(const shared_ptr<Shipment> &shipment) const
{
    return getRemainingCapacity() >= shipment->getQuantity();
}

string ColdBin::getType() const { return "cold_storage"; }
