# Build history

## Windows attempt 1

Run 40611968607 passed checkout, source/assets preparation and dependency configuration. It failed while building dependencies, before compiling the modified game.

Confirmed download failures:
- zlib 1.3.1 at its old root URL: HTTP 404.
- PLIB v1.8.5-sd3 archive: HTTP 429.

Fixes:
- Use zlib's official fossils archive, retaining the original expected SHA-256. The archive was downloaded and its hash checked locally.
- Fetch PLIB from its tagged Git repository, require commit ef2f193d0bfd8cef08250f39f9338f3f55a84e1e, then generate a local archive and pass its checksum to CMake. This preparation script passed a local execution test.
- Cache dependency build/install directories after a successful run. This has not yet been proven on Windows.

Windows build is still unverified; these fixes address the observed download failures only.

## Windows attempt 2

Run 40612959944 failed in dependency compilation. The Node 20 deprecation notice was a warning, not the fatal error.

- PLIB: CMake interpreted file:///D:/... as /D:/..., so it could not find the verified local archive. Use a plain forward-slash Windows path instead.
- OpenSceneGraph: optional OSGA archive plugin failed on removed MSVC _FPOSOFF. No .osga assets occur in the pinned base data. Disable that archive plugin; retain AC/ACC model loading and the graphics engine.

Further workflow improvements: Node 24-compatible action releases; build PLIB before the long graphics step; enable MSVC /MP4 for OSG; restore/save partial dependency progress with unique cache keys even after build failure.

Verified locally: dependency preparation script, workflow YAML, Windows-path formatting and step-order/cache conditions. Complete Windows execution remains unverified.
