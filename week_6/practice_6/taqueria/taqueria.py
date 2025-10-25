# Done on April 7, 2023

menu = {"Baja Taco": 4.00, "Burrito": 7.50, "Bowl": 8.50, "Nachos": 11.00, "Quesadilla": 8.50,
        "Super Burrito": 8.50, "Super Quesadilla": 9.50, "Taco": 3.00, "Tortilla Salad": 8.00}

total = 0

while True:
    try:                                # Prompt user for items, one per line, until the user stops inputs via "CTRL+D"
        item = input("Item: ").title()  # Treat user’s input case insensitively. Assume that every item on the menu will be titlecased
        if not item in menu:
            continue                    # Ignore any input that isn’t an item
        total = total + menu[item]      # Update the value for the total cost thus far
        print("Total: $%.2f" % total)   # After each item, display the total cost thus far, prefixed with a "$" and formatted to two decimals
                                        # Rounding via round(num, 2) did not work because it would just show $7.4 for e.g. a Burrito
    except KeyError:                    # From hints: Be sure to avoid or catch any KeyError
        pass                            # Initially, I also listed a ValueError here, but that is not necessary due to line 11
    except EOFError:                    # From hints: We can detect when the user has inputted "CTRL+D" by catching an EOFError
        break                           # Without it, check50 resulted in tons of yellow :| errors ("can't check until a frown turns upside down")

print("")                               # From hints: Print a new line so that user’s cursor and subsequent prompt doesn’t remain on same line as program’s own prompt