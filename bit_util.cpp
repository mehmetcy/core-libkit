#include <iostream>
#include <cstdint>

class BitUtils 
{
public:
    // set a specific bit to 1
    static uint8_t setBit(uint8_t data, int bitPosition) 
    {
        return data | (1 << bitPosition);
    }

    // clear a specific bit to 0
    static uint8_t clearBit(uint8_t data, int bitPosition) 
    {
        return data & ~(1 << bitPosition);
    }

    // check if a bit is 1 (True) or 0 (False)
    static bool isBitSet(uint8_t data, int bitPosition) 
    {
        return (data & (1 << bitPosition)) != 0;
    }

    // toggle a bit (0->1 or 1->0)
    static uint8_t toggleBit(uint8_t data, int bitPosition) 
    {
        return data ^ (1 << bitPosition);
    }

    // combine two bytes into one 16-bit integer (High + Low)
    static uint16_t combineBytes(uint8_t highByte, uint8_t lowByte) 
    {
        return (static_cast<uint16_t>(highByte) << 8) | lowByte;
    }
};

int main() 
{
    // decoding an OBD2 RPM response
    // formula: ((A * 256) + B) / 4

    uint8_t byteA = 0x0D; // Example Hex Data
    uint8_t byteB = 0x30;

    uint16_t rawRPM = BitUtils::combineBytes(byteA, byteB);
    float realRPM = rawRPM / 4.0f;

    std::cout << "High Byte: " << (int)byteA << "\n";
    std::cout << "Low Byte:  " << (int)byteB << "\n";
    std::cout << "Combined:  " << rawRPM << "\n";
    std::cout << "Real RPM:  " << realRPM << "\n";

    return 0;
}