months = {
    "January": 1,
    "February": 2,
    "March": 3,
    "April": 4,
    "May": 5,
    "June": 6,
    "July": 7,
    "August": 8,
    "September": 9,
    "October": 10,
    "November": 11,
    "December": 12
}


while True:
    Date = input("Date: ")

    if "/" in Date:
        parts = Date.split("/")
        try:
            int(parts[0])
        except ValueError:
            continue
        if 1 <= int(parts[0]) <= 12 and 1 <= int(parts[1]) <= 32:
            break
        else:
            continue
    else:
        if "," not in Date:
            continue
        parts = Date.replace(",", "").split()
        if  parts[0] in months and 1 <= int(parts[1]) <= 32:
            break
        else:
            continue

year = 0
month = 0
day = 0

for i in parts:
    try:
        num = int(i)
    except ValueError:
        month = months[i]
    else:
        if month == 0:
            month = num
        elif day == 0:
            day = num
        else:
            year = num

print(f"{year:02}-{month:02}-{day:02}")
