#pragma once

#include "Shipment.hpp"

class GreenhouseShipment : public Shipment {
public:
    GreenhouseShipment(const std::string& id, const std::string& productName,
                       int quantity, double freshness, double baseDecayRate,
                       DeliveryType deliveryType);

    void applyDecay(double binModifier) override;
};
