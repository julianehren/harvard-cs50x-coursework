# Done on April 9, 2023

# Greet customer with phrase of choice

greeting = str(input("Greeting: ")).lower().strip()

# Make boolean variables for $0 and $20 case by checking with startswith

zero = greeting.startswith("hello")
twenty = greeting.startswith("h")

# Specify punishments (hello... = $0, h.... = $20, else = $100)

if zero == True:
    print("$0")
elif twenty == True:
    print("$20")
else:
    print("$100")