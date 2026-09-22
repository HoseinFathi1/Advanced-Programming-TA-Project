#include "Bin.hpp"

using namespace std;

Bin::Bin(const string &id, int capacity, double modifier)
    : id(id), capacity(capacity), usedCapacity(0), modifier(modifier) {}

bool Bin::canAccept(const shared_ptr<Shipment> &shipment) const
{
    return (getRemainingCapacity() >= shipment->getQuantity());
}

void Bin::addShipment(const shared_ptr<Shipment> &shipment)
{
    usedCapacity += shipment->getQuantity();
    shipments.push_back(shipment);
}

void Bin::tick()
{
    for (auto &s : shipments)
    {
        if (!s->isSpoiled())
        {
            s->applyDecay(modifier);
        }
    }
}

vector<shared_ptr<Shipment>> Bin::removeSpoiled()
{
    vector<shared_ptr<Shipment>> removed;
    vector<shared_ptr<Shipment>> remaining;
    for (auto &s : shipments)
    {
        if (s->isSpoiled())
        {
            usedCapacity -= s->getQuantity();
            removed.push_back(s);
        }
        else
        {
            remaining.push_back(s);
        }
    }
    shipments = remaining;
    return removed;
}

string Bin::getId() const { return id; }
int Bin::getCapacity() const { return capacity; }
int Bin::getUsedCapacity() const { return usedCapacity; }
int Bin::getRemainingCapacity() const { return capacity - usedCapacity; }
double Bin::getModifier() const { return modifier; }
const vector<shared_ptr<Shipment>> &Bin::getShipments() const { return shipments; }
string Bin::getBinType() const
{
    return getType();
}
