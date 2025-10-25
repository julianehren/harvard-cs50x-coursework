# Done on April 18, 2023

import csv
import sys


def main():

    # TODO: Check for command-line usage
    # Program should require as its first command-line argument the name of a CSV file containing the STR counts for a list of individuals
    # Program should require as its second command-line argument the name of a text file containing the DNA sequence to identify
    # If the correct number of arguments are provided, you may assume that the first and second argument are valid filenames
    # If program is executed with the incorrect number of arguments, it should "print" an error message of your choice
    if len(sys.argv) != 3:
        print("Correct usage: python dna.py folder/aaa.csv folder/bbb.txt")
        sys.exit

    # TODO: Read database file into a variable
    # From hints: You may want to take advantage of either csv.reader or csv.DictReader
    # From hints: The open and read functions may prove useful for reading text files into memory
    # From hints: Consider what data structures might be helpful for keeping tracking of information in your program. A list or a dict may prove useful

    # Create an empty list which can then store all the data from the CSV file as a list of dictionaries
    person_data = []

    with open(sys.argv[1]) as csvfile:
        reader = csv.DictReader(csvfile)
        for line in reader:
            person_data.append(line)
            # Since we are using a DictReader, nothing of the below needs to be done. It is even wrong:
            # person = {"name": line["name"], "AGATC": line["AGATC"], "AATG": line["AATG"], "TATC": line["TATC"]}

    # --> persons_data = [{"name": "Alice", "AGATC": "2", ...}, {"name": "Bob", "AGATC": "4", ...}, ...]
    # --> persons_data[1]["AGATC"]) = "4"

    # TODO: Read DNA sequence file into a variable
    with open(sys.argv[2]) as txtfile:
        # Since the text file only holds a string of text, we can simplify things by using the function recommended in the assignment
        dna_sequence = txtfile.read()
        # My initial solution was much longer:
        # reader = csv.reader(txtfile)
        # for line in reader:
        # dna_sequence = line[0]

    # --> dna_sequence = "AAGGTAAGTTT..."

    # TODO: Store subsequences into a list
    # Since we do not want "name" in our subsequences list, we are excluding it via [1:]
    # keys() returns all the keys from a dictionary
    subsequences_list = list(person_data[0].keys())[1:]

    # Create empty dictionary to store the key/value pairs for each subsequence and its respective count
    str_counts = {}

    # Iterate over each subsequence in our list
    for subsequence in subsequences_list:
        # Go through DNA sequence and find longest match of each STR in DNA sequence
        # From hints: Remember we’ve defined a function (longest_match), which needs a DNA sequence and an STR as inputs
        # From there, it returns the maximum number of times that this STR repeats. Let's use that function in our program!
        str_counts[subsequence] = longest_match(dna_sequence, subsequence)

    # --> subsequences_list = ["AGATC", "AATG", "TATC"]
    # --> str_counts = {"AGATC": 4, "AATG": 1, "TATC": 5}

    """
    Initial approach without loop:
    agatc_count = longest_match(dna_sequence, "AGATC")
    aatg_count = longest_match(dna_sequence, "AATG")
    tatc_count = longest_match(dna_sequence, "TATC")
    ttttttct_count = longest_match(dna_sequence, "TTTTTTCT")
    tctag_count = longest_match(dna_sequence, "TCTAG")
    gata_count = longest_match(dna_sequence, "GATA")
    gaaa_count = longest_match(dna_sequence, "GAAA")
    tctg_count = longest_match(dna_sequence, "TCTG")

    """

    # TODO: Check database for matching profiles

    for person in person_data:
        # Initialize matches counter to 0
        matches = 0
        # Again, instead of listing each subsequence to check against, let's find a way to solve it with a loop
        for subsequence in subsequences_list:
            # Convert subsequence counts from person list into integers before comparing to textfile counts
            if int(person[subsequence]) == str_counts[subsequence]:
                matches += 1

        # If there is a match for all tested STRs, we can assume to have found the person
        if matches == len(subsequences_list):
            print(person["name"])
            return

    # If not, we do not have a match
    print("No match")

    """
    Initial approach without loop:
    for i in range(len(persons_list_of_dicts)):
        if int(persons_list_of_dicts[i][str]) == agatc_count:
            if int(persons_list_of_dicts[i]["AGATC"]) == agatc_count:
                if int(persons_list_of_dicts[i]["AATG"]) == aatg_count:
                    if int(persons_list_of_dicts[i]["TATC"]) == tatc_count:
                        # Problem: A key error is induced every time we are for STRs that are not mentioned in the small CSV file
                        if int(persons_list_of_dicts[i]["TTTTTTCT"]) == ttttttct_count:
                            if int(persons_list_of_dicts[i]["TCTAG"]) == tctag_count:
                                if int(persons_list_of_dicts[i]["GATA"]) == gata_count:
                                    if int(persons_list_of_dicts[i]["GAAA"]) == gaaa_count:
                                        if int(persons_list_of_dicts[i]["TCTG"]) == tctg_count:
                                            print(persons_list_of_dicts[i]["name"])
                                            return
    print("No match")
    return

    """


def longest_match(sequence, subsequence):
    """Returns length of longest run of subsequence in sequence."""

    # Initialize variables
    longest_run = 0
    subsequence_length = len(subsequence)
    sequence_length = len(sequence)

    # Check each character in sequence for most consecutive runs of subsequence
    for i in range(sequence_length):

        # Initialize count of consecutive runs
        count = 0

        # Check for a subsequence match in a "substring" (a subset of characters) within sequence
        # If a match, move substring to next potential match in sequence
        # Continue moving substring and checking for matches until out of consecutive matches
        while True:

            # Adjust substring start and end
            start = i + count * subsequence_length
            end = start + subsequence_length

            # If there is a match in the substring
            if sequence[start:end] == subsequence:
                count += 1

            # If there is no match in the substring
            else:
                break

        # Update most consecutive matches found
        longest_run = max(longest_run, count)

    # After checking for runs at each character in seqeuence, return longest run found
    return longest_run


main()