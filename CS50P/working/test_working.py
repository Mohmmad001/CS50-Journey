from working import convert
import pytest


def test_hours():
    assert convert("9 AM to 5 PM") == "09:00 to 17:00"
    assert convert("12 AM to 12 PM") == "00:00 to 12:00"


def test_minutes():
    assert convert("9:05 AM to 5:05 PM") == "09:05 to 17:05"
    assert convert("10:30 PM to 8:50 AM") == "22:30 to 08:50"


def test_missing_to():
    with pytest.raises(ValueError):
        convert("9 AM 5 PM")


def test_out_of_range():
    with pytest.raises(ValueError):
        convert("9:60 AM to 5 PM")

