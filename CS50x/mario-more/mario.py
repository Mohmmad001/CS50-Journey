from cs50 import get_int

while True:

    height = get_int("height: ")
    if height >= 1 and height <= 8:
        break

i = height - 1
j = 1

while i >= 0:
    print(end=" "*i)

    for _ in range(1):
        print("#" * j, end="")
        print(end="  ")
        print("#" * j)

    i -= 1
    j += 1
