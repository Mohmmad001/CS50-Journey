def main():
    camel = input("camelCase: ")
    snake = convert(camel)
    print("snake_case: " + snake)


def convert(camel):
    snake = ""
    for i in camel:
        if "A" <= i <= "Z":
            snake+="_"
            snake+= i.lower()
        else:
            snake+=i
    return snake

main()

