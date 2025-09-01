from cs50 import get_string


def main():
    while True:
        n = get_string("N: ")
        if n.isdigit():
            break
    if lun(n):
        cc_provider(n)


def cc_provider(n):
    if len(n) < 13:
        print("INVALID")
    elif n[:2] in ["34", "37"]:
        print("AMEX")
    elif int(n[:2]) > 50 and int(n[:2]) < 56:
        print("MASTERCARD")
    elif n[:1] == "4":
        print("VISA")
    else:
        print("INVALID")


def lun(n):
    l = len(n)
    sum = 0

    # For each digit in list
    for i in range(l):
        # Go backwards through the list
        index = -1 * (i + 1)
        # Get every other digit
        if i % 2 != 0:
            # Multiply by 2
            m = int(n[index]) * 2
            # If multiplied n is double digit
            if m > 9:
                # Increment sum with the two digits separatly (m % 10 is rightmost digit, leftmost will always be 1)
                sum += m % 10 + 1
            else:
                # Increment sum with m
                sum += m

        else:
            # Increment sum
            sum += int(n[index])

    # Check if mod 10 of sum is 0
    if sum % 10 == 0:
        return True
    else:
        print("INVALID")
        return False


if __name__ == "__main__":
    main()
