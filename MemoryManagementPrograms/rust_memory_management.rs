use std::collections::HashMap;
use std::rc::Rc;
use std::cell::RefCell;

// Basic ownership demonstration
fn ownership_demo() {
    println!("=== Ownership Demo ===");
    
    // Ownership of heap-allocated data
    let mut data = vec![1, 2, 3, 4, 5];
    println!("Original data: {:?}", data);
    
    // Borrowing (immutable reference)
    let sum = calculate_sum(&data);
    println!("Sum (via borrowing): {}", sum);
    
    // Mutable borrowing
    modify_data(&mut data);
    println!("Modified data: {:?}", data);
    
    // Move ownership
    let moved_data = data;
    // data is no longer accessible here - compile error if used:
    // println!("Original data: {:?}", data); // Error: borrow of moved value
    
    println!("Moved data: {:?}", moved_data);
}

fn calculate_sum(arr: &Vec<i32>) -> i32 {
    arr.iter().sum()
}

fn modify_data(arr: &mut Vec<i32>) {
    arr.push(6);
    arr.push(7);
}

// Advanced ownership with custom types
struct DataProcessor {
    name: String,
    values: Vec<i32>,
}

impl DataProcessor {
    fn new(name: String, values: Vec<i32>) -> Self {
        println!("Creating DataProcessor: {}", name);
        DataProcessor { name, values }
    }
    
    fn process(&self) -> i32 {
        println!("Processing data in: {}", self.name);
        self.values.iter().sum()
    }
    
    fn add_value(&mut self, value: i32) {
        self.values.push(value);
    }
    
    // Method that takes ownership
    fn consume_and_transform(mut self, multiplier: i32) -> Vec<i32> {
        println!("Consuming DataProcessor: {}", self.name);
        self.values.iter().map(|x| x * multiplier).collect()
    }
}

impl Drop for DataProcessor {
    fn drop(&mut self) {
        println!("Dropping DataProcessor: {}", self.name);
    }
}

// Borrowing rules demonstration
fn borrowing_demo() {
    println!("\n=== Borrowing Rules Demo ===");
    
    let mut processor = DataProcessor::new(
        "Test Processor".to_string(),
        vec![10, 20, 30]
    );
    
    // Multiple immutable borrows are allowed
    let result1 = processor.process();
    let result2 = processor.process();
    println!("Results: {}, {}", result1, result2);
    
    // Mutable borrow
    processor.add_value(40);
    println!("After adding value: {:?}", processor.values);
    
    // Consuming the processor
    let transformed = processor.consume_and_transform(2);
    println!("Transformed values: {:?}", transformed);
    
    // processor is no longer accessible after being consumed
}

// Smart pointers demonstration
fn smart_pointers_demo() {
    println!("\n=== Smart Pointers Demo ===");
    
    // Rc for shared ownership
    let shared_data = Rc::new(vec![1, 2, 3, 4, 5]);
    
    println!("Reference count: {}", Rc::strong_count(&shared_data));
    
    {
        let shared_ref1 = Rc::clone(&shared_data);
        let shared_ref2 = Rc::clone(&shared_data);
        
        println!("Reference count: {}", Rc::strong_count(&shared_data));
        println!("Shared data: {:?}", shared_ref1);
    }
    
    println!("Reference count after scope: {}", Rc::strong_count(&shared_data));
    
    // RefCell for interior mutability
    let mutable_data = RefCell::new(vec![10, 20, 30]);
    
    {
        let mut borrowed = mutable_data.borrow_mut();
        borrowed.push(40);
    }
    
    println!("Modified data: {:?}", mutable_data.borrow());
    
    // Combining Rc and RefCell for shared mutable data
    let shared_mutable = Rc::new(RefCell::new(HashMap::new()));
    
    {
        let clone1 = Rc::clone(&shared_mutable);
        let clone2 = Rc::clone(&shared_mutable);
        
        clone1.borrow_mut().insert("key1", "value1");
        clone2.borrow_mut().insert("key2", "value2");
        
        println!("Shared mutable data: {:?}", shared_mutable.borrow());
    }
}

fn main() {
    ownership_demo();
    borrowing_demo();
    smart_pointers_demo();
}