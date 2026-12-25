import sys

if len(sys.argv) > 2 or len(sys.argv) < 2:
    sys.exit('Error: Follow the format!')

if ".py" not in sys.argv[1]:
    sys.exit("Must be a python file")

num = 0

try:
    with open(sys.argv[1]) as file:
         lines = file.readlines()
         for line in lines:
             line = line.strip()
             if line.find("#") != 0 and line != "":
                num+=1
except FileNotFoundError:
     sys.exit("File Was not found")
else:
  print(num)

