from pathlib import Path
import shutil
root = Path(__file__).resolve().parents[1]
source = root / 'overrides'
target = root / 'upstream'
for item in source.rglob('*'):
    if item.is_file():
        dest = target / item.relative_to(source)
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(item, dest)
print('Applied Drift School source changes to pinned upstream.')
from create_skidpad import generate
generate(target)

from prepare_skill_starts import apply
apply(target)

# Share the launcher release label with telemetry and the package metadata.
import re
version_file = root / "drift-school/launcher/Version.cs"
version = re.search(r'BuildVersion = "(V[0-9]+)"', version_file.read_text()).group(1)
(target / "src/interfaces/school_version.h").write_text(
    f'#pragma once\n#define SCHOOL_BUILD_VERSION "{version}"\n', encoding="ascii")
(target / "drift-school/version.txt").write_text(version, encoding="ascii")
