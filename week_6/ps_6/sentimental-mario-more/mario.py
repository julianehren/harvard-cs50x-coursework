# Done on April 11, 2023

while True:
    try:
        size = int(input("Height: "))
        if 9 > size > 0:
            break
    except ValueError:
        print("Please insert a positive integer.")
        pass

# Outer loop: Print new rows
for rows in range(size):
    # In between loop: Prints spaces before the hashes
    for spaces in range(size - rows - 1):
        print(" ", end="")
    # Inner loop: Print hashes
    for hashtags in range(rows + 1):
        print("#", end="")
    # Add gap of 2 spaces between pyramids
    print("  ", end="")
    # Print same amount of hashes, again
    for hashtags in range(rows + 1):
        print("#", end="")
    print("")