class Jar:
    def __init__(self, capacity=12):
        if capacity < 0:
            raise ValueError("Invalid capacity")

        self._capacity = capacity
        self._size = 0

    def __str__(self):
        num_of_cokie = ""
        i = 0
        while i < self._size:
            num_of_cokie+="🍪"
            i+=1

        return num_of_cokie


    def deposit(self, n):
        if (n + self._size) > self._capacity:
            raise ValueError("Exceeds the capacity of the jar")
        self._size+=n

    def withdraw(self, n):
        if (self._size-n) < 0:
            raise ValueError("no cokkies to remove")
        self._size-=n

    @property
    def capacity(self):
        return self._capacity

    @property
    def size(self):
        return self._size
