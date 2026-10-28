# Windows attempt 3

Run 40620690547 failed during the early PLIB check, before the long graphics build. Source fetch and compilation succeeded. PLIB generated plibul.dll without an import .lib, so downstream links failed with LNK1181 for Release/plibul.lib. The pinned PLIB source has no Windows DLL export annotations.

Fix: append BUILD_SHARED_LIBS=OFF to PLIB's ExternalProject CMake arguments only. Other dependencies keep their previous configuration.

Local checks: preparation script passed; PLIB's plibul target configured and compiled as a static library on Linux. Windows result remains unverified.

The failure cache step succeeded. This script change creates a new dependency-cache family so that incompatible shared/static build state is not reused.
