# Function to read tuples from a file
def read_tuples_from_file(filename):
    with open(filename, 'r') as file:
        tuples = []
        for line in file:
            line = line.strip()
            if line:
                # Split the line by spaces and convert to float
                x, y = map(float, line.split())
                tuples.append((x, y))
    return tuples

# Function to read time values from a file
def read_values_from_file(filename):
    with open(filename, 'r') as file:
        values = []
        for line in file:
            # Remove any leading/trailing whitespace and parse the time value
            line = line.strip()
            if line:
                # Convert the string representation of the time to a float
                value = float(line)
                values.append(value)
    return values