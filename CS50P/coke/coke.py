def main():
    amount = 50
    num = 0
    print("Amount Due: " , amount)
    while True:
        coin = int(input("Insert Coin: "))

        if coin == 5 or coin == 10 or coin == 25:
            num+=coin
            if num < 50 :
              duo = 50 - num
              print("Amount Due:" , duo)
            else:
              change = num - 50
              print("Change Owed:" ,  change)
              break
        else:
           print("Amount Due:" , (50-num))


main()


