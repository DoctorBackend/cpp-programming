#ifndef PRINTER_H
#define PRINTER_H

class Network;

class InkCartridge
{
public:
    InkCartridge(float level);

    float getInkLevel() const;

    void useInk(float count);

private:
    float inkLevel;
};

enum class PaperSize
{
    None,
    A4,
    A3,
    Letter
};

enum class PrinterResponse
{
    Success,
    NotEnoughPaper,
    NotEnoughInk,
    NotEnoughPaperOrInk,
    PaperSizeDiffers,
    InvalidMessage
};

const char* paperSizePrinter(PaperSize size);

class PaperTray
{
public:
    PaperTray(int maximumCapacity);

    int getMaximumCapacity() const;

    int getPaperCount() const;

    PaperSize getPaperSize() const;

    void usePaper();

    void loadPaper(int count, PaperSize size);

private:
    PaperSize paperSize;
    const int maximumCapacity;
    int paperCount;
};

class Printer
{
public:
    Printer(const char* name, int trayCapacity);

    void loadPaper(int count, PaperSize size);

    void loadInk(InkCartridge& ink);

    void connect(Network& n);

    PrinterResponse print(const char* message, PaperSize size);

    const char* getName() const;

private:
    const char* name;
    PaperTray paperTray;
    InkCartridge* inkCartridge; // Not owned. Null until loadInk() is called.
};

#endif
