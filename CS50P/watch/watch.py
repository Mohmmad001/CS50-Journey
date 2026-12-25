import re
import sys


def main():
    print(parse(input("HTML: ")).strip() , end="")


def parse(s):
    s = s.strip().replace("\n", "")
    match = re.search(r"(https?://(www\.)?youtube\.com/embed/(.[^\"]+))", s)
    if not match:
        return "None"

    url = match.group(3).strip()

    return "https://youtu.be/" + url




if __name__ == "__main__":
    main()
