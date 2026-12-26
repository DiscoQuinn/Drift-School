# Publishing a Windows test

The [permanent download page](https://github.com/DiscoQuinn/Drift-School/releases/latest) points to the newest verified Windows test. The [latest source tag](https://github.com/DiscoQuinn/Drift-School/tree/latest) follows its build commit. Each versioned tag and ZIP stays available. Latest identifies a download for testing and does not imply instructor approval.

1. Start from the verified development branch, update the version, and include the new test branch in the Windows build workflow. Use test/vNUMBER-description. Keep the workflow name Windows build and its current file path.
2. Build from the project repository via push or manual dispatch. The build checks the native helpers, Workshop and launcher, then uploads a versioned ZIP and checksum as a prerelease.
3. After success the default branch runs [Latest Windows download](.github/workflows/latest-windows.yml). It reads only repository metadata and release assets. It checks the build origin, version, tag commit, ZIP and checksum, and rejects an older candidate. It marks the release as Latest and updates the moving Git tag. Unversioned legacy packages are excluded.
4. Verify both links, record the versioned URL, source SHA, ZIP digest and test limitations in the development branch handoff. Keep the main landing page links version independent.

If promotion fails, check the Actions log. Correct the cause and dispatch Latest Windows download on main with the numeric Actions run ID of the original successful build. Verify that the release and Git tag agree. The two updates are separate operations. No fresh compilation is required to retry promotion.

## Keep the guides in sync

Before pushing the next build, update the player guide, changelog, launcher version, workflow branch and project state on the development branch. Run `python scripts/check_handbook.py` there. The source snapshot can identify the previous verified build while the new test is pending.

After promotion, record the exact asset, version tag, digest and source commit on the development branch. Repeat the check. Update [GUIDES.md](GUIDES.md) on main to point to that branch and verify the links. Use a documentation-only commit with [skip ci] for the handoff. Keep the permanent download and build source links on the home page. Never retag a binary to include later documentation.
