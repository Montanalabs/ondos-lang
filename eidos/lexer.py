from dataclasses import dataclass


class EidosSyntaxError(Exception):
    """Raised when Eidos source text is malformed (not a type/safety error)."""

    def __init__(self, message: str, line: int, col: int):
        super().__init__(f"{message} (line {line}, col {col})")
        self.message = message
        self.line = line
        self.col = col


@dataclass(frozen=True)
class Token:
    kind: str
    value: str
    line: int
    col: int


_PUNCT2 = {
    "==": "EQEQ", "!=": "NE", "<=": "LE", ">=": "GE", "=>": "FATARROW",
}

_PUNCT = {
    "{": "LBRACE", "}": "RBRACE", "(": "LPAREN", ")": "RPAREN",
    "<": "LT", ">": "GT", ",": "COMMA", "=": "EQ", "+": "PLUS",
    "-": "MINUS", "*": "STAR", "[": "LBRACKET", "]": "RBRACKET",
    ":": "COLON", ".": "DOT", "|": "PIPE",
}


def tokenize(src: str) -> list:
    tokens = []
    i = 0
    line = 1
    col = 1
    n = len(src)
    while i < n:
        c = src[i]
        if c == "\n":
            line += 1
            col = 1
            i += 1
            continue
        if c in " \t\r":
            i += 1
            col += 1
            continue
        if c == "#":
            # A line comment runs to (but not including) the newline, which the
            # loop then handles to advance the line counter.
            while i < n and src[i] != "\n":
                i += 1
            continue
        if c == '"':
            start_col = col
            j = i + 1
            buf = []
            while j < n and src[j] != '"':
                if src[j] == "\\" and j + 1 < n:
                    esc = src[j + 1]
                    buf.append({"n": "\n", "t": "\t", "\\": "\\",
                                '"': '"'}.get(esc, esc))
                    j += 2
                    continue
                if src[j] == "\n":
                    raise EidosSyntaxError("unterminated string", line, start_col)
                buf.append(src[j])
                j += 1
            if j >= n:
                raise EidosSyntaxError("unterminated string", line, start_col)
            tokens.append(Token("STRING", "".join(buf), line, start_col))
            col += (j - i + 1)
            i = j + 1
            continue
        if c.isdigit():
            start_col = col
            j = i
            while j < n and src[j].isdigit():
                j += 1
            tokens.append(Token("INT", src[i:j], line, start_col))
            col += (j - i)
            i = j
            continue
        if c.isalpha() or c == "_":
            start_col = col
            j = i
            while j < n and (src[j].isalnum() or src[j] == "_"):
                j += 1
            tokens.append(Token("IDENT", src[i:j], line, start_col))
            col += (j - i)
            i = j
            continue
        two = src[i:i + 2]
        if two in _PUNCT2:
            tokens.append(Token(_PUNCT2[two], two, line, col))
            i += 2
            col += 2
            continue
        if c in _PUNCT:
            tokens.append(Token(_PUNCT[c], c, line, col))
            i += 1
            col += 1
            continue
        raise EidosSyntaxError(f"unexpected character {c!r}", line, col)
    tokens.append(Token("EOF", "", line, col))
    return tokens
