# ImGui-XSDK UI migration

This document records the verified integration contract for the Xbox 360 UI migration.
It is based on `xenosworks/imgui-xenon`, branch `xenon`, and its
`docs/README-xsdk.md`, `backends/imgui_impl_xsdk.h`, and
`examples/example_xsdk`.

## Verified backend API

Include:

```cpp
#include "imgui.h"
#include "imgui_impl_xsdk.h"
```

The backend exports `ImGui_ImplXsdk_Init()`, `ImGui_ImplXsdk_Shutdown()`,
`ImGui_ImplXsdk_NewFrame(width, height)`,
`ImGui_ImplXsdk_RenderDrawData(ImGui::GetDrawData())`, and
`ImGui_ImplXsdk_ProcessGamepad(const INPUT_GAMEPAD*)`.

Initialize after `xsdk_gpu_open()`; shut down before `xsdk_gpu_close()`.
A frame calls `ImGui_ImplXsdk_ProcessGamepad()` (when the title reads input
itself), `ImGui_ImplXsdk_NewFrame(width, height)`, `ImGui::NewFrame()`,
the UI, `ImGui::Render()`, then inside the XSDK present cycle:
`xsdk_present_begin()`, `xsdk_gpu_set_target()`,
`ImGui_ImplXsdk_RenderDrawData()`, `xsdk_gpu_resolve()`, and
`xsdk_present_end()`.

Enable `ImGuiConfigFlags_NavEnableGamepad`. The backend maps controller 1
for navigation. Writable text fields open XAM's native on-screen keyboard.

## Build requirements

Compile the five Dear ImGui core sources (`imgui.cpp`, `imgui_demo.cpp`,
`imgui_draw.cpp`, `imgui_tables.cpp`, `imgui_widgets.cpp`) and
`backends/imgui_impl_xsdk.cpp`. Add the ImGui repository root and its
`backends` directory to include paths. Define
`IMGUI_DISABLE_DEFAULT_SHELL_FUNCTIONS`, because the default shell function
uses `fork()` and `execvp()`, unavailable on the console.

The upstream sample uses the XSDK CMake toolchain and `xsdk_add_xex()`.
Xbox IPTV currently has a C-only target; migration must switch the target to
C++ while keeping existing C modules compiled as C. Do not convert parser and
network modules unnecessarily.

## Existing code to preserve

The current app already contains M3U/M3U8 parsing and metadata, HTTP(S)
playlist download through curl-xenon and mbedtls-xenon, external USB playlist
browsing, USB-persisted favourites, network diagnostics, and native tests.
The UI migration must preserve these modules and tests.

The app does not yet have a complete video/audio demux, decode, and
presentation pipeline. Do not claim that streams play.

## Incremental migration sequence

1. Add a pinned ImGui-Xenon checkout to GitHub Actions and cache it separately
   from the XSDK compiler cache.
2. Add a C++ UI entry point using the verified backend and XSDK display
   lifecycle.
3. Move screen state and controller actions into the UI layer, calling the
   existing C functions through a narrow C-compatible interface.
4. Add the streaming-style sidebar and Home, Live TV, Playlists, Favourites,
   and Settings screens without removing USB browsing.
5. Add a playlist URL field; XAM's keyboard handles text entry. Persist the
   configured URL in `game:\\config.txt` and invoke the existing downloader
   without blocking the render loop.
6. Build and test on GitHub Actions. CI success is not a substitute for a
   physical Xbox 360 RGH test.

## Constraints

- Do not include Microsoft XDK headers such as `xtl.h`, `d3d9.h`, or
  `windows.h`.
- Do not replace the existing curl/mbedtls downloader or M3U parser.
- Do not report playable video until a real player pipeline exists and is
  tested on hardware.
- Keep all navigation usable with the Xbox 360 controller.
