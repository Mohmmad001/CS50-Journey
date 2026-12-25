from seasons import convert
import datetime
import seasons



def test_convert():
    assert convert("2000-01-01") == datetime.date(2000, 1, 1)


def test_today_minus_dob():
    dob = convert("2000-01-01")
    result = datetime.date.today() - dob
    assert result.days > 0  # must be positive


