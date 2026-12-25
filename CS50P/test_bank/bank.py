
def main():
    greet = input("Greeting: ")
    print(f"${value(greet)}")

def value(greet):
    greet = greet.strip()
  # greet = greet.lower()
    if greet.find("HELLO") == 0 :
         return 100
    elif greet.find("h") == 0:
         return 10
    else:
       return 500

if __name__ == "__main__":
    main()
