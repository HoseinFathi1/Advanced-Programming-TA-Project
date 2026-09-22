#include "Shipment.hpp"
#include <algorithm>

using namespace std;

Shipment::Shipment(const string &id, const string &productName,
                   const string &productCategory, int quantity,
                   double freshness, double baseDecayRate, DeliveryType deliveryType)
    : id(id), productName(productName), productCategory(productCategory),
      quantity(quantity), freshness(freshness), baseDecayRate(baseDecayRate),
      deliveryType(deliveryType), spoiled(false) {}

void Shipment::applyQueueDecay()
{
    freshness -= 2.0 * baseDecayRate;
    if (freshness <= 0.0)
    {
        freshness = 0.0;
        spoiled = true;
    }
}

string Shipment::getId() const { return id; }
string Shipment::getProductName() const { return productName; }
string Shipment::getProductCategory() const { return productCategory; }
int Shipment::getQuantity() const { return quantity; }
double Shipment::getFreshness() const { return freshness; }
double Shipment::getBaseDecayRate() const { return baseDecayRate; }
DeliveryType Shipment::getDeliveryType() const { return deliveryType; }
bool Shipment::isSpoiled() const { return spoiled; }
