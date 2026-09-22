#pragma once

#include "Bin.hpp"

class ColdBin : public Bin {
public:
    ColdBin(const std::string& id, int capacity);

    bool canAccept(const std::shared_ptr<Shipment>& shipment) const override;

    std::string getType() const override;
};
