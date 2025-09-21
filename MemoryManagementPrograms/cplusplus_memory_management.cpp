#include <iostream>
#include <vector>
#include <memory>
#include <chrono>
#include <string>

class DataProcessor {
private:
    int* data;
    size_t size;
    std::string name;

public:
    // Constructor with dynamic allocation
    DataProcessor(const std::string& n, size_t s) : name(n), size(s) {
        data = new int[size];
        for (size_t i = 0; i < size; i++) {
            data[i] = static_cast<int>(i + 1);
        }
        std::cout << "Allocated " << name << " with " << size << " integers ("
                  << (size * sizeof(int) / 1024) << " KB)" << std::endl;
    }
    
    // Destructor for cleanup (RAII)
    ~DataProcessor() {
        delete[] data;
        std::cout << "Freed memory for " << name << " (" 
                  << (size * sizeof(int) / 1024) << " KB)" << std::endl;
    }
    
    // Copy constructor (Rule of Three)
    DataProcessor(const DataProcessor& other) 
        : name(other.name + "_copy"), size(other.size) {
        data = new int[size];
        for (size_t i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
        std::cout << "Copy constructor called for " << name << std::endl;
    }
    
    // Assignment operator (Rule of Three)
    DataProcessor& operator=(const DataProcessor& other) {
        if (this != &other) {
            // Clean up existing resources
            delete[] data;
            
            // Copy new data
            name = other.name + "_assigned";
            size = other.size;
            data = new int[size];
            for (size_t i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
            std::cout << "Assignment operator called for " << name << std::endl;
        }
        return *this;
    }
    
    // Move constructor (Rule of Five)
    DataProcessor(DataProcessor&& other) noexcept 
        : name(std::move(other.name)), size(other.size), data(other.data) {
        other.data = nullptr;
        other.size = 0;
        std::cout << "Move constructor called for " << name << std::endl;
    }
    
    // Move assignment operator (Rule of Five)
    DataProcessor& operator=(DataProcessor&& other) noexcept {
        if (this != &other) {
            delete[] data;
            
            name = std::move(other.name);
            size = other.size;
            data = other.data;
            
            other.data = nullptr;
            other.size = 0;
            std::cout << "Move assignment called for " << name << std::endl;
        }
        return *this;
    }
    
    int calculateSum() const {
        int sum = 0;
        for (size_t i = 0; i < size; i++) {
            sum += data[i];
        }
        return sum;
    }
    
    void printData() const {
        std::cout << name << " data: ";
        for (size_t i = 0; i < size && i < 10; i++) {
            std::cout << data[i] << " ";
        }
        if (size > 10) std::cout << "... (" << size << " total)";
        std::cout << std::endl;
    }
    
    const std::string& getName() const { return name; }
    size_t getSize() const { return size; }
};

// Smart pointer demonstration
void smartPointerDemo() {
    std::cout << "\n=== Smart Pointer Demo ===" << std::endl;
    
    // unique_ptr - exclusive ownership
    {
        std::cout << "Creating unique_ptr:" << std::endl;
        std::unique_ptr<DataProcessor> uniquePtr = 
            std::make_unique<DataProcessor>("UniqueData", 1000);
        
        std::cout << "Sum: " << uniquePtr->calculateSum() << std::endl;
        
        // Transfer ownership
        std::unique_ptr<DataProcessor> transferred = std::move(uniquePtr);
        // uniquePtr is now nullptr
        
        std::cout << "Transferred ownership" << std::endl;
    } // transferred automatically deleted here
    
    // shared_ptr - shared ownership
    {
        std::cout << "\nCreating shared_ptr:" << std::endl;
        std::shared_ptr<DataProcessor> sharedPtr1 = 
            std::make_shared<DataProcessor>("SharedData", 500);
        
        std::cout << "Reference count: " << sharedPtr1.use_count() << std::endl;
        
        {
            std::shared_ptr<DataProcessor> sharedPtr2 = sharedPtr1;
            std::cout << "Reference count after copy: " << sharedPtr1.use_count() << std::endl;
            
            std::cout << "Sum from ptr2: " << sharedPtr2->calculateSum() << std::endl;
        } // sharedPtr2 goes out of scope
        
        std::cout << "Reference count after scope: " << sharedPtr1.use_count() << std::endl;
    } // sharedPtr1 goes out of scope, object deleted
}

// Memory management demonstration
void memoryManagementDemo() {
    std::cout << "\n=== Memory Management Demo ===" << std::endl;
    
    {
        std::cout << "Stack allocation:" << std::endl;
        DataProcessor stackProcessor("StackData", 100);
        stackProcessor.printData();
        
        std::cout << "\nHeap allocation (raw pointer):" << std::endl;
        DataProcessor* heapProcessor = new DataProcessor("HeapData", 200);
        heapProcessor->printData();
        
        // Manual cleanup required
        delete heapProcessor;
        
        std::cout << "\nExiting scope..." << std::endl;
    } // stackProcessor automatically destroyed
    
    std::cout << "Back in main scope" << std::endl;
}

// RAII demonstration
class FileManager {
private:
    std::string filename;
    bool isOpen;
    
public:
    FileManager(const std::string& name) : filename(name), isOpen(false) {
        std::cout << "Opening file: " << filename << std::endl;
        isOpen = true;  // Simulate file opening
    }
    
    ~FileManager() {
        if (isOpen) {
            std::cout << "Closing file: " << filename << std::endl;
            isOpen = false;  // Simulate file closing
        }
    }
    
    void write(const std::string& data) {
        if (isOpen) {
            std::cout << "Writing to " << filename << ": " << data << std::endl;
        }
    }
};

void raiiDemo() {
    std::cout << "\n=== RAII Demo ===" << std::endl;
    
    {
        FileManager file("test.txt");
        file.write("Hello, World!");
        file.write("This is RAII in action.");
    } // file automatically closed when destructor is called
    
    std::cout << "File automatically cleaned up" << std::endl;
}

int main() {
    memoryManagementDemo();
    smartPointerDemo();
    raiiDemo();
    return 0;
}