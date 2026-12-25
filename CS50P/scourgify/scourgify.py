import sys
import csv

if len(sys.argv) > 3 or len(sys.argv) < 3:
    sys.exit("stick with the standard format")

if ".csv" not in sys.argv[1] or ".csv" not in sys.argv[2]:
    sys.exit("must be .csv files")


try:
    with open(sys.argv[1]) as before_file:
        dic = csv.DictReader(before_file)

        with open(sys.argv[2] , "w") as after_file:
             write = csv.DictWriter(after_file , fieldnames = ["first" , "last" , "house"])
             write.writeheader()

             for row in dic:
                 last, first = row["name"].split(",")
                 first = first.strip()
                 last = last.strip()
                 write.writerow({"first": first, "last":last , "house": row['house']})

except FileNotFoundError:
    sys.exit("file not found")
