"""Student skills map. Links suggest practice and impose no prerequisites."""
from pathlib import Path
import tkinter as tk
from tkinter import ttk

SKILLS = {
    "donut": ("Donut badge", tuple(
        (f"donut-{gear}-{direction}", f"Gear {gear} · {direction.upper()}")
        for gear in (1, 2, 3) for direction in ("cw", "ccw")
    )),
    "figure8": ("Figure eight", (("figure-eight-1", "Linked both loops"),)),
}
RELATED = (("donut", "figure8"),)


class SkillsTree:
    def __init__(self, root, profile):
        self.root = root
        self.folder = Path(profile) / "telemetry"
        root.title("Drift School — Skills Tree")
        root.geometry("900x560")
        root.minsize(750, 520)
        header = ttk.Frame(root, padding=14)
        header.pack(fill="x")
        ttk.Label(header, text="Skills Tree", font=("Segoe UI", 22, "bold")).pack(anchor="w")
        ttk.Label(header, text="Pick any skill. The links show what you can practice next.").pack(anchor="w")
        self.canvas = tk.Canvas(root, bg="#151b1e", highlightthickness=0)
        self.canvas.pack(fill="both", expand=True)
        self.canvas.bind("<Configure>", lambda event: self.draw())
        ttk.Button(root, text="Refresh progress", command=self.draw).pack(pady=8)
        root.bind("<FocusIn>", lambda event: self.draw())

    def passed(self, key):
        return (self.folder / f"coach-{key}-passed.csv").is_file()

    def draw(self):
        c = self.canvas
        c.delete("all")
        width = c.winfo_width()
        if width < 700:
            return
        left, right = width*.30, width*.76
        centers = {"donut": (left, 71), "figure8": (right, 71)}
        for first, second in RELATED:
            x1, y1 = centers[first]
            x2, y2 = centers[second]
            c.create_line(x1+119, y1, x2-104, y2, fill="#78938c", width=2, dash=(5, 4))
        for key, (title, checks) in SKILLS.items():
            cx, cy = centers[key]
            count = sum(self.passed(check) for check, _ in checks)
            earned = count == len(checks)
            half = 116 if key == "donut" else 103
            c.create_rectangle(cx-half, cy-35, cx+half, cy+35, fill="#263533",
                               outline="#7fe5b8" if earned else "#536866", width=2)
            c.create_text(cx, cy-9, text=title, fill="#f3f6f4", font=("Segoe UI", 15, "bold"))
            c.create_text(cx, cy+16, text=("✓  Badge earned" if earned and key=="donut" else
                                           "✓  Passed" if earned else f"{count} of {len(checks)} checked"),
                          fill="#a3eac5" if earned else "#c2d1cd", font=("Segoe UI", 11))
            for i, (check, caption) in enumerate(checks):
                xx = cx + ((i % 2)*2-1)*59 if key == "donut" else cx
                yy = 166 + (i//2)*61
                c.create_line(cx, cy+35, cx, 126, xx, 126, xx, yy-18, fill="#465f59", width=1)
                ok = self.passed(check)
                c.create_rectangle(xx-54 if key=="donut" else xx-96, yy-18,
                                   xx+54 if key=="donut" else xx+96, yy+18,
                                   fill="#20332b" if ok else "#222b2e", outline="#58746a")
                c.create_text(xx, yy, text=("✓  " if ok else "○  ")+caption,
                              fill="#a3eac5" if ok else "#ecf1ef", font=("Segoe UI", 10))
        c.create_text(right, 227, width=205, text="Use your donut catch to settle the car into the second loop.",
                      fill="#b5c8c0", font=("Segoe UI", 11), justify="center")
