import sys
import pyfiglet
import random

if len(sys.argv) > 3:
    sys.exit("To many arguments")
elif len(sys.argv) == 1:
    data = input("Input: ")
    choice = random.choice(pyfiglet.FigletFont.getFonts())
    txt = pyfiglet.figlet_format(data, font=choice)
    print(txt)

elif len(sys.argv) == 2:
    sys.exit("too few arguemnts")
elif len(sys.argv) == 3:
    if sys.argv[1] != "-f" and sys.argv[1] != "--font" :
       sys.exit("Not correct format")
    elif sys.argv[2] not in pyfiglet.FigletFont.getFonts():
         sys.exit("Not correct format")
    data = input("Input: ")
    txt = pyfiglet.figlet_format(data, font=sys.argv[2])
    print(txt)









