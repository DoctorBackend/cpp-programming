#include <iostream>
#include <stdexcept>

#include "computer.h"
#include "network.h"

using namespace std;

// -------------------- Computer --------------------

Computer::Computer(const char* name) : name(name), network(nullptr)
{
    if (name == nullptr)
    {
        throw invalid_argument("Computer name cannot be null");
    }
}

void Computer::connect(Network& n)
{
    cout << name << " connects to " << n.getName() << endl;

    // Remember the network for later print requests.
    network = &n;
    network->addComputer(this);
}

const char* Computer::getName() const
{
    return name;
}

void Computer::print(const char* message, PaperSize size)
{
    // A computer cannot print without a network connection.
    if (network == nullptr)
    {
        return;
    }

    // Check before streaming: sending a null char* to cout is undefined.
    if (message == nullptr)
    {
        cout << name << " cannot print (invalid message)" << endl;
        return;
    }

    cout << endl;
    cout << name << " wants to print \"" << message << "\"" << endl;

    if (!network->print(message, size))
    {
        cout << name << " cannot print message" << endl;
    }
}
