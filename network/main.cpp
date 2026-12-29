#include <iostream>

#include "network.h"
#include "printer.h"
#include "computer.h"

using namespace std;

int main()
{
    cout << "=================================\n"
         << "We start configuring our network:\n"
         << "=================================\n"
         << endl;

    // The main network comes online
    Network mainNetwork("DoC-net");

    // An Epson EP-101 printer with a 10-sheet tray
    Printer epson("EP-101", 10);

    // Load a cartridge and A4 paper. The cartridge is shared with the
    // printer, not copied, so it must stay alive while the printer is used.
    InkCartridge ink1(20);
    epson.loadInk(ink1);
    epson.loadPaper(10, PaperSize::A4);

    // An HP LaserJet printer with a 5-sheet tray
    Printer hp("LaserJet", 5);

    InkCartridge ink2(15);
    hp.loadInk(ink2);
    hp.loadPaper(1, PaperSize::A4);

    // Two computers are powered on
    Computer laptop("Laptop");
    Computer desktop("Desktop");

    // Connect the printers, then the computers
    epson.connect(mainNetwork);
    hp.connect(mainNetwork);
    laptop.connect(mainNetwork);
    desktop.connect(mainNetwork);

    // Print "Hello world" from the laptop
    laptop.print("Hello world", PaperSize::A4);

    // Several print attempts from the desktop
    desktop.print("Testing", PaperSize::A4);
    desktop.print("Important memo", PaperSize::A4);
    desktop.print("Lecture notes", PaperSize::A4);

    cout << endl;

    // Replace the Epson cartridge and switch to A3 paper
    InkCartridge ink3(30);
    epson.loadInk(ink3);
    epson.loadPaper(10, PaperSize::A3);

    // Try the important message again
    desktop.print("Lecture notes", PaperSize::A4);

    cout << endl;

    // 30 sheets exceeds the tray capacity, so this is rejected
    epson.loadPaper(30, PaperSize::A4);

    // Reload with a smaller amount
    epson.loadPaper(5, PaperSize::A4);

    desktop.print("Lecture notes", PaperSize::A4);

    cout << endl;

    // Finally, display the network's connections
    mainNetwork.displayConnections();

    cout << endl
         << "=================================\n"
         << "We finish configuring our network\n"
         << "=================================\n";

    return 0;
}
