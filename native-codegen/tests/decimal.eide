# Fixed-point decimals (scale 4): exact money math, no float error.
grant emit
let price = 19.99
let qty = 3.00
privileged {
  emit(price + qty)      # 22.99
  emit(price - qty)      # 16.99
  emit(price * qty)      # 59.97
  emit(price / qty)      # 6.6633  (banker's rounding)
  emit(0.10 + 0.20)      # 0.3     (exact — not 0.30000000000000004)
  emit(to_dec(5))        # 5
  emit(to_int(price))    # 19
}
