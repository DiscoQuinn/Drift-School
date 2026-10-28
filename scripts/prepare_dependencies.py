"""Repair obsolete upstream downloads while preserving pinned source versions."""
from pathlib import Path
import hashlib
import re
import subprocess
import time

root = Path(__file__).resolve().parents[1]
source = root / 'upstream' / 'packaging' / '3rdParty-devel'
definitions = source / 'thirdpartydefinitions.cmake'
plib = root / 'dependency-sources' / 'plib'
archive = root / 'dependency-sources' / 'plib-v1.8.5-sd3.tar.gz'
plib.parent.mkdir(parents=True, exist_ok=True)
expected = 'ef2f193d0bfd8cef08250f39f9338f3f55a84e1e'
if not (plib / '.git').exists():
    for attempt, delay in enumerate((0, 10, 30)):
        if delay:
            time.sleep(delay)
        result = subprocess.run(['git', 'clone', '--depth', '1', '--branch', 'v1.8.5-sd3',
            'https://forge.a-lec.org/speed-dreams/plib.git', str(plib)])
        if result.returncode == 0:
            break
        # Do not overwrite a partial repository or silently use unverified content.
        if plib.exists():
            raise RuntimeError('PLIB checkout failed; inspect partial checkout before retrying')
    else:
        raise RuntimeError('PLIB source fetch failed after bounded retries')
actual = subprocess.check_output(['git', '-C', str(plib), 'rev-parse', 'HEAD'], text=True).strip()
if actual != expected:
    raise RuntimeError(f'Unexpected PLIB commit: {actual}')
subprocess.run(['git', '-C', str(plib), 'archive', '--format=tar.gz',
    '--prefix=plib-v1.8.5-sd3/', '-o', str(archive), expected], check=True)
digest = hashlib.sha256(archive.read_bytes()).hexdigest()
text = definitions.read_text()
replacements = {
    'ZLIB_URL': 'https://zlib.net/fossils/${ZLIB_FILE}',
    'PLIB_URL': archive.resolve().as_posix(),
    'PLIB_HASH': 'SHA256=' + digest,
}
for name, value in replacements.items():
    pattern = rf'^set\({name} [^\n]*\)$'
    text, count = re.subn(pattern, f'set({name} {value})', text, flags=re.MULTILINE)
    if count != 1:
        raise RuntimeError(f'Expected exactly one active {name}, got {count}')
definitions.write_text(text)
print('zlib: official historical archive; original version and checksum retained.')
print(f'PLIB: Git checkout verified at {expected}; local archive SHA256={digest}.')

# OSGA is an optional archive container, not the AC/ACC model loader used here.
# OSG 3.6.5's OSGA code references _FPOSOFF, removed by modern MSVC.
cmake = source / 'CMakeLists.txt'
build_text = cmake.read_text()
needle = '-DBUILD_OSG_PLUGIN_OSGA=ON'
if build_text.count(needle) != 1:
    raise RuntimeError('Could not identify the OSGA plugin option')
build_text = build_text.replace(needle, '-DBUILD_OSG_PLUGIN_OSGA=OFF')
# Keep CMake's default Windows definitions and exception-handling flags.
# Parallel compilation is supplied through MSVC's CL environment instead.
# PLIB has no Windows symbol-export annotations. Its shared build creates DLLs
# without import libraries; build this legacy dependency statically instead.
plib_block = """ExternalProject_Add(${PLIB_PROJECT}
      URL ${PLIB_URL}
      URL_HASH  ${PLIB_HASH}
      CMAKE_ARGS ${EXTERNALS_CMAKE_ARGS}"""
if build_text.count(plib_block) != 1:
    raise RuntimeError('Could not identify PLIB CMake arguments')
build_text = build_text.replace(plib_block, plib_block + ' -DBUILD_SHARED_LIBS=OFF')
cmake.write_text(build_text)
print('OSGA archive plugin disabled; default compiler flags preserved.')

print('PLIB builds static libraries; remaining dependencies retain shared builds.')

# ENet's upstream Windows shared build does not export its API by default.
# Like PLIB, build a linkable static library instead of an exportless DLL.
enet_block = """ExternalProject_Add(${ENET_PROJECT}
      URL ${ENET_URL}
      URL_HASH ${ENET_HASH}
      CMAKE_ARGS ${EXTERNALS_CMAKE_ARGS}"""
if build_text.count(enet_block) != 1:
    raise RuntimeError('Could not identify ENet CMake arguments')
build_text = build_text.replace(enet_block, enet_block + ' -DBUILD_SHARED_LIBS=OFF')
cmake.write_text(build_text)
print('ENet builds a static library to ensure Windows linker availability.')

# minizip also lacks a Windows import library in its default shared build.
minizip_args = 'set(MINIZIP_ARGS ${EXTERNALS_CMAKE_ARGS}'
if build_text.count(minizip_args) != 1:
    raise RuntimeError('Could not identify minizip CMake arguments')
build_text = build_text.replace(minizip_args, minizip_args + ' -DBUILD_SHARED_LIBS=OFF')
cmake.write_text(build_text)
print('minizip builds statically to provide its Windows link library.')
