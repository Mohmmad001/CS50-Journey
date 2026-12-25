items = {}

while True:
    try:
        item = input()
        if item.upper() in items:
            items[item.upper()] = items[item.upper()] + 1
        else:
          items[item.upper()] = 1

    except EOFError:
        break

sorted_keys = sorted(items)
for i in sorted_keys:
    print(items[i] , i)
