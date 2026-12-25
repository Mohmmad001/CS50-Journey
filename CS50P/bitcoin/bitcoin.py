import requests
import sys

try:
    num = float(sys.argv[1])
except ValueError:
    sys.exit("Error")


response = requests.get("https://rest.coincap.io/v3/assets/bitcoin?apiKey=782aa6a4f2a1067c21d9996892f7753bff6f230c1cf680005f1a77fc1a90b97a")

data = response.json()
dic = data["data"]
price = dic["priceUsd"]
price = float(price)
amount = price * float(sys.argv[1])
print(f"${amount:,.4f}")


