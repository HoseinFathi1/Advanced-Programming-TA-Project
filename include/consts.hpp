#pragma once

#include <string>

using namespace std;

enum class DeliveryType
{
    DIRECT,
    BULK
};

const string CREATE_BIN = "create_bin";
const string RECEIVE_SHIPMENT = "receive_shipment";
const string TICK = "tick";
const string CHECK_SPOILAGE = "check_spoilage";
const string DIRECT = "DIRECT";
const string BULK = "BULK";