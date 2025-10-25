# Done on May 4-5, 2023

from jar import Jar
import pytest


def test_init():
    jar_one = Jar()
    assert jar_one.capacity == 12
    jar_two = Jar(6)
    assert jar_two.capacity == 6
    with pytest.raises(ValueError):
        jar_three = Jar(-50)
        assert jar_three.capacity == -50


def test_str():
    jar = Jar()
    assert str(jar) == ""
    jar.deposit(1)
    assert str(jar) == "🍪"
    jar.deposit(11)
    assert str(jar) == "🍪🍪🍪🍪🍪🍪🍪🍪🍪🍪🍪🍪"


def test_deposit():
    jar = Jar()
    jar.deposit(10)
    assert jar.size == 10
    jar.deposit(1)
    assert jar.size == 11
    with pytest.raises(ValueError):
        jar.deposit(2)
        assert jar.capacity == 13


def test_withdraw():
    jar = Jar()
    jar.deposit(10)
    jar.withdraw(8)
    assert jar.size == 2
    jar.withdraw(1)
    assert jar.size == 1
    with pytest.raises(ValueError):
        jar.withdraw(2)
        assert jar.capacity == -1