"""Read the same four skills and score file as the in-game menu."""
from pathlib import Path
import tkinter as tk
from tkinter import ttk
from xml.etree import ElementTree as ET

GROUPS = {
    "Donuts": [f"donut-{gear}-{side}" for gear in range(1,4) for side in ("cw","ccw")],
    "Figure 8s": [f"figure-eight-{gear}" for gear in range(1,4)],
    "Full Corner": [f"corner-{gear}-{side}" for gear in range(1,4) for side in ("left","right")],
    "Manji": ["manji"],
}


class SkillsTree:
    def __init__(self, root, profile):
        self.path = Path(profile) / "config" / "school-scores.xml"
        root.title("Drift School — Skills Tree")
        self.view = ttk.Treeview(root, columns=("earned", "streak"), height=21)
        for col, label in (("#0", "Skill and variation"), ("earned", "Achievement"), ("streak", "Current streak")):
            self.view.heading(col, text=label)
        self.view.pack(fill="both", expand=True)
        ttk.Button(root, text="Refresh progress", command=self.draw).pack(pady=8)
        root.bind("<FocusIn>", lambda event: self.draw() if event.widget is root else None)
        self.draw()

    def draw(self):
        self.view.delete(*self.view.get_children())
        try:
            scores = {s.get("name"): {v.get("name"): int(float(v.get("val", "0")))
                      for v in s.findall("attnum")} for s in ET.parse(self.path).findall("section")}
        except FileNotFoundError:
            scores = {}
        except (OSError, ValueError, ET.ParseError):
            self.view.insert("", "end", text="Unable to read scores")
            return
        for name, keys in GROUPS.items():
            parent = self.view.insert("", "end", text=name, open=True)
            for key in keys:
                saved = scores.get(key, {})
                label = "Gold" if saved.get("gold") else "Silver" if saved.get("silver") else "—"
                self.view.insert(parent, "end", text=key.replace("-", " ").title(),
                                 values=(label, str(saved.get("streak", 0)) + "/5"))
