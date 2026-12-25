while True:

    fraction = input("Fraction: ")
    if(fraction.find("/") == -1):
        continue
    x, y = fraction.split("/")


    try:
        x = float(x)
        y = float(y)

    except ValueError:
        pass
    else:
        try:
            result = x / y

        except ZeroDivisionError:
            pass
        else:
            if(x > y or x < 0 or  y < 0 or x > int(x) or y > int(y)):
                continue;
            result = x / y
            result *= 100
            result = round(result)
            if result <= 1:
                print("E")
                break;
            elif result >= 99:
                print("F")
                break;
            else:
                print(result , "%" , sep="")
                break;
