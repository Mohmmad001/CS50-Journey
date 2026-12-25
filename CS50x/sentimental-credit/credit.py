from cs50 import get_int

number = 0
visa = 0
master = 0
amex = 0
sum = 0
sum1 = 0
length = 0

while True:
    number = get_int("number: ")
    if number > 0:
        break


while number > 0:

    if number > 0:
        length += 1

    sum = (number % 10) + sum
    number = number // 10

    if length == 13:
        amex = number

    if length == 15:
        visa = number

    sum1 = int((((number % 10)*2) / 10) + (((number % 10) * 2) % 10) + sum1)

    if number > 0:
        length += 1

    number = number // 10

    if length == 12:
        visa = number

    if length == 14:
        master = number


if length == 16 and int(((sum + sum1) % 10)) == 0 and (master == 51 or master == 52 or master == 53 or master == 54 or master == 55):
    print("MASTERCARD")


if length == 15 and int((sum + sum1) % 10) == 0 and (amex == 34 or amex == 37):
    print("AMEX")

if (length == 13 or length == 16) and int((sum + sum1) % 10) == 0 and (visa == 4):
    print("VISA")

else:
    print("INVALID")
