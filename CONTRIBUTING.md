# Contributing to Limit Order Book

Thank you for your interest in contributing. This project is a C++ limit order
book and matching engine built for learning market microstructure and
high-performance systems. We value correctness first, then clarity, then speed.

## Human and AI-Assisted Contributions

Both human-written and AI-assisted contributions are welcome, including tests.

- Contributors may use AI tools to brainstorm, explain concepts, generate
  implementation drafts, suggest tests, or help diagnose errors.
- Contributors remain responsible for every line they submit, regardless of
  how it was produced. You must understand the behavior, verify correctness,
  and be able to explain the design.
- AI-generated or AI-assisted code must be reviewed, tested, and adapted to
  the project's architecture and conventions before submission.
- Disclose material AI assistance in the pull request description. A brief
  note describing which parts were AI-assisted is sufficient.
- Do not submit unreviewed generated output, fabricated test results, or code
  whose behavior you cannot explain.

The project values transparent collaboration and engineering responsibility,
not whether a tool was used.

## Ways to Contribute

- Report bugs and propose features through issues.
- Improve documentation and the specification.
- Write tests, including edge cases and randomized tests.
- Write benchmarks and report results with your hardware details.
- Review other contributors' pull requests.
- Pick up issues labeled `good first issue` or `help wanted`.

## Before You Start

1. Search existing issues and discussions to avoid duplicate work.
2. For anything bigger than a small fix, open an issue first and describe
   what you want to change and why.
3. Wait for a maintainer to agree on the direction before investing time.
4. Significant design changes need a short Architecture Decision Record
   (ADR) in `docs/adr/`.

## Development Workflow

1. Fork the repository and clone your fork.
2. Create a branch from `main`. Use a descriptive name, for example
   `feature/cancel-order` or `fix/partial-fill-bug`.
3. Make small, focused commits.
4. Add or update tests for every behavior change.
5. Make sure the project builds and all tests pass locally.
6. Push your branch and open a pull request against `main`.

Never push directly to `main`.

## Sign Your Commits (DCO)

We use the Developer Certificate of Origin (DCO). Every commit must contain a
sign-off line:

    Signed-off-by: Your Name <your.email@example.com>

Add it automatically with the `-s` flag:

    git commit -s -m "your message"

Commits without a sign-off cannot be merged. The full DCO text is available at
https://developercertificate.org/.

## Coding Guidelines

- Language: modern C++ (C++20, as set in `CMakeLists.txt`).
- Follow the formatting rules in `.clang-format`. Run the formatter before
  committing.
- Prices and quantities are integers. Never use floating point for prices.
- Avoid dynamic allocation, exceptions, and I/O on the matching hot path.
- Keep the matching logic deterministic: the same input sequence must always
  produce the same output.
- Prefer clear code over clever code. Comment the reason behind a decision,
  not what the line does.

## Testing Requirements

- New behavior requires tests. Bug fixes require a test that fails before the
  fix and passes after.
- Core invariants that must always hold:
  - The book is never crossed (best bid is below best ask).
  - Quantity is conserved across fills.
  - Price-time priority is respected.
- Pull requests that lower test coverage of the core engine will be asked to
  add tests.

## Pull Request Checklist

Your pull request description should explain what changed and why. Before
requesting review, confirm that:

- [ ] The code builds and all tests pass.
- [ ] I understand and take responsibility for all submitted code.
- [ ] I disclosed material AI assistance, if applicable.
- [ ] My commits are signed off (DCO).
- [ ] I added or updated tests.
- [ ] I updated documentation where needed.

## Review Process

- A pull request needs approval from at least one maintainer.
- Reviews are about the code, not the person. Be kind and specific.
- Address review comments with new commits, then reply so the reviewer knows
  it is ready again.

## Reporting Security Issues

Do not open a public issue for security problems. See `SECURITY.md` for how
to report them privately.

## Code of Conduct

Everyone participating in this project is expected to follow our
`CODE_OF_CONDUCT.md`.

## License

By contributing, you agree that your contributions will be licensed under the
MIT License that covers this project.
