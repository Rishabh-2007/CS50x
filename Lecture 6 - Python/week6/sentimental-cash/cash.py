from cs50 import get_float


def main():
    while True:
        n = get_float("Change owed: ")
        if n >= 0:
            break

    cents = round(n * 100)

    quarters = calculate_quarters(cents)
    cents = cents % 25

    dimes = calculate_dimes(cents)
    cents = cents % 10

    nickels = calculate_nickels(cents)
    cents = cents % 5

    pennies = calculate_pennies(cents)

    coins = quarters + dimes + nickels + pennies
    print(coins)


def calculate_quarters(cents):
    return cents // 25


def calculate_dimes(cents):
    return cents // 10


def calculate_nickels(cents):
    return cents // 5


def calculate_pennies(cents):
    return cents // 1


if __name__ == "__main__":
    main()
