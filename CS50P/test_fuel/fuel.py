def main():
    while True:
        fraction = input("Fraction: ")
        percentage = convert(fraction)



def convert(fraction):
    x, y = fraction.split("/")

    x = int(x)
    y = int(y)

    if y == 0 or x > y or x < 0 or y < 0:
        raise ValueError

    return (x / y) * 100


def gauge(percentage):
    percentage = round(percentage)

    if percentage <= 1:
        return "F"
    elif percentage >= 99:
        return "E"
    else:
        return f"{percentage}"


if __name__ == "__main__":
    main()
