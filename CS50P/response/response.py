from validator_collection import validators, checkers, errors

def main():
    email = input("What's your email adddress? ")
    if checkers.is_email(email):
        print("Valid")
    else:
        print("Invalid")


main()



