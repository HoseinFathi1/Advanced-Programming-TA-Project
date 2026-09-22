#include "IOHandle.hpp"
#include <iostream>
#include "consts.hpp"
#include <sstream>

using namespace std;

void IOHandle::run()
{
    getCommand();
}

void IOHandle::getCommand()
{
    string line;

    while (getline(cin, line))
    {
        if (line.empty())
            continue;

        istringstream iss(line);
        string command;
        iss >> command;
        findOperation(command, iss);
    }
}

void IOHandle::findOperation(const string &command, istringstream &iss)
{
    if (command == CREATE_BIN)
        createBin(iss);
    else if (command == RECEIVE_SHIPMENT)
        receiveShipment(iss);
    else if (command == TICK)
        tick(iss);
    else if (command == CHECK_SPOILAGE)
        checkSpoilage();
    
}

void IOHandle::createBin(istringstream &iss)
{
    string binId, binType;
    int capacity;

    iss >> binId >> capacity >> binType;

    warehouse.createBin(binId, capacity, binType);
}
void IOHandle::receiveShipment(istringstream& iss)
{
    string shipmentId, deliveryType;

    iss >> shipmentId >> deliveryType;

    if (deliveryType == DIRECT)
    {
        receiveDirectShipment(iss, shipmentId);
    }
    else if (deliveryType == BULK)
    {
        receiveBulkShipment(iss, shipmentId);
    }
}


void IOHandle::receiveDirectShipment(istringstream& iss, const string& shipmentId)
{
    string binId, productName, productCategory;
    int quantity;
    double freshness, decayRate;

    iss >> binId
        >> productName
        >> productCategory
        >> quantity
        >> freshness
        >> decayRate;

    warehouse.receiveShipment(
        shipmentId,
        DIRECT,
        binId,
        productName,
        productCategory,
        quantity,
        freshness,
        decayRate,
        true
    );
}

void IOHandle::receiveBulkShipment(istringstream& iss, const string& shipmentId)
{
    string productName, productCategory;
    int quantity;
    double freshness, decayRate;

    iss >> productName
        >> productCategory
        >> quantity
        >> freshness
        >> decayRate;

    warehouse.receiveShipment(
        shipmentId,
        BULK,
        "",
        productName,
        productCategory,
        quantity,
        freshness,
        decayRate,
        false
    );
}

void IOHandle::tick(istringstream &iss)
{
    int timeUnits;

    iss >> timeUnits;

    warehouse.tick(timeUnits);
}

void IOHandle::checkSpoilage()
{
    warehouse.checkSpoilage();
}