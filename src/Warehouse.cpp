#include "Warehouse.hpp"
#include "StandardBin.hpp"
#include "ColdBin.hpp"
#include "DedicatedBin.hpp"
#include "RegularShipment.hpp"
#include "OrganicShipment.hpp"
#include "GreenhouseShipment.hpp"

#include <iostream>
#include <algorithm>

using namespace std;

Warehouse::Warehouse() : currentTime(0) {}

bool Warehouse::shipmentIdExists(const string &id) const
{
    for (const auto &sid : allShipmentIds)
    {
        if (sid == id)
            return true;
    }
    return false;
}

int Warehouse::binIdNum(const string &binId) const
{
    string num = binId.substr(1);
    try
    {
        return stoi(num);
    }
    catch (...)
    {
        return 0;
    }
}

void Warehouse::createBin(const string &binId, int capacity, const string &binType)
{
    if (bins.count(binId))
    {
        cout << "Error: A bin with this ID already exists" << endl;
        return;
    }
    if (binType != "standard" && binType != "cold_storage" && binType != "dedicated")
    {
        cout << "Error: Invalid bin type" << endl;
        return;
    }
    if (capacity <= 0)
    {
        cout << "Error: Invalid capacity" << endl;
        return;
    }

    shared_ptr<Bin> bin;
    if (binType == "standard")
    {
        bin = make_shared<StandardBin>(binId, capacity);
    }
    else if (binType == "cold_storage")
    {
        bin = make_shared<ColdBin>(binId, capacity);
    }
    else
    {
        bin = make_shared<DedicatedBin>(binId, capacity);
    }
    bins[binId] = bin;
    cout << "Success: Storage bin " << binId << " created successfully" << endl;
}

static shared_ptr<Shipment> makeShipment(
    const string &shipmentId, const string &productName,
    const string &productCategory, int quantity,
    double freshness, double decayRate, DeliveryType deliveryType)
{
    if (productCategory == "regular")
    {
        return make_shared<RegularShipment>(shipmentId, productName, quantity, freshness, decayRate, deliveryType);
    }
    else if (productCategory == "organic")
    {
        return make_shared<OrganicShipment>(shipmentId, productName, quantity, freshness, decayRate, deliveryType);
    }
    else
    {
        return make_shared<GreenhouseShipment>(shipmentId, productName, quantity, freshness, decayRate, deliveryType);
    }
}

static vector<string> sortedBinIds(const map<string, shared_ptr<Bin>> &bins)
{
    vector<string> ids;
    for (const auto &kv : bins)
        ids.push_back(kv.first);
    sort(ids.begin(), ids.end(), [](const string &a, const string &b)
         {
        int na = stoi(a.substr(1));
        int nb = stoi(b.substr(1));
        return na < nb; });
    return ids;
}

static bool bulkCompatible(const shared_ptr<Bin> &bin, const shared_ptr<Shipment> &shipment)
{
    if (bin->getType() == "standard" && shipment->getProductCategory() == "organic")
    {
        return false;
    }

    if (bin->getType() == "standard" || bin->getType() == "cold_storage")
    {
        for (const auto &existing : bin->getShipments())
        {
            const string &existingCat = existing->getProductCategory();
            const string &newCat = shipment->getProductCategory();
            if ((existingCat == "regular" && newCat == "greenhouse") ||
                (existingCat == "greenhouse" && newCat == "regular"))
            {
                return false;
            }
        }
    }

    return true;
}

string Warehouse::tryPlaceShipment(const shared_ptr<Shipment> &shipment)
{
    auto sortedIds = sortedBinIds(bins);

    for (const auto &bid : sortedIds)
    {
        auto &bin = bins[bid];
        if (bin->getType() == "dedicated" && bin->canAccept(shipment))
        {
            auto *dedicated = dynamic_cast<DedicatedBin *>(bin.get());
            dedicated->addShipment(shipment);
            return bid;
        }
    }

    for (const auto &bid : sortedIds)
    {
        auto &bin = bins[bid];
        if (bin->getType() == "dedicated")
            continue;

        if (bin->canAccept(shipment) && bulkCompatible(bin, shipment))
        {
            bin->addShipment(shipment);
            return bid;
        }
    }

    return "";
}

void Warehouse::receiveShipment(const string &shipmentId, const string &deliveryTypeStr,
                                const string &binIdOrProduct,
                                const string &productName,
                                const string &productCategory,
                                int quantity, double freshness, double decayRate,
                                bool /*hasBinId*/)
{
    if (shipmentIdExists(shipmentId))
    {
        cout << "Error: A shipment with this ID already exists" << endl;
        return;
    }

    if (productCategory != "regular" && productCategory != "organic" && productCategory != "greenhouse")
    {
        cout << "Error: Invalid product category" << endl;
        return;
    }

    if (quantity <= 0 || freshness < 1.0 || freshness > 100.0 || decayRate <= 0.0)
    {
        cout << "Error: Invalid shipment parameters" << endl;
        return;
    }

    DeliveryType deliveryType = (deliveryTypeStr == "DIRECT") ? DeliveryType::DIRECT : DeliveryType::BULK;

    auto shipment = makeShipment(shipmentId, productName, productCategory, quantity, freshness, decayRate, deliveryType);

    if (deliveryType == DeliveryType::DIRECT)
    {
        string targetBinId = binIdOrProduct;

        if (!bins.count(targetBinId))
        {
            cout << "Error: Bin " << targetBinId << " does not exist" << endl;
            return;
        }

        auto &bin = bins[targetBinId];

        if (bin->getType() == "dedicated")
        {
            auto *dedicated = dynamic_cast<DedicatedBin *>(bin.get());
            if (!dedicated->getCurrentProductName().empty() &&
                dedicated->getCurrentProductName() != productName)
            {
                cout << "Error: Incompatible product type for dedicated bin" << endl;
                return;
            }
        }

        if (!bin->canAccept(shipment))
        {
            cout << "Error: Bin capacity exceeded" << endl;
            return;
        }

        bin->addShipment(shipment);
        allShipmentIds.push_back(shipmentId);
        cout << "Success: Shipment " << shipmentId << " stored in bin " << targetBinId << endl;
    }
    else
    {
        string placedBin = tryPlaceShipment(shipment);
        allShipmentIds.push_back(shipmentId);

        if (!placedBin.empty())
        {
            cout << "Success: Shipment " << shipmentId << " stored in bin " << placedBin << endl;
        }
        else
        {
            waitingQueue.push_back(shipment);
            cout << "Success: Shipment " << shipmentId << " added to waiting queue" << endl;
        }
    }
}

void Warehouse::processQueue()
{
    vector<shared_ptr<Shipment>> remaining;
    for (auto &shipment : waitingQueue)
    {
        string placedBin = tryPlaceShipment(shipment);
        if (placedBin.empty())
        {
            remaining.push_back(shipment);
        }
    }
    waitingQueue = remaining;
}

void Warehouse::tick(int timeUnits)
{
    if (timeUnits < 0)
    {
        cout << "Error: Invalid time units" << endl;
        return;
    }

    for (int t = 0; t < timeUnits; t++)
    {
        for (auto &kv : bins)
        {
            kv.second->tick();
        }

        vector<shared_ptr<Shipment>> aliveInQueue;
        for (auto &s : waitingQueue)
        {
            s->applyQueueDecay();
            if (!s->isSpoiled())
            {
                aliveInQueue.push_back(s);
            }
            else
            {
                auto it = find(allShipmentIds.begin(), allShipmentIds.end(), s->getId());
                if (it != allShipmentIds.end())
                {
                    allShipmentIds.erase(it);
                }
            }
        }
        waitingQueue = aliveInQueue;

        currentTime++;
    }

    processQueue();

    cout << "Success: Time advanced by " << timeUnits << " units" << endl;
}

void Warehouse::checkSpoilage()
{
    auto sortedIds = sortedBinIds(bins);
    vector<pair<string, shared_ptr<Shipment>>> spoiledList;

    for (const auto &bid : sortedIds)
    {
        auto &bin = bins[bid];
        auto spoiled = bin->removeSpoiled();
        for (auto &s : spoiled)
        {
            spoiledList.push_back({bid, s});
            auto it = find(allShipmentIds.begin(), allShipmentIds.end(), s->getId());
            if (it != allShipmentIds.end())
            {
                allShipmentIds.erase(it);
            }
        }
    }

    if (spoiledList.empty())
    {
        cout << "No spoiled product found." << endl;
    }
    else
    {
        cout << "Spoiled shipments removed:" << endl;
        for (auto &p : spoiledList)
        {
            cout << "- Bin " << p.first << ": Shipment " << p.second->getId()
                 << " (" << p.second->getProductName() << ", "
                 << p.second->getQuantity() << " units)" << endl;
        }
    }
}
