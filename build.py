"""Build the offline GUI with Python 3 and Zig 0.13 (or Clang with wasm-ld)."""
from pathlib import Path
from base64 import b64encode
import os, shutil, subprocess

os.chdir(Path(__file__).resolve().parent)
zig = os.environ.get("ZIG") or shutil.which("zig")
compiler = [zig, "c++", "-target", "wasm32-freestanding"] if zig else ["clang++", "--target=wasm32"]
subprocess.run(compiler + [
    "-std=c++17", "-Oz", "-ffreestanding", "-fno-exceptions", "-fno-rtti",
    "-fno-stack-protector", "-nostdlib", "-mbulk-memory", "-Wl,--no-entry",
    "-Wl,--export=command", "-Wl,--export=readState", "-Wl,--strip-all",
    "engine.cpp", "-o", "engine.wasm"
], check=True)

encoded = b64encode(Path("engine.wasm").read_bytes()).decode("ascii")
bridge = """
const robotCore = new WebAssembly.Instance(new WebAssembly.Module(
    Uint8Array.from(atob('%s'), c => c.charCodeAt(0))
)).exports;
function command(op, arg = 0) { return robotCore.command(op, arg); }
function readState(key, index = 0) { return robotCore.readState(key, index); }
""" % encoded

template = Path("ui.html").read_text(encoding="utf-8")
if template.count("/*ENGINE*/") != 1:
    raise SystemExit("Expected one /*ENGINE*/ placeholder in ui.html")
Path("index.html").write_text(template.replace("/*ENGINE*/", bridge), encoding="utf-8")
print("Open index.html in a browser.")
