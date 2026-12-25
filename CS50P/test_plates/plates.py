def main():
    plate = input("Plate: ")
    if is_valid(plate):
        print("Valid")
    else:
        print("Invalid")


def is_valid(s):

    for i in s:
        if "A" <= i <= "Z" or "a" <= i <= "z" or "0" <= i <="9" or i == "":
            return True
    return False


if __name__ == "__main__":
    main()
