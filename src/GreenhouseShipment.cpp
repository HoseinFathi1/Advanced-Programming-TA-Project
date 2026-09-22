#include "GreenhouseShipment.hpp"

using namespace std;

GreenhouseShipment::GreenhouseShipment(const string &id, const string &productName,
                                       int quantity, double freshness, double baseDecayRate,
                                       DeliveryType deliveryType)
    : Shipment(id, productName, "greenhouse", quantity, freshness, baseDecayRate, deliveryType) {}

void GreenhouseShipment::applyDecay(double)
{
    freshness -= baseDecayRate;
    if (freshness <= 0.0)
    {
        freshness = 0.0;
        spoiled = true;
    }
}
