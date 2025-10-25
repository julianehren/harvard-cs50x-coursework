# Done on April 5, 2023

from cs50 import get_float

# Use get_float from the CS50 Library to get the user’s input
# If the user fails to provide a non-negative value, your program should
# re-prompt the user for a valid amount again and again until the user complies.

user_input = -1
while (user_input < 0):
    user_input = get_float("Change owed: ")

quarters = int((user_input * 100) / 25)

dimes = int(((user_input * 100) - (quarters * 25)) / 10)

nickels = int(((user_input * 100) - (quarters * 25) - (dimes * 10)) / 5)

pennies = int(((user_input * 100) - (quarters * 25) - (dimes * 10) - (nickels * 5)))

total_coins = quarters + dimes + nickels + pennies

# print(f"Number of quarters: {quarters}")
# print(f"Number of dimes: {dimes}")
# print(f"Number of nickels: {nickels}")
# print(f"Number of pennies: {pennies}")

print(total_coins)