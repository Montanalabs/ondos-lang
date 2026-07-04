from dataclasses import dataclass, field

from . import ast
from .types import STR, INT, BOOL, one_of
from .lexer import tokenize, EidosSyntaxError
from .checker import Checker
from .cost import CostAnalyzer
from .errors import EidosTypeError


@dataclass(frozen=True)
class Program:
    body: list
    sinks: frozenset
    costs: dict = field(default_factory=dict)   # capability name -> cost
    budget: int | None = None                   # max total cost / run, or None
    irreversible: frozenset = frozenset()       # capabilities needing `commit`
    confidence_req: dict = field(default_factory=dict)  # name -> min floor
    kinds: dict = field(default_factory=dict)           # name -> effect kind
    allowed_kinds: frozenset | None = None              # policy, or None = all
    imports: list = field(default_factory=list)         # imported module names
    inputs: frozenset = frozenset()                     # caps returning tainted
    trusted_reads: frozenset = frozenset()              # ESCAPE HATCH: caps
    # returning TRUSTED external data (self-hosting: read your own source). Makes
    # the guarantee conditional on the source genuinely being trusted; gated by
    # the grant + the allow policy so its use is visible and forbiddable.


def _resolve_type(name: str):
    return {"str": STR, "int": INT, "bool": BOOL}.get(name, one_of(name))


# `map` is a CONTEXTUAL keyword (a map literal only when followed by `{`), so it
# is NOT reserved here — it may be used as an ordinary identifier / function name
# (e.g. the stdlib `map`). See _parse_primary.
_KEYWORDS = {"let", "grant", "quarantined", "privileged", "fetch", "extract",
             "fn", "return", "if", "else", "true", "false", "and", "or", "not",
             "type", "match", "commit", "using", "while"}

_CMP = {"EQEQ": "==", "NE": "!=", "LT": "<", "GT": ">", "LE": "<=", "GE": ">="}


class Parser:
    def __init__(self, tokens: list):
        self.tokens = tokens
        self.pos = 0

    def _peek(self):
        return self.tokens[self.pos]

    def _advance(self):
        tok = self.tokens[self.pos]
        self.pos += 1
        return tok

    def _expect(self, kind: str):
        tok = self._peek()
        if tok.kind != kind:
            raise EidosSyntaxError(
                f"expected {kind}, got {tok.kind} {tok.value!r}",
                tok.line, tok.col,
            )
        return self._advance()

    def _is_keyword(self, word: str) -> bool:
        tok = self._peek()
        return tok.kind == "IDENT" and tok.value == word

    def _stamp(self, node, tok):
        # Record source position on a node (a plain attribute, not a dataclass
        # field — so it never affects equality or the generic AST walks). Only
        # set if unset, so the innermost/earliest construct keeps its position.
        if getattr(node, "line", None) is None:
            node.line = tok.line
            node.col = tok.col
        return node

    def parse_program(self) -> Program:
        body = []
        sinks = set()
        costs = {}
        irreversible = set()
        confidence_req = {}
        kinds = {}
        allowed_kinds = None
        imports = []
        inputs = set()
        trusted_reads = set()
        budget = None
        while self._peek().kind != "EOF":
            if self._is_keyword("import"):
                self._advance()  # 'import'
                imports.append(self._expect("IDENT").value)
            elif self._is_keyword("grant"):
                grant = self._parse_grant()
                sinks |= grant[0]
                costs.update(grant[1])
                irreversible |= grant[2]
                confidence_req.update(grant[3])
                kinds.update(grant[4])
                inputs |= grant[5]
                trusted_reads |= grant[6]
            elif self._is_keyword("allow"):
                if allowed_kinds is not None:
                    tok = self._peek()
                    raise EidosSyntaxError(
                        "duplicate 'allow' declaration", tok.line, tok.col)
                allowed_kinds = self._parse_allow()
            elif self._is_keyword("budget"):
                if budget is not None:
                    tok = self._peek()
                    raise EidosSyntaxError(
                        "duplicate 'budget' declaration", tok.line, tok.col)
                self._advance()  # 'budget'
                budget = int(self._expect("INT").value)
            else:
                body.append(self._parse_statement())
        return Program(body, frozenset(sinks), costs, budget,
                       frozenset(irreversible), confidence_req, kinds,
                       allowed_kinds, imports, frozenset(inputs),
                       frozenset(trusted_reads))

    def _parse_statement(self):
        tok = self._peek()
        return self._stamp(self._parse_statement_inner(), tok)

    def _parse_statement_inner(self):
        if self._is_keyword("let"):
            return self._parse_let()
        if self._is_keyword("fn"):
            return self._parse_fn()
        if self._is_keyword("return"):
            return self._parse_return()
        if self._is_keyword("if"):
            return self._parse_if()
        if self._is_keyword("type"):
            return self._parse_type()
        if self._is_keyword("match"):
            return self._parse_match()
        if (self._is_keyword("quarantined") or self._is_keyword("privileged")
                or self._is_keyword("commit")):
            return self._parse_block()
        if self._is_keyword("using"):
            return self._parse_using()
        if self._is_keyword("while"):
            return self._parse_while()
        # An expression statement — or, if a single `=` (not `==`) follows an
        # lvalue, an assignment. `=` is not an expression operator, so the
        # expression parse stops at it and we can peek for it here.
        expr = self._parse_expr()
        if self._peek().kind == "EQ":
            self._advance()
            return ast.Assign(expr, self._parse_expr())
        return expr

    def _parse_while(self):
        self._advance()  # 'while'
        cond = self._parse_expr()
        self._expect("LBRACE")
        body = []
        while self._peek().kind not in ("RBRACE", "EOF"):
            body.append(self._parse_statement())
        self._expect("RBRACE")
        return ast.While(cond, body)

    def _parse_fn(self):
        self._advance()  # 'fn'
        name = self._expect("IDENT")
        if name.value in _KEYWORDS:
            raise EidosSyntaxError(
                f"reserved keyword {name.value!r} cannot be a function name",
                name.line, name.col,
            )
        self._expect("LPAREN")
        params = []
        if self._peek().kind != "RPAREN":
            params.append(self._expect("IDENT").value)
            while self._peek().kind == "COMMA":
                self._advance()
                params.append(self._expect("IDENT").value)
        self._expect("RPAREN")
        self._expect("LBRACE")
        body = []
        while self._peek().kind not in ("RBRACE", "EOF"):
            body.append(self._parse_statement())
        self._expect("RBRACE")
        return ast.FnDef(name.value, params, body)

    def _parse_return(self):
        self._advance()  # 'return'
        return ast.Return(self._parse_expr())

    def _parse_let(self):
        self._advance()  # 'let'
        name = self._expect("IDENT")
        if name.value in _KEYWORDS:
            raise EidosSyntaxError(
                f"reserved keyword {name.value!r} cannot be used as a name",
                name.line, name.col,
            )
        self._expect("EQ")
        value = self._parse_expr()
        return ast.Let(name.value, value)

    def _parse_if(self):
        self._advance()  # 'if'
        cond = self._parse_expr()
        then_body = self._parse_brace_block()
        else_body = []
        if self._is_keyword("else"):
            self._advance()
            else_body = self._parse_brace_block()
        return ast.If(cond, then_body, else_body)

    def _parse_type(self):
        self._advance()  # 'type'
        name = self._expect("IDENT")
        self._expect("EQ")
        variants = [self._parse_variant_def()]
        while self._peek().kind == "PIPE":
            self._advance()
            variants.append(self._parse_variant_def())
        return ast.TypeDef(name.value, variants)

    def _parse_variant_def(self):
        # `Name` (nullary) or `Name(p1, p2, ...)` (payload-carrying). The param
        # names are cosmetic — only the arity matters.
        vname = self._expect("IDENT").value
        return (vname, self._parse_paren_idents())

    def _parse_paren_idents(self):
        names = []
        if self._peek().kind == "LPAREN":
            self._advance()
            if self._peek().kind != "RPAREN":
                names.append(self._expect("IDENT").value)
                while self._peek().kind == "COMMA":
                    self._advance()
                    names.append(self._expect("IDENT").value)
            self._expect("RPAREN")
        return names

    def _parse_match(self):
        self._advance()  # 'match'
        scrutinee = self._parse_expr()
        self._expect("LBRACE")
        arms = []
        while self._peek().kind not in ("RBRACE", "EOF"):
            name = self._expect("IDENT").value          # variant name or "_"
            bindings = self._parse_paren_idents()        # payload bindings
            self._expect("FATARROW")
            body = self._parse_brace_block()
            arms.append((name, bindings, body))
        self._expect("RBRACE")
        return ast.Match(scrutinee, arms)

    def _parse_using(self):
        self._advance()  # 'using'
        caps = [self._expect("IDENT").value]
        while self._peek().kind == "COMMA":
            self._advance()
            caps.append(self._expect("IDENT").value)
        body = self._parse_brace_block()
        return ast.UsingBlock(caps, body)

    def _parse_brace_block(self):
        self._expect("LBRACE")
        body = []
        while self._peek().kind not in ("RBRACE", "EOF"):
            body.append(self._parse_statement())
        self._expect("RBRACE")
        return body

    # --- expressions (precedence: or < and < not < comparison < +) -----

    def _parse_expr(self):
        tok = self._peek()
        return self._stamp(self._parse_or(), tok)

    def _parse_or(self):
        node = self._parse_and()
        while self._is_keyword("or"):
            self._advance()
            node = ast.BoolOp("or", node, self._parse_and())
        return node

    def _parse_and(self):
        node = self._parse_not()
        while self._is_keyword("and"):
            self._advance()
            node = ast.BoolOp("and", node, self._parse_not())
        return node

    def _parse_not(self):
        if self._is_keyword("not"):
            self._advance()
            return ast.Not(self._parse_not())
        return self._parse_comparison()

    def _parse_comparison(self):
        node = self._parse_additive()
        kind = self._peek().kind
        if kind in _CMP:
            self._advance()
            return ast.Compare(_CMP[kind], node, self._parse_additive())
        return node

    def _parse_additive(self):
        node = self._parse_multiplicative()
        while self._peek().kind in ("PLUS", "MINUS"):
            op = self._advance().kind
            right = self._parse_multiplicative()
            if op == "PLUS":
                node = ast.Combine(node, right, STR)
            else:
                node = ast.Arith("-", node, right)
        return node

    def _parse_multiplicative(self):
        node = self._parse_primary()
        while self._peek().kind == "STAR":
            self._advance()
            node = ast.Arith("*", node, self._parse_primary())
        return node

    def _parse_primary(self):
        tok = self._peek()
        return self._stamp(self._parse_primary_inner(), tok)

    def _parse_primary_inner(self):
        if self._peek().kind == "MINUS":
            self._advance()
            # Unary minus desugars to `0 - operand` (integer negation), so it
            # reuses the existing int-only Arith rules and trust flow.
            return ast.Arith("-", ast.Literal(0, INT), self._parse_primary())
        node = self._parse_atom()
        while True:
            kind = self._peek().kind
            if kind == "LBRACKET":
                self._advance()
                index = self._parse_expr()
                self._expect("RBRACKET")
                node = ast.Index(node, index)
            elif kind == "DOT":
                self._advance()
                name = self._expect("IDENT")
                node = ast.Field(node, name.value)
            else:
                return node

    def _parse_list(self):
        self._expect("LBRACKET")
        elements = []
        if self._peek().kind != "RBRACKET":
            elements.append(self._parse_expr())
            while self._peek().kind == "COMMA":
                self._advance()
                elements.append(self._parse_expr())
        self._expect("RBRACKET")
        return ast.ListLit(elements)

    def _parse_record(self):
        self._expect("LBRACE")
        fields = []
        if self._peek().kind != "RBRACE":
            fields.append(self._parse_field_entry())
            while self._peek().kind == "COMMA":
                self._advance()
                fields.append(self._parse_field_entry())
        self._expect("RBRACE")
        return ast.RecordLit(fields)

    def _parse_field_entry(self):
        name = self._expect("IDENT")
        self._expect("COLON")
        return (name.value, self._parse_expr())

    def _parse_map(self):
        self._advance()  # 'map'
        self._expect("LBRACE")
        entries = []
        if self._peek().kind != "RBRACE":
            entries.append(self._parse_map_entry())
            while self._peek().kind == "COMMA":
                self._advance()
                entries.append(self._parse_map_entry())
        self._expect("RBRACE")
        return ast.MapLit(entries)

    def _parse_map_entry(self):
        key = self._parse_expr()
        self._expect("COLON")
        return (key, self._parse_expr())

    def _parse_atom(self):
        tok = self._peek()
        if tok.kind == "LPAREN":               # parenthesized grouping
            self._advance()
            inner = self._parse_expr()
            self._expect("RPAREN")
            return inner
        if tok.kind == "LBRACKET":
            return self._parse_list()
        if tok.kind == "LBRACE":
            return self._parse_record()
        if tok.kind == "STRING":
            self._advance()
            return ast.Literal(tok.value, STR)
        if tok.kind == "INT":
            self._advance()
            return ast.Literal(int(tok.value), INT)
        if tok.kind == "IDENT":
            if tok.value == "fetch":
                return self._parse_fetch()
            if tok.value == "extract":
                return self._parse_extract()
            # `map` is a map literal only when immediately followed by `{`;
            # otherwise it is an ordinary identifier (value, call, or fn name).
            if tok.value == "map" and self.tokens[self.pos + 1].kind == "LBRACE":
                return self._parse_map()
            if tok.value == "true":
                self._advance()
                return ast.Literal(True, BOOL)
            if tok.value == "false":
                self._advance()
                return ast.Literal(False, BOOL)
            if tok.value in _KEYWORDS:
                raise EidosSyntaxError(
                    f"unexpected keyword {tok.value!r}", tok.line, tok.col
                )
            self._advance()
            if self._peek().kind == "LPAREN":
                args = self._parse_call_args()
                return ast.SinkCall(tok.value, args)
            return ast.Var(tok.value)
        raise EidosSyntaxError(
            f"unexpected {tok.kind} {tok.value!r}", tok.line, tok.col
        )

    def _parse_fetch(self):
        self._advance()  # 'fetch'
        self._expect("LT")
        source = self._expect("IDENT")
        self._expect("GT")
        return ast.TaintSource(source.value, STR)

    def _parse_block(self):
        keyword = self._advance().value  # 'quarantined' or 'privileged'
        self._expect("LBRACE")
        body = []
        while self._peek().kind not in ("RBRACE", "EOF"):
            body.append(self._parse_statement())
        self._expect("RBRACE")
        if keyword == "quarantined":
            return ast.QuarantinedBlock(body)
        if keyword == "commit":
            return ast.CommitBlock(body)
        return ast.PrivilegedBlock(body)

    def _parse_extract(self):
        self._advance()  # 'extract'
        self._expect("LT")
        type_name = self._expect("IDENT")
        self._expect("GT")
        self._expect("LPAREN")
        source = self._parse_expr()
        self._expect("RPAREN")
        confidence = 100
        if self._is_keyword("confidence"):  # optional declared certainty floor
            self._advance()
            confidence = int(self._expect("INT").value)
        return ast.Extract(_resolve_type(type_name.value), source, confidence)

    def _parse_call_args(self):
        self._expect("LPAREN")
        args = []
        if self._peek().kind != "RPAREN":
            args.append(self._parse_expr())
            while self._peek().kind == "COMMA":
                self._advance()
                args.append(self._parse_expr())
        self._expect("RPAREN")
        return args

    def _parse_grant(self):
        self._advance()  # 'grant'
        # names, costs, irrev, conf, kinds, inputs, trusted_reads
        acc = (set(), {}, set(), {}, {}, set(), set())
        self._parse_grant_entry(*acc)
        while self._peek().kind == "COMMA":
            self._advance()
            self._parse_grant_entry(*acc)
        return acc

    def _parse_grant_entry(self, names: set, costs: dict, irreversible: set,
                           confidence: dict, kinds: dict, inputs: set,
                           trusted_reads: set) -> None:
        name = self._expect("IDENT").value
        names.add(name)
        # Contextual modifiers, in any order, special only right after a name:
        # `: kind`, `cost N`, `irreversible`, `reversible` (no-op), `confidence N`.
        while True:
            if self._peek().kind == "COLON":
                self._advance()
                kinds[name] = self._expect("IDENT").value
            elif self._is_keyword("cost"):
                self._advance()
                costs[name] = int(self._expect("INT").value)
            elif self._is_keyword("irreversible"):
                self._advance()
                irreversible.add(name)
            elif self._is_keyword("reversible"):
                self._advance()
            elif self._is_keyword("confidence"):
                self._advance()
                confidence[name] = int(self._expect("INT").value)
            elif self._is_keyword("input"):
                self._advance()
                inputs.add(name)
            elif self._is_keyword("trusted"):
                self._advance()
                inputs.add(name)          # a data-returning capability...
                trusted_reads.add(name)   # ...whose result is TRUSTED
            else:
                break

    def _parse_allow(self) -> frozenset:
        self._advance()  # 'allow'
        kinds = {self._expect("IDENT").value}
        while self._peek().kind == "COMMA":
            self._advance()
            kinds.add(self._expect("IDENT").value)
        return frozenset(kinds)


def parse(src: str) -> Program:
    return Parser(tokenize(src)).parse_program()


def check_source(src: str, *, resolver=None) -> None:
    """Parse Eidos source and type-check it. Raises EidosSyntaxError for
    malformed text or EidosTypeError for well-formed-but-unsafe code. Imports
    are resolved through `resolver(name) -> source` (None = no imports allowed)."""
    from .modules import load_imports
    program = parse(src)
    body = load_imports(program, resolver) + program.body
    Checker(sinks=set(program.sinks),
            irreversible=set(program.irreversible),
            confidence_req=dict(program.confidence_req),
            kinds=dict(program.kinds),
            allowed_kinds=program.allowed_kinds,
            inputs=set(program.inputs),
            trusted_reads=set(program.trusted_reads),
            ).check_program(body)
    if program.budget is not None:
        CostAnalyzer(program.costs, program.budget,
                     set(program.sinks)).check(body)


def _checker_for(program) -> Checker:
    return Checker(sinks=set(program.sinks),
                   irreversible=set(program.irreversible),
                   confidence_req=dict(program.confidence_req),
                   kinds=dict(program.kinds),
                   allowed_kinds=program.allowed_kinds,
                   inputs=set(program.inputs),
            trusted_reads=set(program.trusted_reads))


def check_source_all(src: str, *, resolver=None) -> list:
    """Like check_source, but returns a LIST of ALL errors (empty = safe), for
    multi-error diagnostics. A syntax or module-resolution error short-circuits
    to a single-element list (parsing can't continue past it)."""
    from .modules import load_imports
    try:
        program = parse(src)
    except EidosSyntaxError as e:
        return [e]
    try:
        body = load_imports(program, resolver) + program.body
    except EidosTypeError as e:
        return [e]
    errors = _checker_for(program).check_all(body)
    if not errors and program.budget is not None:
        try:
            CostAnalyzer(program.costs, program.budget,
                         set(program.sinks)).check(body)
        except EidosTypeError as e:
            errors.append(e)
    return errors
