#ifndef COMPUTER_H
#define COMPUTER_H

#include "printer.h"

class Network;

class Computer
{
public:
    Computer(const char* name);

    void connect(Network& n);

    void print(const char* message, PaperSize size);

    const char* getName() const;

private:
    const char* name;
    Network* network; // Not owned. Null until connect() is called.
};

#endif
