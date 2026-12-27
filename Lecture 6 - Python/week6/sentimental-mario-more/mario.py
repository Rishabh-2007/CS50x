def print_row(spaces, bricks):
    for _ in range(spaces):
        print(" ", end="")
    for _ in range(bricks):
        print("#", end="")

    print("  ", end="")
    for _ in range(bricks):
        print("#", end="")

    print()


def main():
    while True:
        try:
            n = int(input("Height: "))
        except ValueError:
            continue
        if 1 <= n <= 8:
            break

    for i in range(n):
        print_row(n - 1 - i, i + 1)


main()
