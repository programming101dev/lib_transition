# lib_transition

`p101_transition` is the smallest reusable transition mechanism in the p101
workspace. A rule maps a `(state, event)` pair to a next state and an opaque
numeric value.

The library owns mechanism only:

- linear lookup for tiny immutable rule sets;
- caller-owned open-addressed lookup tables for repeated lookup;
- duplicate-rule and capacity validation.

It deliberately has no allocator, callbacks, effects, logging, error object,
or lifecycle policy. Callers own all rule and slot storage for the entire
lifetime of a table. `lib_fsm` remains the owner of executable callbacks,
decisions, effects, receipts, and error reporting.

## Contract

Admitted inputs are arrays of `p101_transition_rule` values and caller-owned
slot storage. Outputs are an explicit status and a borrowed pointer to the
matched rule. Lookup is deterministic; the hashed form has average constant
lookup cost at a maximum load factor of one half.

The library does not prove that a state machine is complete, reachable, live,
or appropriate for an application. It only validates the structural properties
needed by its lookup mechanism.

Run `./check.sh` for the strict build and `./test.sh` for focused unit tests.
