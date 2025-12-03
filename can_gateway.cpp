#include <iostream>
#include <vector>
#include <cstring> 
#include <iomanip> 

// classic CAN frame (max 8 bytes)
struct ClassicCanFrame 
{
    uint32_t id;
    uint8_t dlc;       // data length code (0-8)
    uint8_t data[8];
};

// CAN FD frame (max 64 bytes)
struct CanFdFrame 
{
    uint32_t id;
    uint8_t dlc;       // data length code (0-15)
    uint8_t length;    // actual length in bytes (0-64)
    uint8_t data[64];
    bool brs;          // bit rate switch (Fast data phase)
    bool esi;          // error state indicator
};

class CanGateway 
{
public:
    // maps DLC code to actual byte length for CAN FD
    // FD DLC Table: 9->12, 10->16, 11->20, 12->24, 13->32, 14->48, 15->64
    static uint8_t getFdLengthFromDlc(uint8_t dlc) {
        if (dlc <= 8) return dlc;
        switch (dlc) {
        case 9: return 12;
        case 10: return 16;
        case 11: return 20;
        case 12: return 24;
        case 13: return 32;
        case 14: return 48;
        default: return 64; // DLC 15
        }
    }

    /**
     * Converts a Classic CAN frame to a CAN FD frame.
     * * @param input The Standard CAN Frame
     * @param target_dlc The target DLC size for the FD frame (e.g., 15 for 64 bytes)
     * @param padding_byte The byte to fill the empty space with (e.g., 0xCC or 0x00)
     */
    static CanFdFrame convertToFd(const ClassicCanFrame& input, uint8_t target_dlc, uint8_t padding_byte = 0x00) 
    {
        CanFdFrame output;

        // copy ID
        output.id = input.id;

        // control flags
        output.brs = true;  
        output.esi = false;

        // target length
        output.dlc = target_dlc;
        output.length = getFdLengthFromDlc(target_dlc);

        // copy data
        // first, fill the whole buffer with padding byte
        std::memset(output.data, padding_byte, 64);     //  padding byte means mock data, we need mock value to complete the empty buffer

        // copy the actual data from Classic CAN (max 8 bytes)
        uint8_t bytes_to_copy = (input.dlc > 8) ? 8 : input.dlc;
        std::memcpy(output.data, input.data, bytes_to_copy);

        return output;
    }
};

int main() 
{
    // reading engine RPM, mock values
    // ID: 0x123, Data: [0x05, 0xDC] (1500 RPM), DLC: 2 
    ClassicCanFrame stdcanFrame;
    stdcanFrame.id = 0x123;
    stdcanFrame.dlc = 2;
    stdcanFrame.data[0] = 0x05;
    stdcanFrame.data[1] = 0xDC;

    std::cout << "--- INPUT: Classic CAN ---\n";
    std::cout << "ID: 0x" << std::hex << stdcanFrame.id << "\n";
    std::cout << "Data: ";
    for (int i = 0; i < stdcanFrame.dlc; ++i)
        std::cout << std::setw(2) << std::setfill('0') << (int)stdcanFrame.data[i] << " ";
    std::cout << "\n\n";

    // convert to CAN FD with 64 Byte payload (DLC 15), padded with 0xCC
    CanFdFrame newFrame = CanGateway::convertToFd(stdcanFrame, 15, 0xCC);

    std::cout << "--- OUTPUT: CAN FD (Gateway) ---\n";
    std::cout << "ID: 0x" << std::hex << newFrame.id << "\n";
    std::cout << "BRS: " << (newFrame.brs ? "ON" : "OFF") << "\n";
    std::cout << "Length: " << std::dec << (int)newFrame.length << " Bytes\n";
    std::cout << "Data: ";

    // Print first 16 bytes to keep output clean
    for (int i = 0; i < newFrame.length; ++i) {
        if (i == 8) std::cout << "| "; // Visual separator where real data ends
        std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)newFrame.data[i] << " ";
    }
    std::cout << "\n";

    return 0;
}