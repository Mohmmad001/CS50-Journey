def main():
    name = input("Input: ")
    print(shorten(name))


def shorten(word):
    newTxt = ""
    for i in word:
        if  i not in ",.!?:012345679":
            newTxt += i
    return newTxt


if __name__ == "__main__":
    main()
