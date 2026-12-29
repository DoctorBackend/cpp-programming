#include <iostream>
#include <cstring>
#include <stdexcept>

#include "printer.h"
#include "network.h"

using namespace std;

// -------------------- PaperTray --------------------

// The tray starts empty and has no paper size assigned.
PaperTray::PaperTray(int maximumCapacity)
    : paperSize(PaperSize::None),
      maximumCapacity(maximumCapacity),
      paperCount(0)
{
    if (maximumCapacity < 0)
    {
        throw invalid_argument("Tray capacity cannot be negative");
    }
}

int PaperTray::getMaximumCapacity() const
{
    return maximumCapacity;
}

int PaperTray::getPaperCount() const
{
    return paperCount;
}

PaperSize PaperTray::getPaperSize() const
{
    return paperSize;
}

void PaperTray::usePaper()
{
    paperCount -= 1;

    cout << "Used 1 " << paperSizePrinter(paperSize)
         << " sheets from tray (now " << paperCount << ")" << endl;
}

void PaperTray::loadPaper(int count, PaperSize size)
{
    // Reject invalid loading requests.
    if (count < 0 || size == PaperSize::None)
    {
        return;
    }

    // Sheets add up only if the size matches; otherwise the tray is replaced.
    int newPaperCount = (size == paperSize) ? paperCount + count : count;

    if (newPaperCount > maximumCapacity)
    {
        cout << "Cannot load " << count << " " << paperSizePrinter(size)
             << " sheets into tray, not enough space" << endl;
        return;
    }

    // Report the removal of any sheets of a different size.
    if (size != paperSize && paperCount > 0)
    {
        cout << "Removing " << paperCount << " " << paperSizePrinter(paperSize)
             << " sheets from tray" << endl;
    }

    paperSize = size;
    paperCount = newPaperCount;

    cout << "Loaded " << count << " " << paperSizePrinter(size)
         << " sheets into tray (now " << paperCount << ")" << endl;
}

// -------------------- InkCartridge --------------------

InkCartridge::InkCartridge(float level) : inkLevel(level)
{
    if (level < 0)
    {
        throw invalid_argument("Ink level cannot be negative");
    }
}

float InkCartridge::getInkLevel() const
{
    return inkLevel;
}

void InkCartridge::useInk(float count)
{
    inkLevel -= count;

    cout << "Used " << count << " units of ink from cartridge (now "
         << inkLevel << ")" << endl;
}

// -------------------- Printer --------------------

// A new printer has no cartridge. No memory is allocated here, so the
// compiler-generated destructor is enough.
Printer::Printer(const char* name, int trayCapacity)
    : name(name), paperTray(trayCapacity), inkCartridge(nullptr)
{
    // An exception lets the caller decide how to handle the error.
    if (name == nullptr)
    {
        throw invalid_argument("Printer name cannot be null");
    }
}

// Returns the string representation of a paper size.
const char* paperSizePrinter(PaperSize size)
{
    switch (size)
    {
        case PaperSize::None:
            return "None";
        case PaperSize::A4:
            return "A4";
        case PaperSize::A3:
            return "A3";
        case PaperSize::Letter:
            return "Letter";
    }

    return "Unknown";
}

const char* Printer::getName() const
{
    return name;
}

void Printer::loadPaper(int count, PaperSize size)
{
    if (count < 0 || size == PaperSize::None)
    {
        return;
    }

    cout << "Loading " << count << " " << paperSizePrinter(size)
         << " sheets into " << name << " tray" << endl;

    paperTray.loadPaper(count, size);
}

void Printer::loadInk(InkCartridge& ink)
{
    cout << "Loading new ink cartridge into " << name << " ("
         << ink.getInkLevel() << " units)" << endl;

    // Keep the address of the real cartridge so its level stays accurate.
    inkCartridge = &ink;
}

void Printer::connect(Network& n)
{
    cout << name << " connects to " << n.getName() << endl;

    n.addPrinter(this);
}

PrinterResponse Printer::print(const char* message, PaperSize size)
{
    if (message == nullptr)
    {
        return PrinterResponse::InvalidMessage;
    }

    if (size != paperTray.getPaperSize())
    {
        return PrinterResponse::PaperSizeDiffers;
    }

    // One unit of ink per character.
    const size_t inkNeeded = strlen(message);

    // Check both resources first so a failed request consumes nothing.
    const bool enoughInk = inkCartridge != nullptr
                           && inkCartridge->getInkLevel() >= inkNeeded;
    const bool enoughPaper = paperTray.getPaperCount() > 0;

    if (!enoughInk && !enoughPaper)
    {
        return PrinterResponse::NotEnoughPaperOrInk;
    }
    if (!enoughInk)
    {
        return PrinterResponse::NotEnoughInk;
    }
    if (!enoughPaper)
    {
        return PrinterResponse::NotEnoughPaper;
    }

    cout << "--- " << message << " --- from " << name << endl;

    paperTray.usePaper();
    inkCartridge->useInk(inkNeeded);

    return PrinterResponse::Success;
}
