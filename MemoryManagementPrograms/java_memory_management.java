import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.ThreadLocalRandom;

public class MemoryManagementDemo {
    
    // Class to demonstrate object lifecycle
    static class DataContainer {
        private List<Integer> data;
        private String name;
        
        public DataContainer(String name, int size) {
            this.name = name;
            this.data = new ArrayList<>(size);
            
            // Fill with random data to simulate real usage
            for (int i = 0; i < size; i++) {
                data.add(ThreadLocalRandom.current().nextInt(1, 1000));
            }
            
            System.out.println("Created " + name + " with " + size + " elements");
        }
        
        public int processData() {
            return data.stream().mapToInt(Integer::intValue).sum();
        }
        
        public void addData(int value) {
            data.add(value);
        }
        
        public List<Integer> getData() {
            return new ArrayList<>(data);  // Defensive copy
        }
        
        @Override
        protected void finalize() throws Throwable {
            System.out.println("Finalizing " + name);
            super.finalize();
        }
    }
    
    public static void main(String[] args) {
        demonstrateObjectLifecycle();
        demonstrateGarbageCollection();
        demonstrateMemoryLeakPrevention();
    }
    
    private static void demonstrateObjectLifecycle() {
        System.out.println("=== Object Lifecycle Demo ===");
        
        // Objects created on heap
        DataContainer container1 = new DataContainer("Container1", 100000);
        DataContainer container2 = new DataContainer("Container2", 200000);
        
        // Process data
        System.out.println("Container1 sum: " + container1.processData());
        System.out.println("Container2 sum: " + container2.processData());
        
        // Create temporary objects
        for (int i = 0; i < 10; i++) {
            DataContainer temp = new DataContainer("Temp" + i, 50000);
            temp.addData(i * 100);
            // temp becomes eligible for GC when loop iteration ends
        }
        
        // Objects will be GC'd when they go out of scope
        System.out.println("Exiting object lifecycle demo");
    }
    
    private static void demonstrateGarbageCollection() {
        System.out.println("\n=== Garbage Collection Demo ===");
        
        // Get initial memory stats
        Runtime runtime = Runtime.getRuntime();
        long initialMemory = runtime.totalMemory() - runtime.freeMemory();
        
        System.out.println("Initial memory usage: " + (initialMemory / 1024 / 1024) + " MB");
        
        // Create many objects to trigger GC
        List<DataContainer> containers = new ArrayList<>();
        
        for (int i = 0; i < 100; i++) {
            containers.add(new DataContainer("GCTest" + i, 10000));
            
            if (i % 20 == 0) {
                long currentMemory = runtime.totalMemory() - runtime.freeMemory();
                System.out.println("Memory after " + i + " objects: " + 
                                 (currentMemory / 1024 / 1024) + " MB");
            }
        }
        
        // Clear references to make objects eligible for GC
        containers.clear();
        
        // Suggest garbage collection
        System.gc();
        
        // Give GC time to run
        try {
            Thread.sleep(1000);
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
        }
        
        long finalMemory = runtime.totalMemory() - runtime.freeMemory();
        System.out.println("Final memory usage: " + (finalMemory / 1024 / 1024) + " MB");
    }
    
    private static void demonstrateMemoryLeakPrevention() {
        System.out.println("\n=== Memory Leak Prevention Demo ===");
        
        // Example of potential memory leak with static collections
        // (Commented out to prevent actual leak)
        /*
        static List<DataContainer> staticList = new ArrayList<>();
        
        for (int i = 0; i < 1000; i++) {
            staticList.add(new DataContainer("Leaked" + i, 1000));
            // These objects won't be GC'd because staticList holds references
        }
        */
        
        // Proper pattern: clear references when done
        List<DataContainer> temporaryList = new ArrayList<>();
        
        for (int i = 0; i < 50; i++) {
            temporaryList.add(new DataContainer("Temporary" + i, 1000));
        }
        
        // Process all containers
        temporaryList.forEach(container -> {
            System.out.println("Processing: " + container.processData());
        });
        
        // Clear references to prevent memory leak
        temporaryList.clear();
        
        System.out.println("Cleared all references - objects eligible for GC");
    }
}