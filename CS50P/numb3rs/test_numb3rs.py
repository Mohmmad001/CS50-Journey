from numb3rs import validate

def test_valid():
    assert validate("127.0.0.1") == True
    assert validate("255.255.255.255") == True

def test_invalid_range():
    assert validate("512.1.1.1") == False
    assert validate("1.1.1.1000") == False

def test_invalid_format():
    assert validate("1.2.3") == False
    assert validate("1.2.3.4.5") == False
    assert validate("cat") == False

def test_leading_zeros():
    assert validate("192.168.001.1") == False
