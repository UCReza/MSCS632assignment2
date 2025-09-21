def process_data(value):
    """Demonstrates Python's dynamic typing"""
    print(f"Processing: {value}, Type: {type(value).__name__}")
    return value * 2

# Test with different types
result1 = process_data(5)        # Integer: 5 * 2 = 10
result2 = process_data("Hello")  # String: "Hello" * 2 = "HelloHello"
result3 = process_data([1, 2])   # List: [1, 2] * 2 = [1, 2, 1, 2]

print(f"Results: {result1}, {result2}, {result3}")
