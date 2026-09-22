#pragma once

#include "Bin.hpp"

class StandardBin : public Bin {
public:
    StandardBin(const std::string& id, int capacity);

    bool canAccept(const std::shared_ptr<Shipment>& shipment) const override;

    std::string getType() const override;
};
