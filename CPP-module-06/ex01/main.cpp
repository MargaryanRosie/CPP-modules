#include "Serializer.hpp"
#include "Data.hpp"
#include <iostream>

int main()
{
    Data myData;

    myData.number = 4567;
    myData.text = "Hello, 4567!";

    Data* ptr = &myData;

    std::cout << "Original pointer: " << ptr << std::endl;

    uintptr_t raw = Serializer::serialize(ptr);

    std::cout << "Serialized value: " << raw << std::endl;

    Data* ptr2 = Serializer::deserialize(raw);

    std::cout << "Deserialized pointer: " << ptr2 << std::endl;

    if (ptr == ptr2)
    {
        std::cout << "Success: pointers are equal!" << std::endl;
    }
    else
    {
        std::cout << "Error: pointers are different!" << std::endl;
    }

    return 0;
}