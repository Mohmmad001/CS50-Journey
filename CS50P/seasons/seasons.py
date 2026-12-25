import datetime
import sys
import inflect


def main():
    p = inflect.engine()
    date = input("Date of Birth: ")
    ans = datetime.date.today() - convert(date)
    print(p.number_to_words(int(ans.total_seconds() / 60) , andword="").capitalize() + " minutes")


def convert(date):
    parts = date.split("-")
    if parts[0] == date:
       sys.exit("Invalid date")

    year = int(parts[0])
    month = int(parts[1])
    day = int(parts[2])

    return datetime.date(year, month, day)


if __name__ == "__main__":
    main()
