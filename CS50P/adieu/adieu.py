import inflect
p = inflect.engine()
list = []
while True:
    try:
      name = input("Name: ")
      list.append(name)
    except EOFError:
       print()
       break


txt = "Adieu, adieu, to " + p.join(list)


print(txt)

