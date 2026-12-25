from cs50 import get_float

while True:
    change = get_float("change: ")
    if change >= 0:
        break

quarters = 0
dimes = 0
nickels = 0
pennies = 0
change = change*100

while change - 25 >= 0:
    quarters += 1
    change -= 25
    print(change)


while change - 10 >= 0:
    dimes += 1
    change -= 10
    print(change)


while change - 5 >= 0:
    nickels += 1
    change -= 5
    print(change)


while change - 1 >= 0:
    pennies += 1
    change -= 1
    print(change)

print(quarters+dimes+nickels+pennies)
