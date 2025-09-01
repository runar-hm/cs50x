from cs50 import get_string

t = get_string("Text: ")

w = 0
l = 0
s = 0

index = 0
for i in range(len(t)):
    letter = t[i].lower()

    # Increment w if we find space
    if letter in [" "]:
        w += 1
    # Increment l if letter is alphabetical
    if letter.isalpha():
        l += 1
    # Increment sentence when we find . ? !
    if letter in ["!", "?", "."]:
        s += 1
    # Handle last word in sentence
    if i == len(t) - 1:
        w += 1

lpw = l / w * 100
spw = s / w * 100

coleman = (0.0588 * lpw) - (0.296 * spw) - 15.8

if coleman > 15:
    print("Grade 16+")
elif coleman < 1:
    print("Before Grade 1")
else:
    print(f"Grade: {round(coleman)}")
