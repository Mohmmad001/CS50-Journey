from plates import is_valid

def test_plates():
    assert(is_valid("a"))  == False
    assert(is_valid("12aa")) == False
    assert(is_valid("aa12a")) == False
    assert(is_valid("55")) == False
    assert(is_valid(" ")) == False
    assert(is_valid("ABCDEFSH123")) == False
    assert is_valid("CS@50") == False
    assert(is_valid("HE00")) == False
