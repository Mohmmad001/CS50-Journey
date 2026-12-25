import pytest
from fuel import convert, gauge


def test_gauge():
    assert gauge(0) == "E"
    assert gauge(1) == "E"
    assert gauge(99) == "F"
    assert gauge(100) == "F"
    assert gauge(75) == "75%"


def test_convert():
    assert convert("1/2") == 50
    assert convert("2/4") == 50

import pytest

def test_convert_errors():
    with pytest.raises(ZeroDivisionError):
        convert("5/0")

    with pytest.raises(ValueError):
        convert("cat/dog")

    with pytest.raises(ValueError):
        convert("-10/3")
