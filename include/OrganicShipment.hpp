#pragma once

#include "Shipment.hpp"

class OrganicShipment : public Shipment {
public:
    OrganicShipment(const std::string& id, const std::string& productName,
                    int quantity, double freshness, double baseDecayRate,
                    DeliveryType deliveryType);

    void applyDecay(double binModifier) override;
};
