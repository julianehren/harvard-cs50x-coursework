# Done on May 4-5, 2023

class Jar:
    # "__init__" should initialize a cookie jar with the given capacity, which represents the maximum number of cookies that can fit in the cookie jar
    def __init__(self, capacity=12):
        # If capacity is not a non-negative int, though, "__init__" should instead raise a ValueError
        if capacity < 0:
            raise ValueError("Invalid capacity")
        self._capacity = capacity
        self._size = 0

    # "__str__" should return a str with 🍪, where is the number of cookies in the cookie jar. If there are 3 cookies in the cookie jar, then "__str__" should return "🍪🍪🍪"
    def __str__(self):
        return self._size * "🍪"

    # "deposit" should add n cookies to the cookie jar. If adding that many would exceed the cookie jar’s capacity, though, "deposit" should instead raise a ValueError
    def deposit(self, n):
        if self.size + n > self.capacity:
            raise ValueError("Jar is already full.")
        self._size += n

    # "withdraw" should remove n cookies from the cookie jar. If there aren’t that many cookies in the cookie jar, though, "withdraw" should instead raise a ValueError
    def withdraw(self, n):
        if self.size - n < 0:
            raise ValueError("Not enough cookies in jar.")
        self._size -= n

    # "capacity" should return the cookie jar’s capacity
    # "Getter" for capacity. When a user calls jar.capacity, they’re getting the value of "_capacity" through our capacity “Getter”
    @property
    def capacity(self):
        return self._capacity

    # "size" should return the number of cookies actually in the cookie jar
    @property
    def size(self):
        return self._size


"""
def main():
    jar = Jar()
    jar.deposit(6)
    jar.withdraw(1)
    print(jar)


if __name__ == "__main__":
    main()
"""