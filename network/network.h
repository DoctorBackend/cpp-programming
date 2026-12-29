#ifndef NETWORK_H
#define NETWORK_H

#include <vector>
#include "printer.h"

class Computer;

class Network
{
public:
    Network(const char* name);

    void displayConnections() const;

    const char* getName() const;

    void addPrinter(Printer* printer);

    void addComputer(Computer* computer);

    bool print(const char* message, PaperSize size);

private:
    const char* name;
    std::vector<Computer*> computers;
    std::vector<Printer*> printers;
};

#endif
