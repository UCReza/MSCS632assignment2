#include <iostream>
#include <string>
#include <typeinfo>

template<typename T>
T processData(T value) {
    std::cout << "Processing: " << value 
              << ", Type: " << typeid(T).name() << std::endl;
    return value * 2;
}

int main() {
    // Explicit typing required
    int intResult = processData(5);           // Must be int
    double doubleResult = processData(3.14);  // Must be double
    std::string stringResult = processData(std::string("Hello"));
    
    // Type conversion must be explicit
    int x = 5;
    double y = static_cast<double>(x);  // Explicit conversion
    
    std::cout << "Results: " << intResult << ", " 
              << doubleResult << ", " << stringResult << std::endl;
    
    return 0;
}