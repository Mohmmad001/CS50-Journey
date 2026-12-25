txt = input("Input: ")

newTxt = ""
for i in txt:
    if i != "A" and i != "a" and i != "E" and i != "e" and i != "I" and i != "i" and i != "O" and i != "o" and i != "U" and i != "u":
        newTxt+=i

print("Output: " + newTxt)
