#include <fstream>
#include <iostream>
#include <cstdint>

int main()
{
    std::ifstream file("C:\\Users\\d4rklord\\Desktop\\maldev-labs\\02-xor-payload-loader\\loader.exe", std::ios::binary); // Change the path to your binary file.

    if(!file.is_open())
    {
        std::cout << "Cannot open the file" << std::endl;
        return 1;
    }

    char signature[2] = {};

    file.read(signature, 2);

    if(!file)
    {
        std::cout << "Cannot read the file" << std::endl;
        return 1;
    }

    if(signature[0] == 'M' && signature[1] == 'Z')
    {
        std::cout << "[+] MZ signature is found" << std::endl;
    }
    else
    {
        std::cout << "[-] MZ signature is not found" << std::endl;
        return 1;
    }

    std::uint32_t e_lfanew = 0;

    file.seekg(0x3C, std::ios::beg);

    file.read(reinterpret_cast<char*>(&e_lfanew),sizeof(e_lfanew));

    if(!file)
    {
        std::cout << "Cannot read e_lfanew" << std::endl;
        return 1;
    }
    std::cout << std::hex << "e_lfanew 0x" << e_lfanew << std::endl;

    file.seekg(e_lfanew, std::ios::beg);

    char ntSignature[4] = {};
    file.read(ntSignature, 4);
    
    if(!file)
    {
        std::cout << "Cannot read NT signature" << std::endl;
        return 1;
    }

    if (ntSignature[0] == 'P' && ntSignature[1] == 'E' && ntSignature[2] == '\0' && ntSignature[3] == '\0')
    {
        std::cout << "[+] PE signature is found" << std::endl;
    }
    else
    {
        std::cout << "[-] Invalid PE signature" << std::endl;
        return 1;
    }

    std::uint16_t machine = 0;
    std::uint16_t numberOfSections = 0;

    file.read(reinterpret_cast<char*>(&machine), sizeof(machine));
    file.read(reinterpret_cast<char*>(&numberOfSections), sizeof(numberOfSections));

    if(!file)
    {
        std::cout << "Cannot read File Header" << std::endl;
        return 1;
    }
    std::cout << std::hex << "Machine: 0x" << machine << std::endl;
    std::cout << std::hex << "Number of sections: " << numberOfSections << std::endl;

    file.seekg(e_lfanew + 4 + 16, std::ios::beg);
    std::uint16_t sizeOfOptionalHeader = 0;

    file.read(reinterpret_cast<char*>(&sizeOfOptionalHeader), sizeof(sizeOfOptionalHeader));

    if(!file)
    {
        std::cout << "Cannot read Optional Header size" << std::endl;
        return 1;
    }

    std::uint32_t sectionTableOffset = e_lfanew + 4 + 20 + sizeOfOptionalHeader;
    file.seekg(sectionTableOffset, std::ios::beg);

    std::cout << std::hex << "Size of Optional Header: 0x" << sizeOfOptionalHeader << std::endl;

    std::cout << "Section Table offset: 0x" << sectionTableOffset << std::endl;

    for (int i = 0; i < numberOfSections; i++)
    {
    std::uint32_t sectionOffset = sectionTableOffset + i * 40;

    file.seekg(sectionOffset, std::ios::beg);

    char sectionName[9] = {};
    file.read(sectionName, 8);

    std::uint32_t virtualAddress = 0;
    std::uint32_t sizeOfRawData = 0;
    std::uint32_t pointerToRawData = 0;

    file.seekg(sectionOffset + 12, std::ios::beg);

    file.read(reinterpret_cast<char*>(&virtualAddress), sizeof(virtualAddress));

    file.read(reinterpret_cast<char*>(&sizeOfRawData), sizeof(sizeOfRawData));

    file.read(reinterpret_cast<char*>(&pointerToRawData), sizeof(pointerToRawData));

    if (!file)
    {
        std::cout << "Cannot read section" << std::endl;
        return 1;
    }

    std::cout << std::dec << "\nSection " << i + 1 << std::endl;

    std::cout << "Name: " << sectionName << std::endl;

    std::cout << std::hex << "Virtual Address: 0x" << virtualAddress << std::endl << "Size of Raw Data: 0x" << sizeOfRawData << std::endl << "Pointer to Raw Data: 0x" << pointerToRawData << std::endl;
}

    return 0;
}