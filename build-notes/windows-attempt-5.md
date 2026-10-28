# Windows build attempt 5

Run 40621451226 passed the PLIB validation. The dependency build failed in OpenSceneGraph 3.6.5: Windows GL/gl.h reported undefined WINGDIAPI and cascading syntax errors. OpenThreads also warned that /EHsc was missing.

Cause: our -DCMAKE_CXX_FLAGS=/MP4 override replaced CMake's MSVC defaults, including Windows definitions and exception handling.

Fix: remove that override. Set CL=/MP4 only on the dependency-build step so MSVC adds parallel compilation without replacing CMake flags. A new dependency-cache family is selected because the preparation script changed; this avoids restoring the incorrect OSG configuration.

Validation: preparation script syntax and exact edit guards checked locally. Windows build and playable package remain unverified until the new workflow succeeds.
