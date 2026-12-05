#pragma once
// Minimal hand-written GIF decoder: GIF87a/89a, LZW, interlacing, and the common disposal
// methods. Not a full spec implementation (disposal method 3 "restore to previous" is treated
// as "do not dispose" - rare in practice). Written without a compiler available to test it, so
// treat as a solid first draft rather than battle-tested code.
//
// Output is a sequence of full-canvas RGBA8 frames, each already composited and ready to hand
// to a texture, plus a per-frame delay in seconds.

#include <cstdint>
#include <string>
#include <vector>

namespace gifdec {

struct Frame {
    int width = 0;
    int height = 0;
    float delaySeconds = 0.1f;
    std::vector<uint8_t> rgba; // width * height * 4 bytes, row 0 = TOP of the image
};

// Reads and decodes the GIF at `path`. Returns false (with `frames` left empty) if the file
// can't be opened or doesn't look like a GIF. canvasWidth/canvasHeight are the logical screen
// size every frame is padded to.
bool DecodeFile(const std::string& path, std::vector<Frame>& frames, int& canvasWidth, int& canvasHeight);

} // namespace gifdec
