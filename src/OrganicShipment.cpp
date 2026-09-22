#include "OrganicShipment.hpp"

using namespace std;

OrganicShipment::OrganicShipment(const string &id, const string &productName,
                                 int quantity, double freshness, double baseDecayRate,
                                 DeliveryType deliveryType)
    : Shipment(id, productName, "organic", quantity, freshness, baseDecayRate, deliveryType) {}

void OrganicShipment::applyDecay(double binModifier)
{
    double rate;
    if (freshness > 50.0)
    {
        rate = baseDecayRate * binModifier;
    }
    else
    {
        rate = 2.0 * baseDecayRate * binModifier;
    }
    freshness -= rate;
    if (freshness <= 0.0)
    {
        freshness = 0.0;
        spoiled = true;
    }
}
