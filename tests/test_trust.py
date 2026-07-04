from eidos.trust import Trust, Trusted, Tainted, join


def test_join_tainted_with_trusted_is_tainted():
    assert join(Tainted("web"), Trusted()) == Tainted("web")


def test_join_trusted_with_tainted_is_tainted():
    assert join(Trusted(), Tainted("tool")) == Tainted("tool")


def test_join_two_trusted_is_trusted():
    assert join(Trusted(), Trusted()) == Trusted()


def test_join_two_tainted_keeps_first_source():
    assert join(Tainted("web"), Tainted("tool")) == Tainted("web")
