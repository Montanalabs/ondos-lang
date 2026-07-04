from dataclasses import dataclass
from typing import Any

from .types import BaseType


@dataclass
class Node:
    """Base class for all AST nodes."""


@dataclass
class Literal(Node):
    """A constant value. Always trusted."""
    value: Any
    base_type: BaseType


@dataclass
class Var(Node):
    """A reference to a previously bound name."""
    name: str


@dataclass
class TaintSource(Node):
    """A builtin returning untrusted data, e.g. web.fetch -> tainted<web>."""
    source: str
    base_type: BaseType


@dataclass
class Combine(Node):
    """Combines two values; the result's trust joins to the least-trusted."""
    left: Node
    right: Node
    base_type: BaseType


@dataclass
class Extract(Node):
    """The ONLY trust-boundary crossing: tainted -> trusted, into a closed
    type, inside a quarantined block. `confidence` is the declared certainty
    floor (0-100) of the extracted value; 100 = fully certain (default)."""
    target_type: BaseType
    source: Node
    confidence: int = 100


@dataclass
class Let(Node):
    """Binds a name to a value in the current environment."""
    name: str
    value: Node


@dataclass
class Assign(Node):
    """Mutation of an existing binding: `x = v`, `x[i] = v`, or `x.f = v`. The
    target is a Var (whole rebind), Index (element), or Field (record field);
    container mutation is copy-on-write, so it never leaks through an alias."""
    target: Node
    value: Node


@dataclass
class While(Node):
    """A loop. The condition must be trusted (no looping on tainted data — the
    same implicit-flow rule as If). A variable may become tainted across
    iterations, so the checker takes an environment trust fixpoint."""
    cond: Node
    body: list  # list[Node]


@dataclass
class SinkCall(Node):
    """A privileged action. Requires every argument to be trusted, and may
    only be called inside a privileged block."""
    name: str
    args: list  # list[Node]


@dataclass
class QuarantinedBlock(Node):
    """Runs its body with no capabilities; may read tainted data."""
    body: list  # list[Node]


@dataclass
class PrivilegedBlock(Node):
    """Holds capabilities; may never touch a tainted value."""
    body: list  # list[Node]


@dataclass
class UsingBlock(Node):
    """Attenuates the available capability set to `caps` (intersected with the
    enclosing scope's set) for its body — least authority. Inherits the
    enclosing reversibility context (commit-ness)."""
    caps: list  # list[str]
    body: list  # list[Node]


@dataclass
class CommitBlock(Node):
    """A privileged-class scope that additionally permits irreversible effects
    (the explicit point of no return). Holds capabilities; never touches
    tainted data."""
    body: list  # list[Node]


@dataclass
class FnDef(Node):
    """A user-defined function. Its body is checked per call site (context-
    sensitive), so trust and capabilities flow through it precisely."""
    name: str
    params: list  # list[str]
    body: list  # list[Node]


@dataclass
class Return(Node):
    """Returns a value from the enclosing function."""
    value: Node


@dataclass
class Compare(Node):
    """A comparison (==, !=, <, >, <=, >=) yielding a bool."""
    op: str
    left: Node
    right: Node


@dataclass
class BoolOp(Node):
    """A boolean 'and'/'or' yielding a bool."""
    op: str
    left: Node
    right: Node


@dataclass
class Not(Node):
    """Boolean negation."""
    operand: Node


@dataclass
class Arith(Node):
    """Integer arithmetic ('-' or '*'). ('+' is Combine, which is polymorphic
    over int-add and str-concat.)"""
    op: str
    left: Node
    right: Node


@dataclass
class ListLit(Node):
    """A list literal [a, b, c]. Conservative taint: the list carries the join
    of its elements' trust."""
    elements: list  # list[Node]


@dataclass
class Index(Node):
    """Container indexing, e.g. xs[i]."""
    container: Node
    index: Node


@dataclass
class RecordLit(Node):
    """A record literal {name: value, ...}. Per-field taint is tracked."""
    fields: list  # list[(str, Node)]


@dataclass
class Field(Node):
    """Field access, e.g. r.name."""
    record: Node
    name: str


@dataclass
class MapLit(Node):
    """A map literal map{k: v, ...}. Unlike records, keys are dynamic
    expressions, so taint is conservative container-level (the join of every
    key's and value's trust), not per-entry. Lookup reuses Index (m[k])."""
    entries: list  # list[(Node, Node)]


@dataclass
class TypeDef(Node):
    """A sum-type (enum) declaration: `type Color = Red | Green | Blue`. An
    enum is a closed type — a finite, known value set — so it doubles as an
    extract<...> domain."""
    name: str
    variants: list  # list[str]


@dataclass
class Match(Node):
    """Pattern match on an enum value. Statement form (mirrors If). The
    scrutinee must be trusted (matching branches on the value — the same
    implicit-flow rule as If). Arms are checked for exhaustiveness."""
    scrutinee: Node
    arms: list  # list[(str, list[Node])] — pattern is a variant name or "_"


@dataclass
class If(Node):
    """A conditional. The condition must be trusted (no branching on tainted
    data — that would be an implicit-flow leak)."""
    cond: Node
    then_body: list  # list[Node]
    else_body: list  # list[Node]
