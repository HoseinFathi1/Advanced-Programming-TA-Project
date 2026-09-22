#include "RegularShipment.hpp"

using namespace std;

RegularShipment::RegularShipment(const string &id, const string &productName,
                                 int quantity, double freshness, double baseDecayRate,
                                 DeliveryType deliveryType)
    : Shipment(id, productName, "regular", quantity, freshness, baseDecayRate, deliveryType) {}

void RegularShipment::applyDecay(double binModifier)
{
    freshness -= baseDecayRate * binModifier;
    if (freshness <= 0.0)
    {
        freshness = 0.0;
        spoiled = true;
    }
}
