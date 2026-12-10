# Engine tests (development only)

This folder is a self-contained test harness for `src/engine/`. It is not part
of the mandatory cub3D program and is not linked by the root `Makefile`.

- Test-only sources: `test_*.c`, `dev_*.c`, `dev.h`, `test_fixtures.py`
- Build and run: `make -C tests/engine test`
- Test assets: `tests/engine/fixtures/`

Delete the whole folder before submission:

```sh
rm -rf tests
```
