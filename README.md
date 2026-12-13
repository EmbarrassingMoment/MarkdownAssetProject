# MarkdownAssetProject

> **日本語版はこちら: [README.ja.md](README.ja.md)**

[![Available on Fab](https://img.shields.io/badge/Fab-Available-0096FF?style=flat&logo=epicgames&logoColor=white)](https://www.fab.com/listings/21ba464a-d8fa-48f5-833d-6894dbe9fe95)
[![Unreal Engine](https://img.shields.io/badge/Unreal%20Engine-5.5%2B-black?style=flat&logo=unrealengine&logoColor=white)](https://www.unrealengine.com/)
[![Version](https://img.shields.io/badge/Version-1.5.0-brightgreen?style=flat)](CHANGELOG.md)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow?style=flat)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Win64-blue?style=flat)](Plugins/MarkdownAsset/MarkdownAsset.uplugin)
[![Sponsor](https://img.shields.io/badge/Sponsor-EmbarrassingMoment-ff69b4?style=flat&logo=github-sponsors&logoColor=white)](https://github.com/sponsors/EmbarrassingMoment)

An Unreal Engine 5.5+ plugin that adds a custom Markdown asset type with a live-preview editor.

![Editor Overview](docs/images/editor-overview.webp)

## Features

- **Custom Markdown Asset** — `UMarkdownAsset` stores raw Markdown text as a first-class UObject
- **Live HTML Preview** — Dual-pane editor with a text editor on the left and a real-time HTML preview on the right (updates with a 0.3-second debounce for smooth editing). Updates replace only the rendered content, so the preview keeps its scroll position while you type
- **Outline Panel** — A docked panel listing every heading (H1–H6) in the document as an indented tree; clicking an entry jumps both the text editor and the HTML preview to that heading
- **Image Preview & Clipboard Paste** — Reference project textures with `![Alt](/Game/Path/To/Texture)`; the preview loads the `UTexture2D` and embeds it as a PNG `data:` URI, so no external network access is needed and the CSP stays locked down. Unresolvable texture paths render a red placeholder. The **Paste Image** toolbar button (Ctrl+Shift+V, Windows) creates a texture asset under `/Game/Markdown/Images/` from the clipboard image and inserts the link — screenshots can go straight into a spec document without leaving the editor
- **Find & Replace** — Ctrl+F opens a search bar above the editor (Ctrl+H adds the Replace row). Enter / F3 and Shift+Enter / Shift+F3 step through the matches with wrap-around, the bar shows "n of m", a toggle enables case-sensitive search, and **Replace** / **Replace All** are undoable
- **Drag & Drop Links** — Drop assets from the Content Browser onto the text editor to insert the matching Markdown at the cursor: `[[Name]]` for Markdown assets, `![Name](/Game/Path)` for textures, `[Name](/Game/Path)` for everything else
- **md4c Integration** — Fast Markdown-to-HTML conversion powered by the embedded [md4c](https://github.com/mity/md4c) C library
- **Dark / Light Themes** — The HTML preview ships with a dark theme and a light theme; pick one under **Editor Preferences > Plugins > Markdown Editor**, together with the preview refresh delay, the editor font size, and the folder for pasted images
- **Content Browser Integration** — Create new Markdown assets directly from the context menu, with custom thumbnail previews showing the "MD" label and the first few lines of content
- **Import / Export** — Drag-and-drop `.md` / `.markdown` files into the Content Browser to import, reimport from source files, or export assets back to `.md` or to a standalone `.html` file (themed CSS and project textures embedded, no external dependencies)
- **Markitdown Integration** — Import `.pdf` / `.docx` / `.pptx` / `.html` / `.htm` files directly into the Content Browser by routing them through Microsoft's [markitdown](https://github.com/microsoft/markitdown) CLI; Reimport re-runs the conversion against the stored source path. **Tools > Markdown > Batch Convert to Markdown...** opens a file picker and creates multiple `UMarkdownAsset` entries with a cancellable progress dialog. `UMarkitdownBlueprintLibrary` exposes the conversion helpers to Editor Utility Widgets and editor scripts
- **GitHub Flavored Markdown** — Supports GFM extensions such as tables, task lists, and strikethrough via the `MD_DIALECT_GITHUB` flag
- **Wikilinks** — Write `[[AssetName]]` to create inter-asset links; clicking a wikilink in the preview opens the target Markdown asset in a new editor tab. Broken links (pointing to non-existent assets) are highlighted in red
- **Asset & Class Links** — Use standard Markdown syntax `[Label](/Game/Path/To/Asset)` to link to any Content Browser asset (including Blueprints), and `[Label](class://ClassName)` to link to a C++ or Blueprint class. Clicking opens the target in its asset editor or jumps to the C++ source in your IDE; unresolved targets are highlighted in red
- **Blueprint Support** — Read/write `RawMarkdownText` and call `GetParsedHTML()`, `GetRawMarkdownText()`, and `GetPlainText()` from Blueprints
- **Toolbar & Keyboard Shortcuts** — Built-in formatting toolbar with keyboard shortcuts for common Markdown operations
- **Undo / Redo** — Full undo/redo support integrated with the Unreal Editor transaction system (Ctrl+Z / Ctrl+Y). Typing is recorded in steps (a one-second pause starts a new one), and undoing from the **Edit** menu or **Undo History** updates the text and preview
- **Security** — Raw HTML blocks and inline HTML are disabled by default to prevent XSS when rendering user-supplied Markdown. The preview browser's navigation handler uses a strict allowlist — only `data:`, `about:`, `mdasset://`, `ueasset://`, `class://`, and `http(s)://` are permitted; unknown schemes such as `javascript:` and `file:` are blocked to prevent script execution or local file access from untrusted Markdown content. A `Content-Security-Policy` header (`default-src 'none'; style-src 'unsafe-inline'; img-src data:`) is injected into every preview page, blocking external network requests (images, fetch/XHR, frames) to prevent IP tracking and SSRF against local services. External `http(s)://` links always prompt a confirmation dialog displaying the full URL before opening in the system browser, mitigating phishing via crafted Markdown assets
- **Localization** — Editor UI is fully localized for English and Japanese

![Dark Theme Preview](docs/images/dark-theme-preview.webp)

![Content Browser Thumbnails](docs/images/content-browser-thumbnail.webp)

### Keyboard Shortcuts

| Command | Shortcut |
|---------|----------|
| Bold | Ctrl+B |
| Italic | Ctrl+I |
| Strikethrough | Ctrl+Shift+X |
| Code Block | Ctrl+Shift+C |
| Heading 1 | Ctrl+1 |
| Heading 2 | Ctrl+2 |
| Heading 3 | Ctrl+3 |
| Bullet List | Ctrl+Shift+U |
| Numbered List | Ctrl+Shift+O |
| Blockquote | Ctrl+Shift+Q |
| Insert Table | — |
| Horizontal Rule | — |
| Paste Image | Ctrl+Shift+V |
| Find | Ctrl+F |
| Replace | Ctrl+H |
| Find Next / Previous | F3 / Shift+F3 |

![Toolbar Shortcuts](docs/images/toolbar-shortcuts.webp)

## Requirements

- Unreal Engine 5.5 or later
- C++ project (the plugin includes native modules)
- `WebBrowserWidget` plugin (enabled automatically as a dependency)
- **Optional (Markitdown only)**: Python 3.10+ with the `markitdown` package (`pip install "markitdown[all]"`) or [`uv`](https://github.com/astral-sh/uv) on `PATH`. The `[all]` extra pulls in the format-specific dependencies needed for `.pdf` / `.docx` / `.pptx` conversion — a bare `pip install markitdown` may fail on those formats with a missing-dependency error. Required only when importing `.pdf` / `.docx` / `.pptx` / `.html` source files; the core `.md` workflow does not need it

## Installation

1. Clone or copy the `Plugins/MarkdownAsset` directory into your project's `Plugins/` folder.
2. Regenerate project files and build.
3. The plugin will be loaded automatically on editor startup.

## Usage

> **Quick Start:** See [QUICKSTART.md](QUICKSTART.md) for a step-by-step guide.

1. In the Content Browser, right-click and select **Markdown > Markdown Text** to create a new asset.
2. Double-click the asset to open the Markdown editor.
3. Write Markdown in the left pane — the right pane updates the HTML preview in real time.

![Create Asset](docs/images/create-asset.webp)

![Live Preview](docs/images/live-preview.webp)

### Import / Export

- **Import**: Drag a `.md` or `.markdown` file into the Content Browser to create a Markdown asset.
- **Reimport**: Right-click an imported asset and select **Reimport** to reload from the original source file.
- **Export**: Right-click a Markdown asset and select **Asset Actions > Export** to save it as a `.md` file, or pick **Standalone HTML File** in the file type dropdown to write a self-contained `.html` (UTF-8, preview CSS of the selected theme, heading anchors, referenced textures embedded as PNG `data:` URIs). The preview-only Content-Security-Policy is not included in the export so regular external images render in a browser.

### Editor Preferences

**Editor Preferences > Plugins > Markdown Editor** (stored per user in `EditorPerProjectUserSettings.ini`) holds:

| Setting | Default | Description |
|---------|---------|-------------|
| Preview Theme | Dark | Color scheme of the HTML preview and the HTML export (`Dark` / `Light`) |
| Preview Update Delay | 0.3 s | Debounce between the last keystroke and the preview / outline refresh; `0` refreshes immediately |
| Editor Font Size | 12 | Font size of the Markdown text editor pane |
| Pasted Image Folder | `/Game/Markdown/Images` | Content Browser folder that receives textures created by **Paste Image** |

Changes apply to open Markdown editors immediately.

### Find & Replace

- **Ctrl+F** opens the search bar above the text editor, seeded with the current single-line selection. Typing updates the match count live and selects the nearest match.
- **Enter** / **F3** selects the next match, **Shift+Enter** / **Shift+F3** the previous one; both wrap around. **Esc** or the **X** button closes the bar.
- **Aa** toggles case-sensitive matching.
- **Ctrl+H** (or the **Replace** toggle) shows the replace row. **Replace** replaces the selected match and moves to the next one; **Replace All** replaces every match and reports the count. Both go through the editor transaction system, so **Ctrl+Z** undoes them.

### Drag & Drop Links

Drag one or more assets from the Content Browser onto the text editor pane to insert links at the cursor:

| Dropped asset | Inserted Markdown |
|---------------|-------------------|
| Markdown asset | `[[AssetName]]` |
| Texture (`UTexture2D`) | `![AssetName](/Game/Path/To/AssetName)` |
| Anything else (Blueprint, Material, ...) | `[AssetName](/Game/Path/To/AssetName)` |

Several assets are inserted one per line.

### Markitdown (PDF / DOCX / PPTX / HTML)

Source files that are not Markdown can be brought in through the [markitdown](https://github.com/microsoft/markitdown) CLI. The resulting Markdown becomes the body of a new `UMarkdownAsset`.

- **Configure**: Open **Project Settings > Plugins > Markitdown** and pick an Execution Mode:
  - `uvx` (default) — runs `uvx markitdown ...`; requires [`uv`](https://github.com/astral-sh/uv) on `PATH`. To pull in the format extras, set Extra Arguments or use a custom command such as `uvx --from "markitdown[all]" markitdown`
  - `System Python` — runs `python -m markitdown ...`; set Python Executable Path if it is not on `PATH`. Install the package with the format extras first: `pip install "markitdown[all]"`
  - `Custom` — supply your own executable path in Custom Command
- **Single file**: Drag a `.pdf` / `.docx` / `.pptx` / `.html` / `.htm` file into the Content Browser. A progress dialog appears while markitdown runs; the source path is stored so **Reimport** re-runs the conversion.
- **Batch**: Pick **Tools > Markdown > Batch Convert to Markdown...** to select multiple files and create assets under `/Game/Markdown/` (or any path provided to the Blueprint helper). The progress dialog is cancellable.
- **Blueprint / EUW**: `UMarkitdownBlueprintLibrary` exposes `PromptForSourceFiles`, `ConvertFileToMarkdownAsset`, `ConvertFilesToMarkdownAssets`, and `RunBatchConvertWizard` so you can build a custom Editor Utility Widget on top.

### Linking Syntax

Markdown assets can cross-link to other Markdown notes, Content Browser assets, Blueprints, and C++ classes. Clicking any of the links below in the live preview jumps to the target:

| Syntax | Target | Opens |
|--------|--------|-------|
| `[[NoteName]]` | Another `UMarkdownAsset` | Markdown editor tab |
| `[Label](/Game/Path/To/Asset)` | Any Content Browser asset | Asset editor |
| `[Label](/Engine/BasicShapes/Cube)` | Engine-bundled asset | Asset editor |
| `[Label](class://ClassName)` | Native C++ class | IDE source file (`.cpp` preferred, `.h` fallback) |
| `[Label](class://BP_MyActor)` | Blueprint class | Blueprint editor |
| `[Label](https://...)` | External URL | System browser |
| `![Alt](/Game/Path/To/Texture)` | `UTexture2D` asset | Embedded in the preview as a PNG `data:` URI |

Path roots recognised as Unreal asset links: `/Game/`, `/Engine/`, `/Plugins/`, `/Script/`. Class names are matched against UHT reflection names, so both prefixed forms (`AActor`) and stripped forms (`Actor`) resolve correctly. Targets that cannot be resolved are rendered in red.

### Blueprint Nodes

`UMarkdownAsset` exposes the following Blueprint-callable functions:

| Node | Return Type | Description |
|------|-------------|-------------|
| `GetParsedHTML` | `FString` | Converts the Markdown text to an HTML string using md4c |
| `GetRawMarkdownText` | `FString` | Returns the raw Markdown text as-is |
| `GetPlainText` | `FString` | Returns the text content with all Markdown symbols removed |

- **GetPlainText** is useful for displaying Markdown content in UMG Widgets or 3D text, where Markdown / HTML rendering is not available.
- **GetRawMarkdownText** returns the source Markdown, intended for future extensibility (e.g., custom rendering pipelines).

![Blueprint Nodes](docs/images/blueprint-nodes.webp)

`UMarkitdownBlueprintLibrary` (editor-only) provides batch-conversion helpers callable from Editor Utility Widgets and editor scripts:

| Node | Return Type | Description |
|------|-------------|-------------|
| `PromptForSourceFiles` | `TArray<FString>` | Opens an OS file picker filtered to markitdown-supported formats |
| `ConvertFileToMarkdownAsset` | `UMarkdownAsset*` | Converts a single file synchronously and creates a new asset under the supplied package path |
| `ConvertFilesToMarkdownAssets` | `TArray<UMarkdownAsset*>` | Batch-converts multiple files with a cancellable progress dialog |
| `RunBatchConvertWizard` | `void` | End-to-end wizard: prompt, convert, notify |

## Project Structure

```
Plugins/MarkdownAsset/
├── Source/
│   ├── MarkdownAsset/            # Runtime module
│   │   └── Public/Private/       # UMarkdownAsset class & md4c wrapper
│   ├── MarkdownAssetEditor/      # Editor module
│   │   └── Public/Private/       # Asset factory, actions, editor toolkit,
│   │                             # outline, search, link/image utils, exporters,
│   │                             # editor settings, markitdown integration, and tests
│   └── ThirdParty/md4c/          # Embedded md4c parser library
└── MarkdownAsset.uplugin
```

| Module | Load Phase | Purpose |
|---|---|---|
| `MarkdownAsset` | Runtime | Core asset class and Markdown-to-HTML conversion |
| `MarkdownAssetEditor` | Editor | Custom asset editor UI with live preview |

## Planned Features

### Editor
- **Syntax Highlighting** — Color-coded Markdown syntax in the text editor
- **Wikilink Autocomplete** — Suggest Markdown asset names while typing `[[`
- **Backlinks** — List the Markdown assets that link to the current one

### Preview
- **Mermaid Diagrams** — Render flowcharts, sequence diagrams, and more via Mermaid

### Asset Pipeline
- **PDF Export** — Export Markdown assets as PDF files

### Platform
- **Multi-platform Support** — macOS and Linux compatibility

### Runtime
- **UMG Markdown Widget** — A UMG widget for rendering Markdown directly in game UI

## FAQ

**Q. Does this plugin work in packaged games?**
A. Yes, on Windows (Win64). While the Markdown Editor and live preview are editor-only features, the `UMarkdownAsset` and its Blueprint-callable functions (like `GetParsedHTML`) are part of the runtime module and work in packaged builds. Note that the runtime module is currently limited to Win64 (`PlatformAllowList` in `MarkdownAsset.uplugin`), so it is not built for other target platforms (macOS, Linux, consoles, mobile) and Markdown assets will not load in games packaged for them.

**Q. Do I need an internet connection to parse Markdown?**
A. No. The plugin uses the lightweight md4c C library statically linked into the module. All Markdown-to-HTML conversion is done locally and instantly on your machine.

**Q. How do I display the Markdown content in my game's UI?**
A. You have a few options:
1. Use the `GetParsedHTML` Blueprint node and feed the result into a WebBrowser UMG widget for fully styled text.
2. Use the `GetPlainText` node to strip all Markdown formatting and display it in a standard UMG Text Block.

**Q. Can I edit my .md files in an external editor like VSCode?**
A. Yes. You can import any `.md` or `.markdown` file into the Content Browser. If you edit the original file externally, simply right-click the asset in Unreal Engine and select **Reimport** to update it.

**Q. Is the WebBrowserWidget plugin required?**
A. Yes. The Engine's built-in WebBrowserWidget plugin is required to render the live HTML preview in the custom editor. This plugin will automatically enable it for you.

## Testing

The plugin ships with automation tests (editor module, `MarkdownAsset.*` categories) covering Markdown-to-HTML conversion, wikilink / asset link rewriting, outline extraction, the preview's security allowlist, Content-Security-Policy and themes, the script that updates the preview body in place, the Find & Replace helpers, the grouping of typing into undo steps, the dropped-asset link syntax, and the standalone HTML export.

- **Feature tour**: import [`docs/samples/MD_FeatureTour_1_5.md`](docs/samples/README.md) into the Content Browser and follow its sections to check the editor preferences, themes, Find & Replace, drag & drop links, HTML export, and the texture cache by hand.
- **In the editor**: **Tools > Session Frontend > Automation**, filter by `MarkdownAsset`, and run the checked tests.
- **From the command line**:

  ```
  UnrealEditor-Cmd.exe <Project>.uproject -ExecCmds="Automation RunTests MarkdownAsset; Quit" -unattended -nopause -nosplash -log
  ```

## License

This project is licensed under the [MIT License](LICENSE).
