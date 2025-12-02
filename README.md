# PCB Footprint Studio

## Overview
PCB Footprint Studio is a Qt-based desktop editor for creating, editing, and managing PCB footprints. The application combines a parametric data model (pads, pins, silkscreen, text, mount holes, and generic graphic shapes), an interactive canvas with tool-driven editing, and a JSON-backed component library.

## Key Features
- **Data model**: Every physical element is modeled as a dedicated class under `include/core` (for example `Pad`, `Pin`, `MountHole`, `SilkLine`, `GraphicShape`, `TextLabel`), and `Footprint` aggregates them with JSON serialization helpers.
- **Object-oriented footprint description**: Each object exposes getters/setters for size, drill, layers, solder-mask settings, color, etc., which allows translating datasheet parameters into software attributes.
- **GUI workflow**: `CanvasWidget`, `MainWindow`, `PropertyPanel`, and `LibraryPanel` (under `src/ui`) provide a grid-based drawing area, toolbars, property editing, and drag-and-drop manipulation. Recent updates add live previews for line/rectangle/circle graphics before committing them.
- **Library management**: `FootprintLibrary` and `FootprintSerializer` (under `src/io`) save single-footprint JSON files, keep a versioned index, and export a consolidated `library.json` for downstream consumption.

## Project Layout
- `include/core/`: Core data structures and serialization helpers.
- `src/ui/`: Widgets for the canvas, property inspector, library browser, and main window wiring.
- `src/io/`: File format support and library persistence.
- `resources/`: Icons and other UI assets.
- `build/`: Default CMake build output directory (can be regenerated elsewhere).

## Build & Run
1. Install Qt 6 (Widgets module), CMake, and a C++17 compiler (MSVC or MinGW on Windows).
2. Configure and build:
   ```powershell
   cmake -S . -B build
   cmake --build build
   ```
3. Launch the produced executable (`build/PCBFootprintStudio.exe` on Windows) and set the desired library root directory in the UI.

> When using MinGW, install the Vulkan headers or disable Vulkan detection in CMake if the generator prints `Could NOT find WrapVulkanHeaders`.

## Usage Tips
1. Pick a drawing tool (pad, pin, silk, text, hole, or generic line/rectangle/circle) and click the canvas. For geometric shapes, drag to preview the target size before release.
2. Switch to the select tool to move existing elements; the property panel updates with editable attributes for the current selection.
3. All insert/move operations are routed through `CommandStack`, so undo/redo shortcuts work across the editor.
4. Use the library panel to browse existing footprints, filter by keyword, and save the current design back to JSON (which also refreshes `library.json`).

## Library Format
- Each footprint is stored as `<name>.json`, containing `Footprint::toJson()` output.
- `library.json` gathers every footprint plus metadata such as generation timestamp and count.
- Keyword search is provided by `FootprintLibrary::filtered`.

## Possible Extensions
- IPC-7351 templates and wizards for popular packages.
- DRC (Design Rule Check) reports that highlight spacing violations.
- Import/export adapters for KiCad, Altium, or other CAD ecosystems.
