# Floating Point Mini-Workshop

2025-12-10
by Toby

## The question

Given two uniformly chosen 64-bit floating point numbers **_a_** and **_b_**,
if you compute their sum **_c_ = _a_ + _b_**, what is the probability that
**_c_ != _a_ && _c_ != _b_**?

A.K.A. what’s the probability that their sum is a new number, and not just one
of the two original numbers?

#### Why ask this?

The answer to this question is not inherently important.

But, finding and understanding its answer gives valuable insight into the
strengths and limitations of floating-point numbers, and allows writing better
floating-point code.

## Approach 1: Just test it and see!

Given two uniformly chosen 64-bit floating point numbers **_a_** and **_b_**,
if you compute their sum **_c_ = _a_ + _b_**, what is the probability that
**_c_ != _a_ && _c_ != _b_**?

→ <u>We can write a program to test this.</u>

```c
static double random_double(unsigned i);
int main() {
  unsigned total = 10000000;
  unsigned unique = 0;
  for (unsigned i = 0; i < total; ++i) {
    double a = random_double(i);
    double b = random_double(i + 1);
    double c = a + b;
    if (c != a && c != b)
      ++unique;
  }
  printf("Unique: %.02f%%\n", (double) unique / total * 100);
}
```

Answer: **5.25%**!

## Approach 2: Analysis

### 64-bit Floats

<u>What’s a 64-bit floating point number?</u>

IEEE 754\
C++: `double`, `f64`, `5.0`\
Matlab: `‘double’`, `5`, `pi`\
Python: `float`, `5.0`

Hard-wired into CPU designs since 1985.

<u>64 bits</u>:

- Sign (1 bit)
- Exponent (11 bits)
- Mantissa (52 bits)

```
┌──────────┬───────────────┬───────────────┐
│ Sign [1] │ Exponent [11] │ Mantissa [52] │
└──────────┴───────────────┴───────────────┘
┌───┬─────┬───────┐
│ S │  E  │   M   │
└───┴─────┴───────┘
```

<u>Numeric value: binary scientific notation</u>\
Numeric value: **_S_ × 1._M_ × 2^(_E_–1023)**\
Ignoring sign (positive only): **1._M_ × 2^(_E_–1023)**

**Example: 5.0**\
5 (decimal) = 101 (binary)\
Abbreviated: 5d = **101b**\
In binary scientific notation: 101b = **1.01b × 2^2**\
  _M_ = 01b\
  _E_ = 2 + 1023 = 10000000001b\
64-bit floating point bits:
```
0 10000000001 01…(50 zeros)
S      E           M
```

**Example: 24.0**\
24 = (1)16 + (1)8 + (0)4 + (0)2 + (0)1\
24d = 11000b\
Binary scientific notation: 11000b = **1.1b × 2^4**\
_M_ = 1b\
_E_ = 4 + 1023 = 10000000011b\
64-bit floating point bits:
```
0 10000000011 1…(51 zeros)
S      E          M
```

**Summary:**\
5.0 → 1.01b × 2^2 → `0 10000000001 01000000…`\
24.0 → 1.1b × 2^4 → `0 10000000011 10000000…`

#### Question (reprised)

Given two uniformly chosen 64-bit floating point numbers **_a_** and **_b_**,
if you compute their sum **_c_ = _a_ + _b_**, what is the probability that
**_c_ != _a_ && _c_ != _b_**?

Next: **addition**!

### Addition

_a_ + _b_

Example:\
_a_ = 5 (**1.01b × 2^2**)\
_b_ = 24 (**1.1b × 2^4**)

#### Step 1: Expand scientific notation back into standard form

_a_ = 5:\
**1.01**b × 2^2\
…0000**101**.00…

_b_ = 24:\
**1.1**b × 2^4\
…00**11**000.00…

#### Step 2: Add each place

```
…0000101.00…     (5)
…0011000.00… +   (24)
──────────────
…0011101.00…     (29)
```

(addition made simple here by lack of overflow/carrying the 1)

#### Step 3: Back into scientific notation

…00**11101**.00… → **1.1101**b × 2^4 = 29d

64-bit float bits:\
`0 10000000011 1101…(48 zeros)`

Addition looks good. <u>So where does it go wrong?</u>

Numbers of significantly different magnitudes:\
_a_ = 2<sup>53</sup>\
_b_ = 1

What are these in scientific notation?\
_a_: 1.0 × 2<sup>53</sup>\
_b_: 1.0 × 2<sup>0</sup>

What are the float bits?\
_a_: `0 10000110100 …(52 zeros)`\
_b_: `0 01111111111 …(52 zeros)`

(note, 10000110100b = 53 + 1023)

**Let’s add them together.**

#### 1. Expand into standard form

_a_ = 2<sup>53</sup> = …010…(53 zeros)…0.0…\
_b_ = 1 = …01.0…

#### 2. Add each place

```
…10…(53 zeros)…0.0…
…000000000000001.0… +
─────────────────────
…10…(52 zeros)…1.0…
```

#### 3. Put back into scientific notation

1.…(52 zeros)…1 × 2<sup>53</sup>\
Bits:
```
0 10000110100 0…(52 zeros)…1
S      E            M
```

**Q: ^ What’s wrong with this picture?**\
A: There are only 52 mantissa bits.

Bits:
```
0 10000110100 …(52 zeros)…1 →
0 10000110100 …(52 zeros)
```

Trailing **1** vanishes. _Round-off error._

_a_ = 2<sup>53</sup>\
_b_ = 1\
_a_ + _b_ = _a_

Under **what conditions** does this happen?\
_a_: **1._M<sub>A</sub>_ × 2<sup>_E<sub>A</sub>_</sup>**\
_b_: **1._M<sub>B</sub>_ × 2<sup>_E<sub>B</sub>_</sup>**

Conditions on **_M<sub>A</sub>_**, **_M<sub>B</sub>_**, **_E<sub>A</sub>_**, **_E<sub>B</sub>_**?

→ We want **_E<sub>A</sub>_** and **_E<sub>B</sub>_** to be “similar”. Otherwise complete round-off happens.

Exact criteria: |**_E<sub>A</sub>_** – **_E<sub>B</sub>_**| ≤ 52

**Question (reprised)**\
Given two uniformly chosen 64-bit floating point numbers **_a_** and **_b_**,
if you compute their sum **_c_ = _a_ + _b_**, what is the probability that
**_c_ != _a_ && _c_ != _b_**?

→ What’s the chance that |**_E<sub>A</sub>_** – **_E<sub>B</sub>_**| ≤ 52?

#### Uniformly randomly choosing a double

Given fixed **_a_** (**_M<sub>A</sub>_**, **_E<sub>A</sub>_**), if you randomly choose b, what’s the chance that |**_E<sub>A</sub>_** – **_E<sub>B</sub>_**| ≤ 52?

Recall bit allocation:
```
┌──────────┬───────────────┬───────────────┐
│ Sign [1] │ Exponent [11] │ Mantissa [52] │
└──────────┴───────────────┴───────────────┘
```

**_E<sub>B</sub>_** (exponent) ~ 11 bits\
What’s the range of **_E<sub>B</sub>_**?\
2<sup>11</sup> = 2048

What’s the chance |**_E<sub>A</sub>_** – **_E<sub>B</sub>_**| ≤ 52?\
Approx. 2 × 52 / 2048 ≈ 5%.\

5% confirms our finding from the empirical test.

#### The rule of thumb

Floating point numbers misbehave when adding or subtracting numbers with significantly different magnitudes.

Dynamic range: 2<sup>52</sup> ≈ 4 × 10<sup>15</sup>.

### Implications for SLABbers

<u>Cosmic distances</u>

Distance from Sun: **~1e11**\
Distance from Earth: **~1e7**\
Distance between spacecraft: **~1e-6**

Close enough to start thinking about for formation-flying around Earth. Necessary to think about for interplanetary FF.

<u>Orbit propagation</u>

Relative trajectories from differencing absolute trajectories: **round-off errors compound every time step**. Propagating two absolute trajectories around the Sun (**1e7** magnitude), each might have round-off error on order of **1e–8**. Relative trajectory will accumulate **1e–8** error every step. Insignificant for absolute trajectories, may be significant for precise formation-flying. Worse for interplanetary trajectories around Sun.

Ultimate solution, if necessary: use relative orbit propagation.

<u>Covariance matrices</u>

Operating on covariance matrices containing quantities with hugely different magnitudes is likely to throw away information about smaller quantities or lose positive-definiteness.

Example filter state (SWARM-Ex):
- ECI positions [m] **~1e7**
- Atmospheric density [kg/m³] **~1e-12**

**Potential solution:** Use different units, or scale every entry of your state by a normalizing factor (best possible stability had by scaling everything to be close to magnitude 1).

**Potential solution:** Multiplicative filter update.

<u>Linear interpolation</u>

a + t (b – a)\
vs.\
(1 – t) a + t b

Option 1 may not evaluate to **_b_** at **_t_** = 1, if _a_ is large and _b_ is small. Option 2 is more numerically stable.

<u>Projection onto plane</u>

Vector _v_, plane normal vector _n_.\
Unit vector _n_, but _v_ may be very large.

_v_ - (_n_ • _v_) _n_\
vs.\
(_I_ - _n_ _n_<sup>T</sup>) _v_

Option 1 not numerically stable if _v_ is very large in out-of-plane direction, even if it has a very small and precise in-plane component. Option 2 will reliably extract small in-plane component.

<u>Summing/averaging</u>

List of many floats **_x<sub>1</sub>_**, **_x<sub>2</sub>_**, **_x<sub>3</sub>_**, … **_x<sub>n</sub>_**.\
Some huge, some tiny.

Sort first by magnitude (smallest to largest), then add them.

<u>Computer graphics</u>

Even worse! Most GPUs don’t support double-precision floating point arithmetic. Single-precision only.

**From Reddit:**\
[Don't forget Floating origin if you're working with large worlds. I did....](https://www.reddit.com/r/Unity3D/comments/148ctmb/dont_forget_floating_origin_if_youre_working_with/)

## So what?

<u>Floating point numbers are not the numbers we spent 20 years learning about in math classes.</u>

They are not a field.

- Commutative operations? No
- Associative operations? <u>Hell no</u>
- Multiplicative inverses? No
- Infinite? No
- Continuous? No

#### Does it really matter?

It is tempting to dismiss floating-point numbers’ non-idealities as annoying, not your problem, or rare enough not to think about.

“I will make sure the math is correct. If the computer doesn’t do it right, too bad, that’s the computer’s fault.”

Computer math _is_ your math.

Languages that use IEEE 754 floats:
- C
- C++
- Matlab
- Python
- Javascript
- Julia
- …whatever one you are using
- …except Wolfram Mathematica (or symbolic math libraries).

For an algorithm to be useful, its implementation must be useful.

It is possible for your math to be correct, and yet your algorithm to produce incorrect results.

1. You can **save yourself time** debugging your math if you know your numerics are questionable.
2. You can **save your future self and other SLABbers time** by being aware of float round-off and structuring your algorithms to avoid it.
