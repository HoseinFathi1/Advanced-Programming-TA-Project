#pragma once

#include <string>
#include <sstream>

class IOHandle
{
public:
    void run();

private:
    void getCommand();
    void findOperation(const std::string& command, std::istringstream& iss);

    void createBin(std::istringstream& iss);

    void receiveShipment(std::istringstream& iss);
    void receiveDirectShipment(std::istringstream& iss, const std::string& shipmentId);
    void receiveBulkShipment(std::istringstream& iss, const std::string& shipmentId);

    void tick(std::istringstream& iss);
    void checkSpoilage();
};