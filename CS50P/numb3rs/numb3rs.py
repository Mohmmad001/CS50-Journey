import re
import sys


def main():
    print(validate(input("IPv4 Address: ")))



def validate(ip):
    ip = ip.strip()
    match = re.search(r"^(?:(0|[1-9][0-9]{0,2}))\.(?:(0|[1-9][0-9]{0,2}))\.(?:(0|[1-9][0-9]{0,2}))\.(?:0|([1-9][0-9]{0,2}))$", ip)

    if not match:
        return False

    i = 1
    while i <= 4:
        if int(match.group(i)) > 255:
            return False
        
        i += 1

    return True



if __name__ == "__main__":
    main()
