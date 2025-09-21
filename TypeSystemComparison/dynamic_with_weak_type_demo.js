function processData(value) {
    console.log(`Processing: ${value}, Type: ${typeof value}`);
    return value * 2;
}

// Type coercion examples
let result1 = processData(5);        // Number: 5 * 2 = 10
let result2 = processData("Hello");  // String: "Hello" * 2 = NaN
let result3 = processData("5");      // String: "5" * 2 = 10 (coerced to number)
let result4 = processData([1, 2]);   // Array: "1,2" * 2 = NaN

// Weak typing demonstration
console.log("5" + 3);    // "53" (string concatenation)
console.log("5" - 3);    // 2 (numeric subtraction)
console.log("5" == 5);   // true (type coercion)
console.log("5" === 5);  // false (strict comparison)