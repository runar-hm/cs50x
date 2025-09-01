import csv
import sys


def main():

    # Check for command-line usage
    if len(sys.argv) != 3:
        print("Usage: python dna database sequence")
        sys.exit(1)

    sqns = ""

    db = []
    strs = []
    names = []

    # Read database file into a variable
    with open(sys.argv[1]) as file:
        reader = csv.DictReader(file)
        strs += reader.fieldnames
        for row in reader:
            db.append(row)
            names.append(row["name"])

    # Read DNA sequence file into a variable
    with open(sys.argv[2]) as file:
        sqns = file.read()

    # Find longest match of each STR in DNA sequence
    longest_matches = {}
    for sub in strs[1:]:
        match = longest_match(sqns, sub)
        longest_matches.update({sub: match})

    # Check database for matching profiles
    matches = {}
    for name_idx in range(len(names)):

        name = names[name_idx]

        for sub in strs[1:]:
            if int(longest_matches.get(sub)) == int(db[name_idx].get(sub)):
                if name in matches:
                    matches[name] += 1
                else:
                    matches.update({name: 1})
        name_idx += 1

    no_winners = True
    for k, v in matches.items():
        if v == len(strs[1:]):
            no_winners = False
            print(k)

    if no_winners:
        print("No Match")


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
