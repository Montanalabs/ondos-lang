class EidosTypeError(Exception):
    """Raised when a program violates Eidos's consequence-type rules.

    Every violation is a hard, structural rejection — never a heuristic. Carries
    an optional source position (line/col) that the checker attaches to point at
    the offending construct; `str()` formats it dynamically so the position can
    be filled in after construction.
    """

    def __init__(self, message, line=None, col=None):
        super().__init__(message)
        self.message = message
        self.line = line
        self.col = col

    def __str__(self):
        if self.line is not None:
            return f"{self.message} (line {self.line}, col {self.col})"
        return self.message
