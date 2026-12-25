def main():
    plate = input("Plate: ")
    if is_valid(plate):
        print("Valid")
    else:
        print("Invalid")


def is_valid(s):
    letter_num = 0
    check_mid_letter = False
    check_char = False

    for i in s:
        if "A" <= i <= "Z" or "a" <= i <= "z":
            letter_num+=1
            check_char = True
            if check_mid_letter:
                return False
        else:
            if "0" <= i <= "9":
                letter_num+=1
                if i == "0" and check_mid_letter == False:
                    return False;
                check_mid_letter = True
            else:
                return False
    if letter_num < 2 or letter_num > 6 or check_char == False:
        return False
    else:
        return True

main()
