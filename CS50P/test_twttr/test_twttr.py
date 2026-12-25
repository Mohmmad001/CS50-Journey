from twttr import shorten

def test_shorten_with_vowels():
    assert shorten("World") == "Wrld"
    assert shorten("hEllo") == "hll"

def test_shorten_without_vowels():
    assert shorten("hmm") == "hmm"
    assert shorten("shh") == "shh"

def test_shorten_with_symbols():
    assert shorten("hmm123") == "hmm123"
    assert shorten("shh,:") == "shh,:"
