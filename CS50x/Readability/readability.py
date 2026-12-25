from cs50 import get_string

text = get_string("text: ")

letters = 0
words = 1
sentence = 0
grade1 = 0
l = 0
s = 0
grade = 0

i = 0

for i in range(len(text)):

    if text[i].islower() or text[i].isupper():
        letters += 1

    if text[i].isspace():
        words += 1

    if text[i] == '.' or text[i] == '!' or text[i] == '?':
        sentence += 1

    i += 1


l = (letters / words) * 100
s = (sentence / words) * 100

grade = round(.0588 * l - 0.296 * s - 15.8)
grade1 = grade

if grade1 < 1:
    print("Before Grade 1")

elif grade1 >= 16:
    print("Grade 16+")

else:
    print(f"Grade {grade1}")
