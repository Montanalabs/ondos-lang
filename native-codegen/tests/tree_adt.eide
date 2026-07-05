grant emit
type Tree = Leaf(v) | Node(a, b)

fn sum(t) {
  match t {
    Leaf(v) => { return v }
    Node(a, b) => { return sum(a) + sum(b) }
  }
}

fn depth(t) {
  match t {
    Leaf(v) => { return 1 }
    Node(a, b) => {
      let da = depth(a)
      let db = depth(b)
      if da > db { return da + 1 } else { return db + 1 }
    }
  }
}

let t = Node(Node(Leaf(1), Leaf(2)), Leaf(3))
privileged {
  emit(sum(t))
  emit(depth(t))
}
