"""Prepare the V30 graphics defaults and stage the practice-only Windows data."""
from pathlib import Path
import re
import shutil
import sys
import xml.etree.ElementTree as ET

HUD_NAME = "drift-school-v302-hud.xml"
HIDDEN_WIDGETS = {"boardWidget", "racelapsWidget", "laptimeWidget", "deltaWidget", "tiresWidget"}
ZEE = "sc-kanagawa-z35gts"
OLSEN = "Summer-Olsen"


def prepare_graphics(root):
    graphics = root / "src/modules/graphic"
    config_refs = 0
    for path in (graphics / "osggraph").rglob("*.cpp"):
        source = path.read_text(encoding="utf-8", errors="surrogateescape")
        updated, count = re.subn(r"osghudconfig\.xml", HUD_NAME, source)
        if count:
            path.write_text(updated, encoding="utf-8", errors="surrogateescape")
            config_refs += count
    if not config_refs:
        raise RuntimeError("Could not locate the OSG HUD configuration")
    path = graphics / "ssggraph/grboard.cpp"
    source = path.read_text(encoding="utf-8", errors="surrogateescape")
    for function in ("grDispCarBoard", "grDispLeaderBoard", "grDispLeaderBoardScroll"):
        source, count = re.subn(
            rf"(cGrBoard::{function}\s*\([^)]*\)\s*\{{)",
            r"\1\n    return; // Drift School keeps lap timing off the driving display.",
            source, count=1)
        if count != 1 and function == "grDispCarBoard":
            raise RuntimeError(f"Could not locate {function}")
    source, debug_count = re.subn(
        r"(cGrBoard::grDispDebug\s*\([^)]*\)\s*\{)",
        r"\1\n    if (!GfSchoolAssistDisabled(1u<<12)) return;",
        source, count=1)
    if debug_count != 1:
        raise RuntimeError("Could not locate the legacy debug HUD")
    source = "#include <tgf.hpp>\n" + source
    banner = '"Waiting for valid lap"'
    if banner not in source:
        raise RuntimeError("Could not find the SSG valid-lap banner")
    banner_offset = source.index(banner)
    functions = list(re.finditer(r"cGrBoard::(\w+)\s*\([^)]*\)\s*\{", source[:banner_offset]))
    if not functions:
        raise RuntimeError("Could not locate the legacy lap-delta drawing function")
    function = functions[-1]
    if not any(topic in function[1].lower() for topic in ("lap", "delta")):
        raise RuntimeError(f"Unexpected lap-delta drawing function: {function[1]}")
    index = function.end()
    source = source[:index] + "\n    return; // Lap timing remains internal.\n" + source[index:]
    print(f"Disabled legacy lap-delta display: {function[1]}")
    path.write_text(source, encoding="utf-8", errors="surrogateescape")


def stage(package, upstream, olsen_archive):
    data = package / "share/games/speed-dreams-2"
    cars = data / "cars/models"
    tracks = data / "tracks"
    shutil.copytree(upstream / "speed-dreams-data/data/cars/models" / ZEE,
                    cars / ZEE, dirs_exist_ok=True)

    # The official archive may wrap the track in an extra directory.
    tracks_found = list(olsen_archive.rglob(f"{OLSEN}.xml"))
    if len(tracks_found) != 1:
        raise RuntimeError("Summer Olsen archive must contain one track descriptor")
    shutil.copytree(tracks_found[0].parent, tracks / "road" / OLSEN, dirs_exist_ok=True)

    for model in cars.iterdir():
        if model.is_dir() and model.name != ZEE:
            shutil.rmtree(model)
    keep_tracks = {("circuit", "school-skidpad"), ("road", OLSEN)}
    for category in tracks.iterdir():
        if not category.is_dir():
            continue
        for track in category.iterdir():
            if track.is_dir() and (category.name, track.name) not in keep_tracks:
                shutil.rmtree(track)

    hud = ET.parse(data / "config/osghudconfig.xml")
    widgets = hud.getroot().find("./section[@name='widgets']")
    for widget in HIDDEN_WIDGETS:
        enabled = widgets.find(f"./section[@name='{widget}']/attnum[@name='enabled']")
        if enabled is None:
            raise RuntimeError(f"Missing HUD widget {widget}")
        enabled.set("val", "0")
    hud.write(data / "config" / HUD_NAME, encoding="utf-8", xml_declaration=True)

    required = [cars / ZEE / f"{ZEE}.xml",
                tracks / "road" / OLSEN / f"{OLSEN}.xml",
                tracks / "circuit/school-skidpad/school-skidpad.ac"]
    for path in required:
        if not path.is_file():
            raise RuntimeError(f"Missing staged asset: {path}")


if __name__ == "__main__":
    if sys.argv[1] == "graphics":
        prepare_graphics(Path(sys.argv[2]))
    elif sys.argv[1] == "stage":
        stage(*(Path(arg) for arg in sys.argv[2:]))
