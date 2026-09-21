#include "IOHandle.hpp"
#include <iostream>
#include "consts.hpp"
#include <sstream>

using namespace std;

void IOHandle::run()
{
    string line;
    getCommand(line);

};

void getCommand(string line)
{
    while (getline(cin, line))
    {
        if (line.empty())
            continue;

        istringstream iss(line);
        string command;
        iss >> command;
        findOperation(command);
    }
};

void findOperation(string command)
{
    if ()
};
void createBin()
{
}