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
