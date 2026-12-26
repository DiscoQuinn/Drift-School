# Reconstructing V44 on Windows

[Handbook](README.md) · [Windows workflow](.github/workflows/windows-build.yml) · [Successful run](https://github.com/DiscoQuinn/Drift-School/actions/runs/52025194132)

For driving, use the [packaged ZIP](https://github.com/DiscoQuinn/Drift-School/releases/tag/windows-test-52025194132-1). The GitHub source archive contains a set of overrides and tools. Building the full game requires additional downloads. Record the release commit, upstream revision and dependency versions before troubleshooting.

| Reference | Value |
|---|---|
| School revision used for V44 | `12eb6bbf42b24b60361156e36be8286eb0ec2973` |
| Upstream Speed Dreams 2.4.2 | `664cbcb196cbacbdf96dbc38d9ce2029e47587aa` |
| ZIP bytes | 179,168,360 |
| ZIP SHA-256 | `28ab3c85e28460a3a1c2ae88bb82ed914d3ebef5d6ad38263dbf0566a1d295bf` |

To verify a downloaded archive in PowerShell, run `Get-FileHash .\Drift-School-V44-Windows.zip -Algorithm SHA256` beside the ZIP. A fresh compilation can produce a different binary hash.

## Pick a starting point

Use a clean Windows x64 work directory. The reference job runs Windows Server 2022, Visual Studio 2022 C++ tools and Windows SDK, PowerShell, Git, CMake 3.31.6, Python, Node.js and the .NET Framework 4.x compiler. Workshop packaging uses Python 3.12, PyInstaller 6.16.0, NumPy 2.2.6 and Pillow 11.3.0. Use the actual workflow at the selected commit for changes in tooling.

```powershell
git clone https://github.com/DiscoQuinn/Drift-School.git DriftSchool
Set-Location DriftSchool
git checkout --detach 12eb6bbf42b24b60361156e36be8286eb0ec2973
$env:GITHUB_WORKSPACE = (Get-Location).Path
```

That checkout reproduces the release source. Use `git switch test/v44-school` in a clone with that remote branch to read the verified release details and updated guides. Create your own work branch before editing.

## Short path · launcher only

Use a **disposable extracted V44 copy** for assets. Keep the working game closed. From the repository root, adjust the first line to an existing extracted folder. The output below has its own filename and the self-test uses temporary preferences.

```powershell
$stage = (Resolve-Path ..\Drift-School-V44-Windows).Path
$compiler = "$env:WINDIR\Microsoft.NET\Framework64\v4.0.30319\csc.exe"
$sources = (Get-ChildItem drift-school/launcher/*.cs).FullName
$exe = Join-Path $stage 'Drift-School-check.exe'
& $compiler /nologo /target:winexe /platform:x64 "/out:$exe" @sources
if ($LASTEXITCODE) { throw 'Compilation failed' }
$result = Start-Process -FilePath $exe -ArgumentList '--self-test' -WindowStyle Hidden -Wait -PassThru
if ($result.ExitCode) { throw "Self-test failed with exit code $($result.ExitCode)" }
```

Keep `bin/SDL2.dll`, `Handbook/` and `share/games/speed-dreams-2/config/` beside the test executable in their original layout. For a failure check `launcher-error.txt` and the numbered returns in [LauncherTests.cs](drift-school/launcher/LauncherTests.cs). This test does not drive a vehicle.

## Full build · follow the named workflow steps in order

[Open the exact V44 recipe](https://github.com/DiscoQuinn/Drift-School/blob/12eb6bbf42b24b60361156e36be8286eb0ec2973/.github/workflows/windows-build.yml). The numbered steps below explain the dependencies between its PowerShell blocks. Use a fresh workspace and isolated build directories. The workflow uses fixed paths on drive C. Check that they are available before reusing them.

1. **Obtain pinned upstream source and assets.** Fetch the upstream Git checkout and recursive submodules. Run `scripts/apply_overlay.py` once against that clean checkout. It copies overrides, builds the pad and starts, and writes `school_version.h` and `version.txt` from the launcher version. Run the UI, camera, graphics and ZEE preparation steps in the listed order. Keep the icon copy and archive hash checks. For a local build set `$env:SCHOOL_VERSION = (Get-Content upstream/drift-school/version.txt -Raw).Trim()` in the same shell in place of the Actions environment-file line.
2. **Prepare dependency sources.** [prepare_dependencies.py](scripts/prepare_dependencies.py) repairs dependency retrieval. Configure the upstream third-party project with the workflow flags. Build the PLIB target first, then the remaining libraries into `C:/sd-libs`. Cache steps are specific to Actions.
3. **Check steering and motion helpers.** Run the commands below. The standalone tests generate a version header in their own build directory. They compile against the overrides, independently of the generated game checkout.
4. **Prepare Windows game compilation.** Apply the resource and FreeSOLID adjustments and pinned OpenGL header downloads. Configure with the same architecture and dependency prefix. Build Release and install to `package/`. Skipping installation leaves the game without its expected runtime layout.
5. **Build and stage game.** Fetch and verify Summer Olsen, stage assets, paint guides and set defaults. Preserve the LF-only `user-files` list. Check camera head list 1, sequential shifting, required DLLs and both asphalt assignments. A successful mesh check does not verify the appearance on a monitor.
6. **Build native Car Workshop executable.** Install the pinned packages, run the replay tests, include `schema.json` in the PyInstaller bundle and run the packaged self-test against the staged car XML. Copy the checked executable into `package/bin/`.
7. **Build and check the student launcher.** Compile all launcher sources together, copy the complete handbook, generate artwork and run the launcher self-test. Confirm 23 spreads and all four expected menu graphics.
8. **Stop before publishing for a local build.** Launch `package/Drift-School.exe` from an isolated Windows account. For a complete archive include the top-level CMD shortcut shown in the publishing step. Running the release workflow on a configured push branch can create a public prerelease. A local build needs no release token.

### Helper test commands

These require the C++ toolchain and Zlib. The full dependency build above places Zlib under `C:/sd-libs`. For a standalone check, point `CMAKE_PREFIX_PATH` to an equivalent installation.

```powershell
cmake -S drift-school/tests -B C:/sd-helper-tests -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH=C:/sd-libs
if ($LASTEXITCODE) { throw 'Helper configuration failed' }
cmake --build C:/sd-helper-tests --config Release --parallel 4
if ($LASTEXITCODE) { throw 'Helper compilation failed' }
ctest --test-dir C:/sd-helper-tests -C Release --output-on-failure
if ($LASTEXITCODE) { throw 'Helper checks failed' }
```

The [V44 job](https://github.com/DiscoQuinn/Drift-School/actions/runs/52025194132) passed 17 native checks, four replay tests, the Workshop self-test and the launcher self-test. The [validation checklist](KNOWN_ISSUES.md) covers the remaining human checks.

## Documentation check

The development branch adds `python scripts/check_handbook.py` after the V44 build. Run it from the repository root. Future branch builds using this workflow run it immediately after checkout. It checks the version handoff and local links. The original V44 build predates this step.

## If reconstruction stops

| Symptom | Check first |
|---|---|
| Patch anchor missing | Compare upstream SHA and submodule revisions. Do not apply the overlay twice. |
| Header missing in one test target | Determine whether the compiler is using the helper build directory or upstream. Inspect [test CMake](drift-school/tests/CMakeLists.txt). |
| Missing model or checksum mismatch | Check the URL and digest in the pinned workflow. Investigate the source before changing a digest. |
| Game starts with unexpected options | Compare the shared player profile to staged defaults using an isolated account. |
| Future host cannot fetch a dependency | Record the original identifier and exact failing step. Recover the pinned dependency from an authorized archive and document any substitution. |

Preserve the release ZIP, checksum, matching school source, upstream commit and submodule IDs, dependency archives where permitted, notices and build logs. An offline handbook in the finished package does not make the entire source build offline.
