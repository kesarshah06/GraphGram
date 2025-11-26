# Step 1: Compile the program
g++ -std=c++17 -O2 -Wall main.cpp -o main

# Step 2: Check if compilation succeeded
if [ $? -ne 0 ]; then
    echo "Compilation failed. Fix errors and try again."
    exit 1
fi

# Step 3: Run GraphGram
echo "Starting GraphGram..."
./main
