# erpl_tunnel — renamed to quack_tunnel

`erpl_tunnel` is now **`quack_tunnel`**. This repository builds a tiny stub extension named
`erpl_tunnel` **for the get.erpl.io repository only**. Loading it fails on purpose, with a
message that says where the extension went, so nobody is left guessing why
`LOAD erpl_tunnel` stopped working.

On the **community** repository `erpl_tunnel` is not built from here: it is an official alias
(`duckdb/duckdb-extension-alias`, `canonical_name: quack_tunnel`), so
`INSTALL erpl_tunnel FROM community; LOAD erpl_tunnel;` silently installs and loads `quack_tunnel`.

```sql
LOAD erpl_tunnel;
-- Invalid Input Error: ... The erpl_tunnel extension has been renamed to quack_tunnel.
--   Run: INSTALL quack_tunnel FROM community; LOAD quack_tunnel; ...
```

To migrate, install the new extension. Its functions, secrets and settings are unchanged:

```sql
INSTALL quack_tunnel FROM community;
LOAD quack_tunnel;
-- or, from the DataZoo repository:
INSTALL quack_tunnel FROM 'http://get.erpl.io';
```

- Real extension: <https://github.com/DataZooDE/quack-tunnel> (formerly `erpl-tunnel`)

## Why a stub

The community repository has an alias mechanism (see above); get.erpl.io does not. Publishing a
small extension under the old name is how users of the old name on get.erpl.io get a clear
pointer instead of a missing file. It must not be submitted to community: that repository's
docs generation loads every extension, and this one is built to fail on load.

## Development

The stub is built as a loadable module only (`DONT_LINK` on DuckDB 1.x; non-static default on 2.0+).
A statically linked stub would throw while DuckDB starts and stop the shell from launching.

```bash
make test_redirect   # release build, then assert LOAD fails and names quack_tunnel
```

The extension-ci-tools SQL tests are skipped (`SKIP_TESTS=1`, `skip_tests: true` in CI),
because they `require` the extension and this one must fail to load.
`scripts/smoke_test.py` is the test instead.

## License

MIT
