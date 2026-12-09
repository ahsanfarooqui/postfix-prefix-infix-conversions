# Infix / Prefix / Postfix Conversions in C++

Classic expression-notation algorithms in C++, each built on a hand-written **linked-list stack**.

| Program | Converts | Example |
|---------|----------|---------|
| `Infix to postfix conversion.cpp` | infix → postfix (shunting-yard) | `a+b*(c^d-e)^(f+g*h)-i` → `abcd^e-fgh*+^*+i-` |
| `Infix to prefix conversion.cpp` | infix → prefix | `(a-b/c)*(a/k-l)` → `*-a/bc-/akl` |
| `Postfix to Infix conversion.cpp` | postfix → fully parenthesised infix | `ab*c+` → `((a*b)+c)` |
| `Prefix to infix conversion.cpp` | prefix → fully parenthesised infix | `*-A/BC-/AKL` → `((A-(B/C))*((A/K)-L))` |
| `postfix to prefix converstion.cpp` | postfix → prefix | `AB+CD-*` → `*+AB-CD` |
| `Postfix Evaluation.cpp` | evaluates a postfix expression | `23*5+` → `11`, `12 3 * 5 +` → `41` |

**Syntax:** operands are single letters or digits; operators are `+ - * / ^` (`^` is right-associative); parentheses `( )`. Spaces are ignored. Postfix evaluation also accepts space-separated multi-digit numbers.

## Build & run

```bash
g++ -std=c++11 -O2 -o infix2postfix "Infix to postfix conversion.cpp"
./infix2postfix
Enter an infix expression (blank line to quit): a+b*c
The postfix expression is: abc*+
```

Each program loops so you can convert several expressions; press Enter on an empty line to quit.

## Changelog

The original programs compiled but had several runtime bugs. They have been rewritten around a small templated `Stack<T>` class:

- The global stack started with a dummy node, so `isEmpty()` was never true and the sentinel's garbage value could end up in the output.
- `Infix to postfix` called methods on an uninitialised pointer (`node *n1;`) and then `delete`d it, which is undefined behaviour.
- Stack destructors never advanced (`temp = this->next`), so they looped forever or freed the same node twice. Popped nodes were also never freed.
- Popping an empty stack returned an uninitialised value. Malformed expressions now produce a clear error instead.
- `^` was treated as left-associative. It is now right-associative (`a^b^c` → `abc^^`).
- `Prefix to infix` printed "PostFix Expression is:" and relied on a reverse-the-string trick. It now builds the infix expression directly.
- Postfix evaluation checks for division by zero and leftover operands, and supports multi-digit numbers.
