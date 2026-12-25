import random


def main():
    level = get_level()
    score = 0

    for i in range(10):
        attempt = 0
        x = generate_integer(level)
        y = generate_integer(level)

        while True:
            ans = input(f"{x} + {y} = ")

            try:
                ans = int(ans)
            except ValueError:
                print("EEE")
                attempt += 1
                if attempt == 3:
                    print(f"{x} + {y} = {x + y}")
                    break
            else:
                if x + y != ans:
                    print("EEE")
                    attempt += 1
                    if attempt == 3:
                        print(f"{x} + {y} = {x + y}")
                        break
                else:
                    score += 1
                    break

    print(f"Score: {score}")


def get_level():

    while True:
        try:
            level = int(input("Level: "))
            if 1 <= level <= 3:
                return level
        except ValueError:
            pass


def generate_integer(level):
    questions = 0

    if level == 1:
        x = random.randint(0, 9)
        return x
    elif level == 2:
        x = random.randint(10, 99)
        return x
    elif level == 3:
        x = random.randint(100, 999)
        return x


if __name__ == "__main__":
    main()
