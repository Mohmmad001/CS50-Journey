import sys
import csv
from tabulate import tabulate


if len(sys.argv) > 2 or len(sys.argv ) < 2:
    sys.exit("Stick with the format")

if ".csv" not in sys.argv[1]:
    sys.exit("you must be .csv file")


list = []

with open(sys.argv[1]) as file:
    lines = csv.reader(file)

    print(tabulate(lines, headers = "firstrow" ,tablefmt="grid"))



