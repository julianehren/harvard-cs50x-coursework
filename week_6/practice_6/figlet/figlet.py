# Done on April 9, 2023

import sys                                                  # Make a program that expects zero or two command-line arguments. The required "argv" is included in the sys library.
import random                                               # Note that the random module comes with quite a few functions
from pyfiglet import Figlet                                 # From hints: You can install the module "pyfiglet" via "pip install pyfiglet" --> Done

figlet = Figlet()                                           # The documentation for pyfiglet isn’t very clear, but you can use the module as follows:

font_list = figlet.getFonts()                               # A list of available fonts can be obtained via "figlet.getFonts()"

if len(sys.argv) == 1:                                      # Check for correct input format: 0 arguments if the user would like to output text in a random font. The only argv will be "figlet.py"
    figlet.setFont(font=random.choice(font_list))           # You can set the font with code like this, wherein f is the font’s name as a str
elif len(sys.argv) == 3 and (sys.argv[1] == "-f" or sys.argv[1] == "--font") and sys.argv[2] in font_list: # Two arguments if the user would like to output text in specific font.
    figlet.setFont(font=sys.argv[2])                        # The first should be "-f" or "--font", the second the name of the font
else:                                                       # Check for correct input format: If 2 command-line arguments and first is not "-f" or "--font" or second is not the name of a font
    sys.exit("Incorrect use of command-line arguments.")    # Exit program via sys.exit with an error message

user_input = input("Input: ")                               # Prompt user for a str of text and later output that same text in the desired figlet style font
print(figlet.renderText(user_input))                        # And you can output text in that font with code like this, wherein s is that text as a str

"""

First attempt during CS50x week 6 (before seeing CS50P week 2, 3, 4)

import sys # or from sys import argv

# You can install pyfiglet with: pip install pyfiglet
# The documentation for pyfiglet isn’t very clear, but you can use the module as follows:
from pyfiglet import Figlet
figlet = Figlet() # creating new name for the library we just imported

# Expects zero or two command-line arguments:
# Zero if the user would like to output text in a random font.
if len(sys.argv) == 1: #figlet.py is the first argument
    print()
# Two if the user would like to output text in a specific font, in which case the first of the two should be -f or --font, and the second of the two should be the name of the font.
elif len(sys.argv) == 3 and (sys.argv[1] == "-f" or "--font") and argv[2] in fonts
    print()
else:
    sys.exit(1)
    #print("Please only enter 0 or 2 command-line arguments.")

# You can then get a list of available fonts with code like this:
figlet.getFonts()

# You can set the font with code like this, wherein f is the font’s name as a str:
figlet.setFont(font=f)

# If the user provides two command-line arguments and the first is not -f or --font or the second is not the name of a font, the program should exit via sys.exit with an error message.

if isRandomFont == False:
        figlet.setFort(font=sys.argv[2])
        # And you can output text in that font with code like this, wherein s is that text as a str:
        print(figlet.renderText(s))

# Note that the random module comes with quite a few functions, per docs.python.org/3/library/random.html.

#Prompts the user for a str of text.
input = input("What is your input? ")

# Outputs that text in the desired font.
print()

"""