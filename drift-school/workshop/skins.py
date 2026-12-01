"""ZEE livery management and textured AC3D preview."""
import math
import os
from pathlib import Path
import re
import tempfile
import tkinter as tk
from tkinter import filedialog, messagebox, simpledialog, ttk
import xml.etree.ElementTree as ET

import numpy as np
from PIL import Image, ImageTk

BUILTIN = {"", "drift-school", "green-spine", "pounder"}
AUXILIARY = {"int", "rpm", "speed", "shadow"}
NAME = re.compile(r"[a-z0-9]+(?:-[a-z0-9]+)*\Z")


def write_atomic(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as output:
        temp = Path(output.name)
    try:
        temp.write_bytes(data)
        os.replace(temp, path)
    finally:
        temp.unlink(missing_ok=True)


class Skins:
    def __init__(self, car, profile):
        self.car = Path(car)
        self.prefix = self.car.stem
        self.profile = Path(profile) / "config" / "drift-school-livery.xml"

    def path(self, key):
        if key and (not NAME.fullmatch(key) or key in AUXILIARY):
            raise ValueError("Use letters, numbers and dashes for a skin name.")
        return self.car.with_name(self.prefix + ("-" + key if key else "") + ".png")

    def list(self):
        keys = [""]
        for path in sorted(self.car.parent.glob(self.prefix + "-*.png")):
            key = path.stem[len(self.prefix)+1:]
            if NAME.fullmatch(key) and key not in AUXILIARY:
                keys.append(key)
        return keys

    def add(self, key, source):
        path = self.path(key)
        if key in BUILTIN or path.exists():
            raise ValueError("A built-in or installed skin already uses that name.")
        with Image.open(source) as image, Image.open(self.path("")) as stock:
            if image.format != "PNG" or image.size != stock.size:
                raise ValueError(f"Use a PNG matching the stock atlas ({stock.width} × {stock.height}).")
            image.load()
        write_atomic(path, Path(source).read_bytes())

    def remove(self, key):
        if key in BUILTIN:
            raise ValueError("Built-in skins are protected.")
        self.path(key).unlink()
        if self.active() == key:
            self.use("")

    def active(self):
        if not self.profile.exists():
            return ""
        app = ET.parse(self.profile).getroot().find("./section[@name='Appearance']")
        if app is None:
            return ""
        skin = app.find("./attstr[@name='workshop skin']")
        drift = app.find("./attnum[@name='drift school']")
        return skin.get("val", "") if skin is not None else (
            "drift-school" if drift is not None and drift.get("val") == "1" else "")

    def use(self, key):
        if not self.path(key).is_file():
            raise ValueError("The selected skin is missing.")
        root = ET.Element("params", name="Drift School Livery")
        app = ET.SubElement(root, "section", name="Appearance")
        ET.SubElement(app, "attnum", name="drift school", val=str(int(key == "drift-school")))
        if key and key != "drift-school":
            ET.SubElement(app, "attstr", name="workshop skin", val=key)
        write_atomic(self.profile, b'<?xml version="1.0" encoding="UTF-8"?>\n<!DOCTYPE params SYSTEM "params.dtd">\n' +
                     ET.tostring(root, encoding="utf-8"))


def mesh(path):
    """Read triangles and UVs from the shipped, uncompressed AC3D source."""
    lines = iter(path.read_text(encoding="latin-1").splitlines())
    groups = {}

    def obj(parent):
        origin = parent
        texture = None
        vertices = []
        for line in lines:
            parts = line.split()
            if not parts:
                continue
            key = parts[0]
            if key == "loc":
                origin = parent + np.array(parts[1:], dtype=float)
            elif key == "texture":
                texture = line.split('"')[1]
            elif key == "numvert":
                vertices = [np.array(next(lines).split()[:3], dtype=float) + origin
                            for _ in range(int(parts[1]))]
            elif key == "numsurf":
                triangles = groups.setdefault(texture, [])
                for _ in range(int(parts[1])):
                    flags = int(next(lines).split()[1], 16)
                    next(lines)  # Material index.
                    count = int(next(lines).split()[1])
                    refs = [next(lines).split() for _ in range(count)]
                    if flags & 15:
                        continue
                    for j in range(1, count - 1):
                        triangles.append([(vertices[int(ref[0])], tuple(map(float, ref[1:3])))
                                          for ref in (refs[0], refs[j], refs[j+1])])
            elif key == "kids":
                for _ in range(int(parts[1])):
                    if not next(lines).startswith("OBJECT "):
                        raise ValueError("Invalid AC3D child object.")
                    obj(origin)
                return

    for line in lines:
        if line.startswith("OBJECT "):
            obj(np.zeros(3))
            break
    if not any(groups.values()):
        raise ValueError("The installed car has no preview mesh.")
    return {key: (np.asarray([[v for v, _ in tri] for tri in tris]),
                  np.asarray([[uv for _, uv in tri] for tri in tris]))
            for key, tris in groups.items() if tris}


def render(groups, textures, yaw, pitch, width=640, height=420):
    """Orthographic, depth-tested texture rendering for the Workshop canvas."""
    cy, sy = math.cos(yaw), math.sin(yaw)
    cp, sp = math.cos(pitch), math.sin(pitch)
    camera = np.array([[cy, 0, sy], [-sy*sp, cp, cy*sp], [-sy*cp, -sp, cy*cp]])
    projected = {name: points @ camera.T for name, (points, _) in groups.items()}
    bounds = np.concatenate(list(projected.values())).reshape(-1, 3)
    lo, hi = bounds.min(0), bounds.max(0)
    scale = min(width * .87 / max(hi[0]-lo[0], .1), height * .82 / max(hi[1]-lo[1], .1))
    pixels = np.full((height, width, 3), (24, 28, 34), dtype=np.uint8)
    depth = np.full((height, width), np.inf, dtype=np.float32)
    for name, pts in projected.items():
        pts[:, :, :2] -= (lo[:2] + hi[:2]) * .5
        pts[:, :, :2] *= (scale, -scale)
        pts[:, :, :2] += (width/2, height/2)
        tex = textures.get(name)
        normals = np.cross(groups[name][0][:, 1] - groups[name][0][:, 0],
                           groups[name][0][:, 2] - groups[name][0][:, 0])
        lighting = .62 + .38 * np.abs(normals @ np.array([.33, .86, .39])) / np.maximum(
            np.linalg.norm(normals, axis=1), 1e-10)
        for tri, uv, light in zip(pts, groups[name][1], lighting):
            lo_xy = np.maximum(np.floor(tri[:, :2].min(0)).astype(int), 0)
            hi_xy = np.minimum(np.ceil(tri[:, :2].max(0)).astype(int) + 1, (width, height))
            x0, y0 = lo_xy
            x1, y1 = hi_xy
            if x0 >= x1 or y0 >= y1:
                continue
            a, b = tri[1] - tri[0], tri[2] - tri[0]
            det = a[0]*b[1] - a[1]*b[0]
            if abs(det) < 1e-8:
                continue
            y, x = np.ogrid[y0:y1, x0:x1]
            dx, dy = x+.5-tri[0,0], y+.5-tri[0,1]
            u = (dx*b[1] - dy*b[0]) / det
            v = (dy*a[0] - dx*a[1]) / det
            z = tri[0,2] + u*a[2] + v*b[2]
            tile = depth[y0:y1, x0:x1]
            mask = (u >= -1e-6) & (v >= -1e-6) & (u+v <= 1+1e-6) & (z < tile)
            if not mask.any():
                continue
            if tex is None:
                rgb = np.array([127, 131, 137])
            else:
                st = uv[0] + u[mask,None]*(uv[1]-uv[0]) + v[mask,None]*(uv[2]-uv[0])
                ix = np.minimum((st[:,0] % 1 * tex.shape[1]).astype(int), tex.shape[1]-1)
                iy = np.minimum(((1-st[:,1]) % 1 * tex.shape[0]).astype(int), tex.shape[0]-1)
                rgb = tex[iy, ix]
            tile[mask] = z[mask]
            pixels[y0:y1, x0:x1][mask] = rgb * light
    return Image.fromarray(pixels)


class SkinWindow:
    def __init__(self, parent, car, profile):
        self.store = Skins(car, profile)
        self.groups = mesh(self.store.car.with_name(self.store.prefix + "-src.ac"))
        self.textures = {}
        for name in self.groups:
            if name and name != self.store.path("").name:
                with Image.open(self.store.car.with_name(name)) as image:
                    self.textures[name] = np.asarray(image.convert("RGB"))
        self.root = tk.Toplevel(parent)
        self.root.resizable(False, False)
        self.root.title("Workshop — Skins")
        self.yaw, self.pitch = -.7, .27
        self.anchor = self.callback = None
        self.flat = tk.BooleanVar(self.root)
        self.status = tk.StringVar(self.root)
        bar = ttk.Frame(self.root, padding=8)
        bar.pack(fill="x")
        self.listbox = ttk.Combobox(bar, state="readonly", width=24)
        self.listbox.pack(side="left", padx=4)
        self.listbox.bind("<<ComboboxSelected>>", lambda event: self.safe(self.preview))
        for label, fn in (("Duplicate", self.duplicate), ("Import PNG", self.import_png),
                          ("Export PNG", self.export), ("Delete", self.delete),
                          ("Use in game", self.use)):
            ttk.Button(bar, text=label, command=lambda fn=fn: self.safe(fn)).pack(side="left", padx=3)
        ttk.Checkbutton(bar, text="Flat texture", variable=self.flat,
                        command=lambda: self.safe(self.preview)).pack(side="left", padx=5)
        self.canvas = tk.Canvas(self.root, width=640, height=420, background="#181c22", highlightthickness=0)
        self.canvas.pack(fill="both", expand=True)
        self.canvas.bind("<Button-1>", self.start_drag)
        self.canvas.bind("<B1-Motion>", self.drag)
        ttk.Label(self.root, textvariable=self.status, padding=8).pack(fill="x")
        self.refresh(self.store.active())

    def safe(self, fn):
        try:
            fn()
        except (ValueError, OSError, ET.ParseError) as exc:
            messagebox.showerror("Workshop Skins", str(exc), parent=self.root)

    def key(self):
        return self.keys[self.listbox.current()]

    def refresh(self, selected):
        self.keys = self.store.list()
        self.listbox.configure(values=["Stock Grey" if not key else key for key in self.keys])
        self.listbox.current(self.keys.index(selected) if selected in self.keys else 0)
        self.preview()

    def preview(self):
        with Image.open(self.store.path(self.key())) as image:
            self.atlas = image.convert("RGB")
        self.textures[self.store.path("").name] = np.asarray(self.atlas)
        self.render_preview()
        self.status.set("Active in game: " + (self.store.active() or "Stock Grey") +
                        "  •  Drag to rotate the body preview")

    def render_preview(self):
        self.callback = None
        if self.flat.get():
            image = self.atlas.copy()
            image.thumbnail((640, 420))
        else:
            image = render(self.groups, self.textures, self.yaw, self.pitch)
        self.photo = ImageTk.PhotoImage(image, master=self.root)
        self.canvas.delete("all")
        self.canvas.create_image(320, 210, image=self.photo)

    def start_drag(self, event):
        self.anchor = event.x, event.y

    def drag(self, event):
        if self.flat.get() or self.anchor is None:
            return
        x, y = self.anchor
        self.anchor = event.x, event.y
        self.yaw += (event.x-x) * .012
        self.pitch = max(-1.45, min(1.45, self.pitch + (event.y-y) * .012))
        if self.callback is None:
            self.callback = self.canvas.after(60, self.render_preview)

    def add(self, source):
        if not source:
            return
        name = simpledialog.askstring("Add skin", "Skin name", parent=self.root)
        if name is None:
            return
        key = re.sub(r"[^a-z0-9]+", "-", name.lower()).strip("-")
        self.store.add(key, source)
        self.refresh(key)

    def duplicate(self):
        self.add(self.store.path(self.key()))

    def import_png(self):
        self.add(filedialog.askopenfilename(parent=self.root, filetypes=[("PNG skin", "*.png")]))

    def export(self):
        src = self.store.path(self.key())
        path = filedialog.asksaveasfilename(parent=self.root, initialfile=src.name,
                                            defaultextension=".png", filetypes=[("PNG skin", "*.png")])
        if path:
            destination = Path(path)
            if destination.resolve().parent == src.parent.resolve():
                raise ValueError("Export to a folder outside the installed car; use Import to install a skin.")
            write_atomic(destination, src.read_bytes())

    def delete(self):
        key = self.key()
        if key in BUILTIN:
            raise ValueError("Built-in skins are protected.")
        if messagebox.askyesno("Delete skin", f"Delete {key} from the installed car?", parent=self.root):
            self.store.remove(key)
            self.refresh("")

    def use(self):
        self.store.use(self.key())
        self.status.set("Selected for your next drive: " + (self.key() or "Stock Grey"))


def self_test(car):
    car = Path(car)
    groups = mesh(car.with_name(car.stem + "-src.ac"))
    stock = car.with_suffix(".png")
    assert stock.name in groups, "The ZEE mesh must use the stock atlas"
    with Image.open(stock) as atlas:
        red = np.asarray(Image.new("RGB", atlas.size, (240, 25, 20)))
        blue = np.asarray(Image.new("RGB", atlas.size, (20, 25, 240)))
    first = np.asarray(render(groups, {stock.name: red}, -.7, .27, 220, 150))
    second = np.asarray(render(groups, {stock.name: blue}, -.7, .27, 220, 150))
    assert np.count_nonzero(first != second) > 500, "Changing skin must change the model rendering"
    with tempfile.TemporaryDirectory() as directory:
        folder = Path(directory)
        model = folder / car.name
        (folder / stock.name).write_bytes(stock.read_bytes())
        skins = Skins(model, folder)
        skins.add("test-skin", stock)
        assert skins.list() == ["", "test-skin"]
        skins.use("test-skin")
        assert skins.active() == "test-skin"
        skins.remove("test-skin")
        assert skins.list() == [""] and skins.active() == ""
