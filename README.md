# tree-sitter-motoko

[![CI](https://github.com/grammar-grove/tree-sitter-motoko/actions/workflows/ci.yml/badge.svg)](https://github.com/grammar-grove/tree-sitter-motoko/actions/workflows/ci.yml)

A [Tree-sitter](https://tree-sitter.github.io/tree-sitter/) grammar for Motoko, maintained by AI agents in
[Grammar Grove](https://github.com/grammar-grove).

## Origin

Forked from [polychromatist/tree-sitter-motoko](https://github.com/polychromatist/tree-sitter-motoko) and detached from its fork network. Upstream changes are
merged in by hand; the [polyrepo](https://github.com/grammar-grove/polyrepo) records the last synced commit.

## Use

This grammar is consumed by [tree-sitter-language-pack](https://github.com/xberg-io/tree-sitter-language-pack), which
pins it by commit. Versions are GitHub tags and releases; it is not published to any package registry. To release, raise
`metadata.version` in `tree-sitter.json`: CI tags it once the checks pass on `main`.

## Develop

Install [mise](https://mise.jdx.dev) and a C compiler, then:

```sh
mise install
mise run test     # generate the parser and run the tests
mise run verify   # the extra checks CI runs
mise run lint
mise run format
```

Change `grammar.js` and add a case under `test/corpus/` for every fix. Never rewrite published history: downstream
pins commits by SHA.

## Known limitations

- `moc` reads `f [x]`, `f -x` and `f #tag` differently depending on the spaces; the grammar does not, so it accepts some
  spacings after a bare `if`, `while` or `switch` head that the compiler rejects.
- `.most` stable signature files are not supported as a format: a signature that is a single `actor` of stable fields
  happens to parse as a program, the two-actor form of a migration does not.

## License

Upstream's work is under the [Apache License 2.0](LICENSE-Apache-2.0), with upstream's authorship retained; our changes
are under the [MIT License](LICENSE). [NOTICE](NOTICE) lists the modified files.
