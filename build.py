"""Refresh the C++ engine embedded in the single, offline index.html."""
from base64 import b64encode
from pathlib import Path
from tempfile import TemporaryDirectory
import os
import re
import shutil
import subprocess

os.chdir(Path(__file__).resolve().parent)
page = Path("index.html")
html = page.read_text(encoding="utf-8")
pattern = r"atob\('([A-Za-z0-9+/=]+)'\)"
if len(re.findall(pattern, html)) != 1:
    raise SystemExit("Expected exactly one embedded engine in index.html")

zig = os.environ.get("ZIG") or shutil.which("zig")
compiler = [zig, "c++", "-target", "wasm32-freestanding"] if zig else ["clang++", "--target=wasm32"]
with TemporaryDirectory() as folder:
    wasm = Path(folder) / "engine.wasm"
    subprocess.run(compiler + [
        "-std=c++17", "-Oz", "-ffreestanding", "-fno-exceptions", "-fno-rtti",
        "-fno-stack-protector", "-nostdlib", "-mbulk-memory", "-Wl,--no-entry",
        "-Wl,--export=command", "-Wl,--export=readState", "-Wl,--strip-all",
        "engine.cpp", "-o", str(wasm)
    ], check=True)
    encoded = b64encode(wasm.read_bytes()).decode("ascii")

page.write_text(re.sub(pattern, f"atob('{encoded}')", html), encoding="utf-8")
print("Updated index.html. Open it in a browser.")
