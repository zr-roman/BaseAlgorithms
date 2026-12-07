# Operator overloading example

`Person` is an exercise in C++ operator overloading. Its operations manipulate the
stored name as a string; they are deliberately artificial and do not model real
operations on people.

Given `Person a("Anna")` and `Person b("Bob")`:

| Expression | Effect | Result |
| --- | --- | --- |
| `a + b` | Leaves both operands unchanged. | A new `Person` named `Anna+Bob`. |
| `a - b` | Leaves both operands unchanged. It does not remove `Bob`. | A new `Person` named `Anna-Bob`. |
| `a += b` | Changes `a` to `Anna+Bob`. | A reference to `a`. |
| `a -= b` | Changes `a` to `Anna-Bob`. | A reference to `a`. |
| `++a` | Changes `a` to `Anna+Anna`. | A reference to the changed `a`. |
| `a++` | Changes `a` to `Anna+Anna`. | A copy of `a` from before the change. |
| `--a` | Removes the last byte of `a`'s name; an empty name stays empty. | A reference to the changed `a`. |
| `a--` | Removes the last byte of `a`'s name; an empty name stays empty. | A copy of `a` from before the change. |

Each row assumes the original values of `a` and `b`. Increment and decrement
are not inverse operations in this example. The postfix forms have an unused
`int` parameter to distinguish them from the prefix forms.

The name is stored in `std::string`, and decrement removes a **byte**, not
necessarily a character. For UTF-8 text, removing one byte can leave invalid
UTF-8; the decrement example is therefore intended for ASCII names.

There is also a separate `a + pointer` overload where `pointer` is a
`std::shared_ptr<Person>`. It creates a new `Person` named `Anna+Bob` and returns
a `std::shared_ptr<Person>` to demonstrate a result that can have shared
ownership. The operands are unchanged. A null pointer causes
`std::invalid_argument`; shared ownership is an example choice, not a requirement
of string concatenation.
