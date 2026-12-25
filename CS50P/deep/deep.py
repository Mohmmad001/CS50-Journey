num = input("What is the Answer to the Great Question of Life, the Universe, and Everything?")

num = num.strip()

if num == "42" or num.lower() == "forty-two" or num.lower() == "forty two":
    print("YES")
else:
    print("NO")
