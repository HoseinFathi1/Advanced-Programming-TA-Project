#pragma once

#include <string>
#include "DeliveryType.hpp"

using namespace std;

class Shipment {
protected:
    string id;
    string productName;
    string productCategory;
    int quantity;
    double freshness;
    double baseDecayRate;
    DeliveryType deliveryType;
    bool spoiled;

public:
    Shipment(const string& id, const string& productName,
             const string& productCategory, int quantity,
             double freshness, double baseDecayRate, DeliveryType deliveryType);

    virtual ~Shipment() = default;

    virtual void applyDecay(double binModifier) = 0;

    void applyQueueDecay();

    string getId() const;
    string getProductName() const;
    string getProductCategory() const;
    int getQuantity() const;
    double getFreshness() const;
    double getBaseDecayRate() const;
    DeliveryType getDeliveryType() const;
    bool isSpoiled() const;
};
