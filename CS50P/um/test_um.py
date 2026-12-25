from um import count


def test_um():
    assert count ("um um um..") == 3
    assert count ("Um..") == 1
    assert count ("Ummm..") == 0
