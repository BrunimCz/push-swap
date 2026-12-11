*This project has been created as part of the 42 curriculum by brualexa, SECOND_LOGIN.*

# Push_swap

## Description

Sort unique signed integers using two stacks and the eleven permitted operations. The program measures initial disorder and supports four strategy selectors. Each operation is written to stdout; optional benchmark statistics are written to stderr.

## Instructions

```sh
make
./push_swap 4 2 -1 3
./push_swap --simple 5 4 3 2 1
./push_swap --medium "9 2 4 1 5 3"
./push_swap --complex --bench 9 2 4 1 5 3
./push_swap --adaptive 4 2 -1 3
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG
make clean
make fclean
make re
norminette
```

The official checker is supplied by the school and is not included. No external library is required. Empty arguments, malformed integers, overflow and duplicates are rejected. No arguments produce no output. Multiple strategy selectors are rejected.

## Algorithms and complexity

The stacks use circular doubly linked lists, allowing push, rotate and reverse rotate in constant CPU time. Ranks are calculated from pairwise comparisons without changing the stack. The number of inversions divided by the number of pairs gives the disorder; stacks with fewer than two elements have disorder zero.

- **Simple:** extract successive minima with the shortest rotation direction, stopping when the remainder is sorted. At most O(n) rotations per extraction and O(n) extractions, hence O(n²) operations.
- **Medium:** process consecutive rank chunks of width approximately 2 sqrt(n). Each chunk needs at most one traversal of the remaining A, giving O(n sqrt(n)) operations. Each new chunk occupies a circular contiguous segment in B around its top, with lower-half ranks rotated to the rear. When restoring descending ranks, each target can be reached within O(sqrt(n)) rotations: remaining current-chunk nodes are contiguous circularly, and the next top is either inside that segment or adjacent to it. Removing each chunk exposes the next segment. Total restoration O(n sqrt(n)).
- **Complex:** stable least-significant-bit radix on ranks. Each bit requires at most 2n operations, with ceil(log2(n)) bits, yielding O(n log n) operations.
- **Adaptive:** disorder below 0.2 selects simple, disorder from 0.2 inclusive to 0.5 exclusive selects medium, and disorder at least 0.5 selects radix. These thresholds follow the subject. Low disorder can benefit from the simple algorithm's early sorted check, medium uses rank blocks, high uses the predictable radix bound. All strategies share a constant-size optimization for at most five numbers.

All strategies use O(n) allocated memory for nodes and O(1) auxiliary sorting space. The preprocessing pairwise rank/disorder calculation uses O(n²) CPU time and no stack operations; the operation complexity above is distinct from CPU complexity. No claim is made that every sequence is globally minimal.

## Contributions

**Complete this section with the actual second learner's login and actual contributions before submission.** Both learners must contribute meaningfully and be able to explain every algorithm. No contribution history has been invented.

- brualexa: [describe actual contributions]
- SECOND_LOGIN: [describe actual contributions]

## Resources

- Provided 42 Push_swap subject, sections VI.1–VI.6.
- `man 2 write`, `man 3 malloc`, `man 3 free`.
- AI assistance: ChatGPT generated the initial implementation, Makefile, README and independent operation-replay tests. Both learners must review, understand and adapt the code; update this disclosure to reflect subsequent work.
