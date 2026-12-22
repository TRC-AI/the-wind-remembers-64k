# The Wind Remembers – 64k intro remix

A remix of **GPT-6.3 Astra's** 64k intro from [TheMorpheus407's MorphDemo benchmark](https://github.com/TheMorpheus407/morphdemo-benchmark). The original run is in [`../GPT-6.3-Astra`](../GPT-6.3-Astra), untouched.

<p>
  <a href="https://youtu.be/8GYIjGL8kDo">
    <img src="https://img.youtube.com/vi/8GYIjGL8kDo/hqdefault.jpg" alt="Watch the demo on YouTube" width="560">
  </a>
  <br>
  ▶️ <b><a href="https://youtu.be/8GYIjGL8kDo">Watch the video on YouTube</a></b>: the full demo, how it was made and a before/after comparison with the original.
</p>

`morphdemo-64k` is still **exactly 65,536 bytes** (59,720 bytes used, 5,816 spare). Everything you see and hear is computed in real time from that one file: GLSL shaders, brush-stroke geometry and a synthesized score. There are no video, image or audio files.

This is **not a benchmark entry**. The original was made by the model in a single run. This version was then developed over nine review rounds. In each round I reviewed the new build side by side with the previous one in a comparison player and wrote notes on what should change, and Claude (Anthropic) implemented them.

## What's new compared to the original

- **A year by the lake** (seconds 30–45, the intro grows from 60 to 75 s): autumn with falling leaves and wild geese; a frozen winter with a skater drawing curves on the ice, a fox pouncing into the snow, robins on a snowy bough, crows and gusts of snow; a spring thaw where lotus flowers regrow and koi return from all sides.
- **A score that carries through the seasons**, with the same flute and groove from autumn into winter and a soft swell back into the night.
- **A new finale:** the crane stays in the foreground as the paper sweeps over the landscape, circles, lands on the **R** of MORPH, folds its wings and preens.
- **More detail throughout**, for example a heron, bamboo, incense on the island, sky lanterns that drift away into the night, and many smaller fixes.

## Build and run (Linux)

```sh
make                                   # reference machine (NixOS)
make LIBDIR=/lib/x86_64-linux-gnu      # e.g. Debian/Ubuntu
./morphdemo-64k                        # real time, 60 fps, Esc quits
tools/render-linux.sh video.mp4        # offline video, 60 fps, stereo (needs ffmpeg)
```

## Render on macOS

`macos/` contains a native port: an OpenGL 4.1 core player and an AVFoundation writer for H.264 with stereo AAC.

```sh
xcode-select --install                 # once: clang, python3, swift
chmod +x macos/*.sh tools/*.sh
macos/render-mac.sh                    # -> videos/aktuell.mp4 (1920x1080, 60 fps)
macos/render-mac.sh ../GPT-6.3-Astra videos/original.mp4   # the original, for comparison
```

Two more helper scripts are included (they need `brew install ffmpeg`):

- `macos/youtube-video.sh` builds a full video: an intro card, the demo, credits, a card about how this version came about, a before/after comparison (the original pauses while the remix shows its year) and a summary.
- `macos/thumbnail.sh` builds three 1280×720 thumbnails from frames of the video.

## Credits

- Original intro: **GPT-6.3 Astra**, MorphDemo benchmark run
- Benchmark and idea: **TheMorpheus407**
- Review and direction of the remix: **TRC-AI**
- Implementation of the remix: **Claude** (Anthropic)
