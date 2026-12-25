import sys
from PIL import Image, ImageOps

if len(sys.argv) > 3 or len(sys.argv) < 3:
    sys.exit("incorrect number of arguments")

if ".jpg" not in sys.argv[1].lower() and ".png" not in sys.argv[1].lower() and ".jpeg" not in sys.argv[1].lower():
    sys.exit("not correct format")

if ".jpg" not in sys.argv[2].lower() and ".png" not in sys.argv[2].lower() and ".jpeg" not in sys.argv[2].lower():
    sys.exit("not correct format")

sys.argv[1] = sys.argv[1].lower()
sys.argv[2] = sys.argv[2].lower()

if sys.argv[1].endswith(".jpg") and not sys.argv[2].endswith(".jpg"):
     sys.exit("should be the same extenion")

if sys.argv[1].endswith(".png") and not sys.argv[2].endswith(".png"):
     sys.exit("should be the same extenion")

if sys.argv[1].endswith(".jpeg") and not sys.argv[2].endswith(".jpeg"):
     sys.exit("should be the same extenion")

try:
   with Image.open(sys.argv[1]) as before_image:
       before_image_resized =ImageOps.fit(before_image , (600, 600))
       shirt_image = Image.open("shirt.png")
       before_image_resized.paste(shirt_image, shirt_image)
       before_image_resized.save(sys.argv[2])
except FileNotFoundError:
    sys.exit("file not found error")
