# Verification at delivery

- `make test`: all 11 original tests passed with the portable frontend.
- `make test-backend`: direct AST fixture and 5/5 semantic negative checks passed.
- New language cases passed in individual or partial suite runs: typed data and records, error checks, showcase, shapes, styles, animation markup, and embedded raster image.
- Mocked text API retry and mocked image API input passed. Offline reconstruction of a circle and rectangle was compiled successfully in a separate execution.
- Real local Uvicorn HTTP server: `/api/status`, `/api/compile`, and `/api/export` for SVG, PNG, PDF returned HTTP 200 and valid signatures. JavaScript syntax check and Python module compilation passed. The aggregate new test suite did not complete within the command limit; not every HTTP route or browser interaction was verified end-to-end.
- No Flex/Bison toolchain was installed; package installation was blocked by DNS/network restrictions. The extended grammar is provided but unverified. The portable C frontend is the tested default.
- No live OpenAI calls: API credentials and external network access were unavailable. The text and vision request schema follows the documented Responses API. The default model is configurable.
- No claim of pixel-exact reconstruction, full SVG renderer parity, or production security. The project remains a local prototype.
