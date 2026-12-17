# Ambient Lights Simulator

Open `led-strip-preview.html` in a current desktop browser. Click a light mode to send it to the virtual strip. Use the speed selector or **Step 20 ms** to inspect a transition. Select **Christmas** again to switch between Chase and Blink.

The preview uses the same C++ mode handlers, animation engine, LED count, and brightness math as the NodeMCU firmware. It supplies a browser clock, repeatable random patterns, and a virtual LED driver. Browser playback does not connect to Alexa, access the local network, or upload firmware.

## Rebuild after changing an animation

Run `python simulator/build.py` from the project directory with Python and either Zig or uv installed. With uv, the first build downloads Zig. The build updates the repo's `led-strip-preview.html`, which embeds the compiled animations so it opens without a compiler or local server. Regenerate it when changing the firmware's animation code.
