# Done on April 11, 2023

def main():
    user_text = input("Text: ")
    index = calculate_index(user_text)

    # Print results according to achieved score
    if index < 1:
        print("Before Grade 1\n")
    elif index > 16:
        print("Grade 16+\n")
    else:
        print("Grade %i\n", index)


def calculate_index(txt):
    letters = 0
    spaces = 0
    sentences = 0

    for i in txt:
        # Letter counter
        if i.isalpha():
            letters += 1
        # Spaces counter
        elif i == ' ':
            spaces += 1
        # Sentences counter, count all '.', '!' and '?'
        elif i == '.' or i == '!' or i == '?':
            sentences += 1

    # Apply Coleman-Liau formula from assignment
    words = spaces + 1
    L = float(letters / words * 100)
    S = float((100.00 / words) * sentences)
    coleman_liau_index = float(0.0588 * L - 0.296 * S - 15.8)

    # Make sure to round our result to the next full number. Before this I has ceil, which always rounded UP.
    coleman_liau_index = int(round(coleman_liau_index))

    return coleman_liau_index


main()