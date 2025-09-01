from cs50 import get_int
# Get user input
while True:
    n = get_int("Height: ")
    if n > 0 and n < 9:
        break


for i in range(n):
    blocks = i + 1
    spaces = n - blocks - 1

    if i == n-1:
        print("#" * blocks, end="")
        print(" ", "#" * blocks)
    else:
        print(" "*spaces, "#" * blocks, end="")
        print(" ", "#" * blocks)
