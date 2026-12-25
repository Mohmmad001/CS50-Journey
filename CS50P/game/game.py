import random
import sys


while True:
    level = input("Level: ")

    if not level.isnumeric():
        continue

    elif float(level) > int(level):
        continue
    else:
        break


level = int(level)
random_num = random.randint(1 , level)

while True:
    guess = (input("Guess: "))
    if not guess.isnumeric():
        continue
    guess = int(guess)
    if guess <= 0:
        continue
    if guess > random_num:
        print("Too large!")
    elif guess < random_num:
        print("Too small!")
    else:
        print("Just right!")
        sys.exit()


