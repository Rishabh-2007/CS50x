from cs50 import get_string


def main():
    # Prompt until the input is entirely digits
    while True:
        number = get_string("Number: ")
        if number.isdigit():
            break

    length = len(number)

    # Only 13, 15 and 16 digit numbers can be valid
    if length not in (13, 15, 16):
        print("INVALID")
        return

    if not luhn_valid(number):
        print("INVALID")
        return

    first_two = int(number[:2])
    first = int(number[0])

    if length == 15 and first_two in (34, 37):
        print("AMEX")
    elif length == 16 and 51 <= first_two <= 55:
        print("MASTERCARD")
    elif length in (13, 16) and first == 4:
        print("VISA")
    else:
        print("INVALID")


def luhn_valid(number):
    total = 0
    # Walk from the last digit backwards
    for i, ch in enumerate(reversed(number)):
        digit = int(ch)
        if i % 2 == 1:
            # Every other digit starting from the second-to-last: double it
            digit *= 2
            # Add the digits of the product (14 -> 1 + 4), same as digit - 9 when >= 10
            digit = digit // 10 + digit % 10
        total += digit
    return total % 10 == 0


if __name__ == "__main__":
    main()
