import re
import sys


def main():
    print(count(input("Text: ").lower().strip()))


def count(s):

    num = 0
    # at the begning
    count = re.findall(r"\bum\b", s, re.IGNORECASE)
    num+=len(count)
    return num





if __name__ == "__main__":
    main()
