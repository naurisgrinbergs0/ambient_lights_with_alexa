"""Compile the firmware's animation code into a standalone browser preview."""

import base64
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys


simulator = Path(__file__).resolve().parent
project = simulator.parent
build_dir = project / ".pio" / "simulator"
animo = project / "lib" / "Animo" / "src"
exports = (
    "reset_preview", "advance_preview", "trigger_mode", "strip_pixels",
    "led_count", "strip_brightness", "active_mode",
)


def build():
    platform_config = (project / "platformio.ini").read_text(encoding="utf-8")
    led_count = re.search(r"^\s*-D\s+NUM_LEDS=(\d+)\s*$", platform_config, re.MULTILINE)
    if led_count is None:
        raise SystemExit("Set NUM_LEDS in platformio.ini before building the preview.")

    env = os.environ.copy()
    build_dir.mkdir(parents=True, exist_ok=True)
    env.setdefault("ZIG_GLOBAL_CACHE_DIR", str(build_dir / "zig-cache"))
    env.setdefault("ZIG_LOCAL_CACHE_DIR", str(build_dir / "zig-local"))
    env.setdefault("UV_CACHE_DIR", str(project / ".pio" / "uv-cache"))
    env.setdefault("UV_TOOL_DIR", str(project / ".pio" / "uv-tools"))

    if shutil.which("zig"):
        compiler = ["zig"]
    elif shutil.which("uvx"):
        compiler = ["uvx", "--python", sys.executable, "--from", "ziglang==0.15.2", "python-zig"]
    else:
        raise SystemExit("Install Zig or uv before rebuilding the preview.")

    wasm = build_dir / "animations.wasm"
    subprocess.run([
        *compiler, "c++", "--target=wasm32-wasi", "-mexec-model=reactor",
        "-std=c++17", "-Oz", "-fno-exceptions", "-fno-rtti",
        f"-DNUM_LEDS={led_count[1]}",
        "-I", str(simulator / "shim"),
        "-I", str(project / "src"),
        "-I", str(animo),
        *(f"-Wl,--export={symbol}" for symbol in exports),
        str(simulator / "bridge.cpp"),
        *(str(path) for path in sorted(animo.rglob("*.cpp"))),
        "-o", str(wasm),
    ], cwd=build_dir, env=env, check=True)

    template = (simulator / "preview.html.in").read_text(encoding="utf-8")
    embedded_wasm = base64.b64encode(wasm.read_bytes()).decode("ascii")
    output = simulator / "led-strip-preview.html"
    output.write_text(template.replace("{{ANIMATIONS_WASM}}", embedded_wasm), encoding="utf-8")
    print(output)


if __name__ == "__main__":
    build()
