"""Calibrate ZEE against the 2003 Canadian 350Z Performance 6MT."""
from pathlib import Path
import sys
import xml.etree.ElementTree as ET


def set_number(section, name, value, unit=None):
    item = section.find(f"attnum[@name='{name}']")
    if item is None:
        item = ET.SubElement(section, "attnum", name=name)
    item.set("val", str(value))
    if unit is not None:
        item.set("unit", unit)


def prepare(path):
    parser = ET.XMLParser(target=ET.TreeBuilder(insert_comments=True))
    tree = ET.parse(path, parser=parser)
    root = tree.getroot()
    sections = {section.attrib["name"]: section for section in root.findall("section")}
    root.set("name", "ZEE")

    car = sections["Car"]
    # 1,416 kg without fuel + 76 L at an assumed 0.75 kg/L = 1,473 kg curb.
    for name, value in {
        "body length": 4.303, "overall length": 4.303,
        "body width": 1.816, "overall width": 1.816, "body height": 1.315,
        "mass": 1416, "front-rear weight repartition": 0.53,
        "fuel tank": 76, "initial fuel": 76, "fuel mass mult": 0.75,
    }.items():
        set_number(car, name, value)
    car.find("attnum[@name='initial fuel']").set("max", "76")
    # Retain the earlier inertia as an A/B reference pending a measured Z33 value.
    set_number(car, "yaw rotational inertia", 1136.868, "kg.m2")

    engine = sections["Engine"]
    set_number(engine, "inertia", 0.30, "kg.m2")
    set_number(engine, "capacity", 3.498)
    set_number(engine, "revs limiter", 6600)
    set_number(engine, "revs maxi", 6600)
    points = engine.find("section[@name='data points']")
    # Estimated full-load curve constrained by the published torque and power peaks.
    curve = [(0, 150), (500, 173), (1000, 200), (1500, 230),
             (2000, 255), (2500, 285), (3000, 315), (3500, 338),
             (4000, 356), (4500, 366), (4800, 371.5), (5000, 369),
             (5500, 356), (6000, 339), (6200, 329.6), (6600, 305)]
    for point in list(points):
        points.remove(point)
    for index, (rpm, torque) in enumerate(curve, 1):
        point = ET.SubElement(points, "section", name=str(index))
        set_number(point, "rpm", rpm, "rpm")
        set_number(point, "Tq", torque, "N.m")

    gears = sections["Gearbox"].find("section[@name='gears']")
    for gear, ratio in zip(("r", "1", "2", "3", "4", "5", "6"),
                           (-3.446, 3.794, 2.324, 1.624, 1.271, 1.0, 0.794)):
        set_number(gears.find(f"section[@name='{gear}']"), "ratio", ratio)
    # Keep the game's LSD implementation as the factory VLSD approximation.
    set_number(sections["Rear Differential"], "ratio", 3.538)

    front_axle = sections["Front Axle"]
    front_x = float(front_axle.find("attnum[@name='xpos']").get("val"))
    set_number(sections["Rear Axle"], "xpos", round(front_x - 2.649, 3))
    for axle, width, track, disc in (("Front", 225, 1.534, 295.91),
                                     ("Rear", 245, 1.544, 292.1)):
        for side, sign in (("Right", -1), ("Left", 1)):
            wheel = sections[f"{axle} {side} Wheel"]
            for name, value in {
                "ypos": sign * track / 2, "rim diameter": 18,
                "tire width": width, "tire height-width ratio": 0.45,
                "pressure": 35,
            }.items():
                set_number(wheel, name, value)
            set_number(sections[f"{axle} {side} Brake"], "disk diameter", disc)
    set_number(sections["Aerodynamics"], "Cx", 0.30)
    # Use the service-manual inner-wheel nominal limit. The game's
    # outer-wheel linkage and steering assist still need validation.
    set_number(sections["Steer"], "steer lock", 38.9167)
    tree.write(path, encoding="utf-8", xml_declaration=True)
    print("ZEE: 2003 Canadian 350Z Performance 6MT reference applied.")


if __name__ == "__main__":
    prepare(Path(sys.argv[1]))
