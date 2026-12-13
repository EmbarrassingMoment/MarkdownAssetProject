# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/),
and this project adheres to [Semantic Versioning](https://semver.org/).

## [1.6.0] - 2026-12-13

### Changed

- **Preview Keeps Its Scroll Position** — Refreshing the HTML preview no longer reloads the whole page (which jumped back to the top on every debounced edit). The styled document is loaded once; later refreshes replace only its body through `SWebBrowser::ExecuteJavascript`, keep the scroll position, and hold the page height until embedded images have loaded so the position is not clamped. A theme change still reloads the document. The script is built by `MarkdownPreviewUtils::BuildBodyUpdateScript`; nothing runs inside the page, so the preview's Content-Security-Policy is unchanged
- **Blank Initial Preview Page** — The preview browser now starts at `about:blank` instead of `SWebBrowser`'s default initial URL (`https://www.google.com`), so opening the editor does not start loading an external site before the preview document arrives
- **Typing Undo Steps** — Typing is now recorded as one undo step per burst instead of one step per keystroke: a one-second pause, or ten seconds of continuous typing, starts a new step. Toolbar formatting, **Replace** / **Replace All**, pasted images, and dropped asset links are steps of their own. The step's first edit records the editor transaction and later keystrokes join it, so Undo restores the text from before the whole step and Redo brings the whole step back (`FMarkdownTypingUndoGroup`)
- **Automation Tests** — New `MarkdownAsset.Preview.EscapeJavaScriptString`, `MarkdownAsset.Preview.BodyUpdateScript`, `MarkdownAsset.Undo.TypingGroup`, and `MarkdownAsset.Undo.CursorAfterChange` tests
- **UE 5.8+ API Updates** — Replaced the APIs that UE 5.8 deprecated and that the next engine release no longer compiles: `FCoreDelegates::OnPostEngineInit` → `GetOnPostEngineInit()` (Tools menu registration) and the `bIncludeNestedObjects` bool of `ForEachObjectWithPackage` → `EGetObjectsFlags` (asset link fallback lookup). UE 5.5–5.7 keep the old calls behind `UE_VERSION_OLDER_THAN(5, 8, 0)`; behavior is unchanged

### Fixed

- **Undo / Redo Updates the Editor** — Undo / Redo from the **Edit** menu, the **Undo History** panel, or another editor window restored the asset's text but left the text editor, outline, and preview showing the old text, and the next keystroke wrote that text back over the undo. The Markdown editor is now an editor undo client: after an Undo / Redo that touched its asset, it puts the restored text into the text editor (cursor at the change) and refreshes the outline and preview immediately. Ctrl+Z / Ctrl+Y while typing in the text editor still use the text box's own undo, and its result is recorded like typing
- **Packaged Build FAQ** — README / README.ja said the runtime module works in any packaged build; the FAQ now states that it is limited to Win64 (`PlatformAllowList` in `MarkdownAsset.uplugin`) and that Markdown assets do not load in games packaged for other platforms

## [1.5.0] - 2026-11-03

### Added

- **Find & Replace** — New search bar above the text editor (Ctrl+F opens it, Ctrl+H opens it with the Replace row). Enter / F3 selects the next match, Shift+Enter / Shift+F3 the previous one (wrapping around), Esc closes the bar. The bar shows "n of m" / "No results", has a case-sensitivity toggle, and **Replace** / **Replace All** buttons; Replace All runs inside the editor transaction so it can be undone
- **Markdown Editor Preferences** — New **Editor Preferences > Plugins > Markdown Editor** page with the preview theme, the preview refresh delay (previously fixed at 0.3 s), the editor font size, and the Content Browser folder that receives pasted images (previously fixed at `/Game/Markdown/Images`). Open Markdown editors apply changes immediately
- **Light Preview Theme** — The HTML preview can now use a light color scheme in addition to the dark one; both themes keep the link / broken-link / missing-image styling and the Content-Security-Policy
- **Drag & Drop Links** — Dropping assets from the Content Browser onto the text editor inserts the matching Markdown at the cursor: `[[Name]]` for Markdown assets, `![Name](/Game/Path)` for textures, and `[Name](/Game/Path)` for everything else (Blueprints, materials, ...). Multiple assets are inserted one per line
- **Standalone HTML Export** — **Asset Actions > Export** now offers "Standalone HTML File" (`.html`) next to the `.md` exporter. The file contains the rendered Markdown with the preview CSS of the selected theme, heading anchors, and referenced project textures embedded as PNG `data:` URIs, written as UTF-8. The preview-only Content-Security-Policy is omitted so ordinary external images render in a browser
- **Feature Tour Sample** — `docs/samples/MD_FeatureTour_1_5.md` is an importable Markdown document with step-by-step checks for every 1.5.0 feature (expected match counts, drop targets, export checks)
- **Automation Tests** — New tests for the search helpers (`MarkdownAsset.Search.*`), the dropped-asset link syntax and class-name resolution (`MarkdownAsset.Links.*`), the standalone HTML export (`MarkdownAsset.Export.*`), and the themed / option-driven preview document (`MarkdownAsset.Preview.StyledHtmlThemes`, `StyledHtmlOptions`)

### Changed

- **Preview Texture Cache** — Textures embedded in the preview are now PNG-encoded once and cached per package path (invalidated when the texture's source data changes, bounded at 64 MB) instead of being re-encoded on every debounced refresh
- **Link Helpers Extracted** — The broken-link detection and class-name resolution moved from the editor toolkit into the `MarkdownLinkUtils` namespace so the HTML exporter can share them; runtime behavior is unchanged
- **Toolbar** — Added a **Find** button after the Paste Image button

## [1.4.0] - 2026-08-26

### Added

- **Outline Panel** — New dockable "Outline" tab in the Markdown editor listing every heading (H1–H6, including setext headings and headings inside blockquotes) as an indented list. Fenced and indented code blocks are excluded. The outline refreshes together with the debounced preview update
- **Heading Navigation** — Clicking an outline entry moves the text editor cursor to the heading's line and scrolls the HTML preview to the matching heading via injected `id` anchors and `scrollIntoView`
- **Image Preview** — `![Alt](/Game/Path/To/Texture)` now renders in the HTML preview: the referenced `UTexture2D` is loaded, its source pixels are compressed to PNG, and the image is embedded as a `data:image/png;base64` URI (compatible with the preview's `img-src data:` CSP — no external requests). Unresolvable texture paths render a red dashed placeholder. Textures larger than 12 MB as PNG are skipped with a log warning
- **Paste Image from Clipboard** — New **Paste Image** toolbar button (Ctrl+Shift+V, Windows) reads the clipboard image (CF_DIB), creates a `UTexture2D` asset under `/Game/Markdown/Images/` with a unique timestamped name, and inserts the matching `![...](...)` link at the cursor
- **Automation Tests** — New test suite (`MarkdownAsset.*` in the editor module) covering Markdown-to-HTML conversion (GFM extensions, raw-HTML escaping, wikilink and asset/class link rewriting), plain-text extraction, outline heading extraction and preview anchor alignment, the preview URL scheme allowlist (default-deny regression guard for `javascript:` / `file:` etc.), percent-decoding, and the Content-Security-Policy in the styled preview HTML

### Changed

- **Preview security helpers extracted** — The preview navigation scheme allowlist, percent-decoding, and styled-HTML/CSP generation moved from static functions inside the editor toolkit into the `MarkdownPreviewUtils` namespace (`MarkdownPreviewUtils.h/.cpp`) so they can be unit-tested; runtime behavior is unchanged

### Fixed

- **Japanese Translations** — Added the missing Japanese translations for all Markitdown UI strings (introduced in 1.3.0) and the new Outline panel; the localization manifest/archives are back in sync with the source code and the compiled `.locres` files are regenerated
- **Plugin Localization Loading** — `MarkdownAsset.uplugin` now declares the `MarkdownEditor` localization target (`LocalizationTargets`), so the plugin's bundled translations load when the plugin is installed standalone. The plugin ships only the compiled `.locres` / `.locmeta` data; authoring data (manifest/archives) lives in the project's `Content/Localization`. The stale pre-rename `Plugins/MarkdownEditor/` localization leftovers were removed
- **Documentation Paths** — README / QUICKSTART (en/ja) installation steps and the project structure diagram referenced the pre-rename plugin directory (`Plugins/MarkdownEditor`, `MarkdownEditor.uplugin`); they now point to `Plugins/MarkdownAsset` / `MarkdownAsset.uplugin` and reflect the actual `Source/ThirdParty/md4c` location. Also fixed wording in README.ja (「ニバイト文字」→「マルチバイト文字」, section heading 「必須ランタイム」→「ランタイム」)
- **Plugin Description** — The `.uplugin` description now mentions the outline panel, wikilinks / asset & class links, and Markitdown document conversion instead of only the 1.0 feature set

## [1.3.0] - 2026-06-09

### Added

- **Convert Documents to Markdown** — Import `.pdf` / `.docx` / `.pptx` / `.html` / `.htm` files as `UMarkdownAsset` using [markitdown](https://github.com/microsoft/markitdown). Drag a supported file into the Content Browser (or **Reimport** an existing asset) to run the conversion and store the result as the asset body 
- **Batch Convert to Markdown** — New **Tools > Markdown > Batch Convert to Markdown...** wizard converts multiple documents in one pass, with file selection, a cancellable progress dialog, and a completion notification. The same operations are Blueprint / Editor Utility Widget callable via `UMarkitdownBlueprintLibrary` 
- **Markitdown Settings** — New **Project Settings > Plugins > Markitdown** page for configuring the markitdown executable location and conversion behavior

## [1.2.1] - 2026-04-22

### Fixed

- **Copyright Header** — Replaced leftover Unreal Engine template copyright (`Copyright Epic Games, Inc. All Rights Reserved.`) with the project MIT header (`Copyright (c) 2026 Kurorekishi (EmbarrassingMoment).`) in `Source/MarkdownAssetProject.cpp`, `.h`, `.Build.cs`, and both `.Target.cs` files

## [1.2.0] - 2026-04-18

### Added

- **Asset & Class Links** — Standard Markdown links whose target begins with a UE package root (`/Game/`, `/Engine/`, `/Plugins/`, `/Script/`) are now opened in the corresponding asset editor from the HTML preview
- **Class Link Scheme** — `[Label](class://ClassName)` resolves the target via UClass lookup; native C++ classes open in the IDE via `FSourceCodeNavigation` (preferring the `.cpp` file, falling back to the header), Blueprint classes open in the Blueprint editor
- **Broken Link Styling for New Schemes** — `ueasset://` and `class://` targets that cannot be resolved are highlighted in red in the preview, matching existing wikilink behavior

### Security

- **URL Scheme Allowlist** — The preview's `OnBeforeNavigation` handler now default-denies any scheme that is not explicitly supported (`data:`, `about:`, `mdasset://`, `ueasset://`, `class://`, `http(s)://`); unknown schemes such as `javascript:` and `file:` are blocked to prevent script execution or local file access from untrusted Markdown content
- **Content Security Policy** — Preview HTML now includes a `Content-Security-Policy` meta tag (`default-src 'none'; style-src 'unsafe-inline'; img-src data:`) that blocks all external network requests (remote images, fetch/XHR, frames, fonts), mitigating IP tracking and SSRF against local services from crafted Markdown assets
- **External URL Confirmation Dialog** — Clicking an `http(s)://` link in the preview now presents a localized confirmation dialog showing the full URL before launching the system browser, mitigating phishing via the address-bar-less preview

### Fixed

- **Localization Gather Path** — Corrected `SearchDirectoryPaths` in `Config/Localization/MarkdownEditor_Gather.ini` which pointed to a non-existent directory (`Plugins/MarkdownEditor/Source`) left over from an earlier plugin rename; now targets `Plugins/MarkdownAsset/Source/MarkdownAssetEditor` so `LOCTEXT` / `NSLOCTEXT` strings are collected correctly by the Localization Dashboard

## [1.1.0] - 2026-04-04

### Added

- **Wikilink Support** — Write `[[AssetName]]` in Markdown to create navigable links between Markdown assets
- **Wikilink Navigation** — Clicking a wikilink in the HTML preview opens the target `UMarkdownAsset` in a new editor tab
- **Broken Link Detection** — Wikilinks pointing to non-existent assets are automatically highlighted in red; valid links appear in teal
- **External URL Handling** — Clicking `http://` or `https://` links in the preview opens them in the system browser instead of navigating within the preview pane

### Fixed

- **Line Prefix Insertion** — Fixed toolbar actions (Heading, Bullet List, Numbered List, Blockquote) inserting prefix on wrong line when text wraps visually; now uses absolute offset with backward newline search for correct logical line identification

## [1.0.0] - 2026-03-11

### Added

- **Custom Markdown Asset** — `UMarkdownAsset` as a first-class UObject for storing Markdown text
- **Live HTML Preview** — Dual-pane editor with real-time preview using SWebBrowser (300ms debounce)
- **md4c Integration** — Embedded fast C-based Markdown-to-HTML parser
- **GitHub Flavored Markdown (GFM)** — Support for tables, task lists, and strikethrough
- **Content Browser Integration** — Create Markdown assets via right-click context menu with custom "MD" thumbnails
- **Import/Export** — Drag-and-drop `.md` / `.markdown` file import, reimport support, and export to `.md`
- **Blueprint Support** — Blueprint-callable functions: `GetParsedHTML()`, `GetRawMarkdownText()`, `GetPlainText()`
- **Toolbar & Keyboard Shortcuts** — 12 formatting commands (Bold, Italic, Strikethrough, Code Block, Headings, Lists, Blockquote, Table, Horizontal Rule)
- **Dark Theme** — Styled HTML preview with dark background
- **Undo/Redo** — Full undo/redo support via FScopedTransaction
- **Documentation** — README in English and Japanese
