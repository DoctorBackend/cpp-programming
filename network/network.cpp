#include <iostream>
#include <stdexcept>

#include "network.h"
#include "computer.h"

using namespace std;

// -------------------- Network --------------------

Network::Network(const char* name) : name(name)
{
    if (name == nullptr)
    {
        throw invalid_argument("Network name cannot be null");
    }
}

const char* Network::getName() const
{
    return name;
}

void Network::displayConnections() const
{
    cout << name << " is connected to:" << endl;

    cout << " " << printers.size() << " printers:" << endl;
    for (const Printer* printer : printers)
    {
        cout << " " << printer->getName() << endl;
    }

    cout << " " << computers.size() << " computers:" << endl;
    for (const Computer* computer : computers)
    {
        cout << " " << computer->getName() << endl;
    }
}

void Network::addPrinter(Printer* printer)
{
    if (printer != nullptr)
    {
        printers.push_back(printer);
    }
}

void Network::addComputer(Computer* computer)
{
    if (computer != nullptr)
    {
        computers.push_back(computer);
    }
}

bool Network::print(const char* message, PaperSize size)
{
    // Check before streaming: sending a null char* to cout is undefined.
    if (message == nullptr)
    {
        cout << name << " cannot print (invalid message)" << endl;
        return false;
    }

    cout << name << " received request to print \"" << message << "\"" << endl;

    for (Printer* printer : printers)
    {
        const char* reason = "";

        switch (printer->print(message, size))
        {
            case PrinterResponse::Success:
                cout << name << " successfully printed \"" << message
                     << "\" using " << printer->getName() << endl;
                return true;

            // No other printer could accept an invalid message.
            case PrinterResponse::InvalidMessage:
                cout << name << " cannot print (invalid message)" << endl;
                return false;

            case PrinterResponse::NotEnoughInk:
                reason = "not enough ink";
                break;
            case PrinterResponse::NotEnoughPaper:
                reason = "not enough paper";
                break;
            case PrinterResponse::NotEnoughPaperOrInk:
                reason = "not enough ink or paper";
                break;
            case PrinterResponse::PaperSizeDiffers:
                reason = "wrong paper size";
                break;
        }

        // This printer failed, so report why and try the next one.
        cout << name << " cannot print \"" << message << "\" using "
             << printer->getName() << " (" << reason << ")" << endl;
    }

    cout << name << " cannot print message" << endl;
    return false;
}
