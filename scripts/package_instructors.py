"""Unpack only reviewed replays. Never search a player profile for demos."""
import gzip
import sys
from pathlib import Path

source = Path(__file__).resolve().parents[1] / "drift-school" / "instructor"
target = Path(sys.argv[1])
target.mkdir(parents=True, exist_ok=True)
for station, count in (("donut", 1452), ("figure-eight", 2236), ("corner-left", 634), ("intro", 626), ("manji", 1462)):
    data = gzip.decompress((source / (station + ".csv.gz")).read_bytes())
    lines = data.splitlines()
    if (len(lines) != count + 2 or b"layout=fork-1;" not in lines[0]
            or any(len(row.split(b",")) != 71 for row in lines[2:])):
        raise ValueError(f"Unexpected instructor data for {station}")
    (target / (station + ".csv")).write_bytes(data)
