#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

/****************************************
Spencer Kitchen
Computer Science Fall 2026
Lab 6 - Binary to Decimal Conversion
****************************************/

// Function prototypes

// Pre: The output stream is ready.
// Post: The binary and decimal column headings are displayed.
void displayHeadings();


// Pre: BinaryIn.dat is open and ready to be read.
// Post: All binary numbers in the file have been processed and their results have been displayed.
void processFile(std::ifstream& inFile);


// Pre: The input file is open, digit contains the first character of the line, and numeric totals fit in an int.
// Post: The binary number is converted to decimal, leading zeros are removed, and badDigit indicates whether invalid input was found.
// Reading stops at a newline or the end of the file.
void readBinary(std::ifstream& inFile, char& digit,
                std::string& binary, int& decimal, bool& badDigit);


// Pre: badDigit indicates whether the input is invalid. If false, binary and decimal contain valid results.
// Post: The binary number and decimal equivalent are displayed, or "Bad digit on input" is displayed.
void displayResults(std::string binary, int decimal, bool badDigit);

// Pre: BinaryIn.dat is available; numeric totals fit in an int.
// Post: Results are displayed, or a file error is reported.
int main()
{
    std::ifstream inFile;
    inFile.open("BinaryIn.dat");

    if (!inFile)
    {
        std::cout << "Error opening file." << std::endl;
        return 1;
    }

    displayHeadings();
    processFile(inFile);
    inFile.close();
    return 0;
}

void displayHeadings()
{
    std::cout << std::setw(20) << "Binary Number"
              << std::setw(22) << "Decimal Equivalent" << std::endl;
}

void processFile(std::ifstream& inFile)
{
    char digit;
    std::string binary;
    int decimal;
    bool badDigit;

    inFile.get(digit);
    while (inFile)
    {
        readBinary(inFile, digit, binary, decimal, badDigit);
        displayResults(binary, decimal, badDigit);
        inFile.get(digit);
    }
}

void readBinary(std::ifstream& inFile, char& digit,
                std::string& binary, int& decimal, bool& badDigit)
{
    bool started = false;
    binary = "";
    decimal = 0;
    badDigit = false;

    while (inFile && digit != '\n')
    {
        if (digit == '0' || digit == '1')
        {
            started = true;
            if (!badDigit)
            {
                if (digit == '1')
                    decimal = decimal * 2 + 1;
                else
                    decimal = decimal * 2 + 0;

                if (digit == '1' || binary != "")
                    binary = binary + digit;
            }
        }
        else if (digit != ' ' || started)
        {
            badDigit = true;
        }
        inFile.get(digit);
    }

    if (!started)
        badDigit = true;
    if (binary == "")
        binary = "0";
}

void displayResults(std::string binary, int decimal, bool badDigit)
{
    if (badDigit)
        std::cout << "Bad digit on input" << std::endl;
    else
        std::cout << std::setw(20) << binary
                  << std::setw(22) << decimal << std::endl;
}
