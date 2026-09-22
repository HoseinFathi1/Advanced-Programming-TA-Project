#pragma once

#include <string>
#include <sstream>
#include "Warehouse.hpp"

using namespace std;

class IOHandle
{
private:
    Warehouse warehouse;

    void getCommand();
    void findOperation(const string& command, istringstream& inputStream);
    void createBin(istringstream& inputStream);
    void receiveShipment(istringstream& inputStream);
    void receiveDirectShipment(
        istringstream& inputStream,
        const string& shipmentId
    );
    void receiveBulkShipment(
        istringstream& inputStream,
        const string& shipmentId
    );
    void tick(istringstream& inputStream);
    void checkSpoilage();
public:
    void run();
};
