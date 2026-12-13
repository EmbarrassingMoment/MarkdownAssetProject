# MarkdownAssetProject

> **English version: [README.md](README.md)**

[![Available on Fab](https://img.shields.io/badge/Fab-Available-0096FF?style=flat&logo=epicgames&logoColor=white)](https://www.fab.com/listings/21ba464a-d8fa-48f5-833d-6894dbe9fe95)
[![Unreal Engine](https://img.shields.io/badge/Unreal%20Engine-5.5%2B-black?style=flat&logo=unrealengine&logoColor=white)](https://www.unrealengine.com/)
[![Version](https://img.shields.io/badge/Version-1.6.0-brightgreen?style=flat)](CHANGELOG.md)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow?style=flat)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Win64-blue?style=flat)](Plugins/MarkdownAsset/MarkdownAsset.uplugin)
[![Sponsor](https://img.shields.io/badge/Sponsor-EmbarrassingMoment-ff69b4?style=flat&logo=github-sponsors&logoColor=white)](https://github.com/sponsors/EmbarrassingMoment)

カスタムMarkdownアセットタイプとライブプレビューエディタを追加するUnreal Engine 5.5以降用プラグイン。

![エディタ概観](docs/images/editor-overview-ja.webp)

## 機能

- **カスタムMarkdownアセット** — `UMarkdownAsset`は生のMarkdownテキストをファーストクラスのUObjectとして保存します。
- **ライブHTMLプレビュー** — 左側にテキストエディタ、右側にリアルタイムのHTMLプレビューを備えたデュアルペインエディタ（スムーズな編集のため、0.3秒のデバウンス処理により更新されます）。更新時は表示内容だけを差し替えるため、入力中もプレビューのスクロール位置が保たれます。
- **アウトラインパネル** — ドキュメント内のすべての見出し（H1〜H6）をインデント付きで一覧表示するドッキング可能なパネル。項目をクリックすると、テキストエディタとHTMLプレビューの両方が該当の見出しへジャンプします。
- **画像プレビューとクリップボード貼り付け** — `![代替テキスト](/Game/Path/To/Texture)` でプロジェクト内のテクスチャを参照できます。プレビューは `UTexture2D` を読み込んで PNG の `data:` URI として埋め込むため、外部ネットワークアクセスは不要で CSP も維持されます。解決できないテクスチャパスは赤色のプレースホルダーで表示されます。ツールバーの **Paste Image** ボタン（Ctrl+Shift+V、Windows）はクリップボードの画像から `/Game/Markdown/Images/` 配下にテクスチャアセットを作成してリンクを挿入するため、スクリーンショット付きの仕様書がエディタ内で完結します。
- **検索と置換** — Ctrl+F でエディタ上部に検索バーが開きます（Ctrl+H は置換行付きで開きます）。Enter / F3 と Shift+Enter / Shift+F3 で一致箇所を循環移動でき、「n / m」の件数表示、大文字小文字の区別トグル、**Replace** / **Replace All** ボタンを備えています。置換は Undo 可能です。
- **ドラッグ＆ドロップでリンク挿入** — コンテンツブラウザからテキストエディタへアセットをドロップすると、カーソル位置に対応する Markdown が挿入されます。Markdown アセットは `[[名前]]`、テクスチャは `![名前](/Game/Path)`、それ以外は `[名前](/Game/Path)` になります。
- **md4c統合** — 組み込まれた[md4c](https://github.com/mity/md4c) Cライブラリを利用した高速なMarkdownからHTMLへの変換を実現しました。
- **ダーク / ライトテーマ** — HTML プレビューはダークとライトの 2 テーマを備えています。**Editor Preferences > Plugins > Markdown Editor** でテーマのほか、プレビュー更新の遅延時間、エディタのフォントサイズ、貼り付け画像の保存先フォルダを設定できます。
- **コンテンツブラウザの統合** — コンテキストメニューから直接新しいMarkdownアセットを作成できます。「MD」ラベルとコンテンツの最初の数行を表示するカスタムサムネイルプレビュー付きです。
- **インポート / エクスポート** — `.md` / `.markdown` ファイルをコンテンツブラウザにドラッグ＆ドロップしてインポート、ソースファイルからのリインポート、および `.md` ファイルまたはスタンドアロン `.html` ファイル（テーマ CSS とプロジェクト内テクスチャを埋め込み済みで外部依存なし）へのエクスポートに対応しています。
- **Markitdown 連携** — Microsoft の [markitdown](https://github.com/microsoft/markitdown) CLI を経由して `.pdf` / `.docx` / `.pptx` / `.html` / `.htm` ファイルをコンテンツブラウザに直接インポートできます。Reimport は保存された元ファイルパスに対して再変換を実行します。**Tools > Markdown > Batch Convert to Markdown...** からファイル選択ダイアログを開いて複数の `UMarkdownAsset` をまとめて作成でき、進捗ダイアログはキャンセル可能です。`UMarkitdownBlueprintLibrary` を通じて Editor Utility Widget やエディタスクリプトから変換ヘルパーを呼び出せます。
- **GitHub Flavored Markdown** — `MD_DIALECT_GITHUB` フラグにより、テーブル、タスクリスト、取り消し線などの GFM 拡張構文をサポートしました。
- **Wikilink** — `[[アセット名]]` と記述するだけでアセット間リンクを作成できます。プレビュー内のリンクをクリックすると、対象のMarkdownアセットが新しいタブで開きます。存在しないアセットへのリンクは赤色で表示されます。
- **アセット・クラスリンク** — 標準Markdown構文 `[ラベル](/Game/Path/To/Asset)` でContent Browserのアセット（Blueprintを含む）、`[ラベル](class://クラス名)` でC++またはBlueprintクラスへのリンクを記述できます。クリックすると対応するアセットエディタが開き、C++クラスの場合はIDEでソースファイルが開きます。解決できないリンクは赤色で表示されます。
- **Blueprint サポート** — Blueprint から `RawMarkdownText` の読み書きと `GetParsedHTML()`、`GetRawMarkdownText()`、`GetPlainText()` の呼び出しが可能です。
- **ツールバーとキーボードショートカット** — 一般的なMarkdown操作のためのキーボードショートカットを備えた組み込みのフォーマットツールバーを用意しています。
- **元に戻す / やり直し** — Unreal Editorのトランザクションシステムと統合された完全なUndo/Redoサポート（Ctrl+Z / Ctrl+Y）。入力はひと区切りごと（1 秒止まると次の区切り）に記録され、**Edit** メニューや **Undo History** から元に戻した場合もテキストとプレビューに反映されます
- **セキュリティ** — ユーザー提供のMarkdownレンダリング時のXSSを防止するため、生のHTMLブロックおよびインラインHTMLはデフォルトで無効化しています。また、プレビューブラウザのナビゲーションはホワイトリスト方式を採用しており、`data:`・`about:`・`mdasset://`・`ueasset://`・`class://`・`http(s)://` のみを許可し、`javascript:` や `file:` などの未知スキームをブロックすることで、信頼できないMarkdownによるスクリプト実行やローカルファイルアクセスを防いでいます。さらに、プレビューページには `Content-Security-Policy`（`default-src 'none'; style-src 'unsafe-inline'; img-src data:`）を注入し、外部ネットワークへのリクエスト（外部画像・fetch/XHR・フレーム等）をブロックすることで、IP追跡やローカルサービスへのSSRFを防止しています。外部 `http(s)://` リンクをクリックした際は必ず確認ダイアログで完全なURLを表示してからシステムブラウザで開くため、細工されたMarkdownアセットによるフィッシングを軽減します。
- **ローカライズ** — エディタUIは英語と日本語に対応しています。
- **マルチバイト文字対応** — 日本語などのマルチバイト文字を含むMarkdownテキストを正しく処理・表示できます。

![ダークテーマプレビュー](docs/images/dark-theme-preview.webp)

![コンテンツブラウザのサムネイル](docs/images/content-browser-thumbnail.webp)

### キーボードショートカット

| コマンド | ショートカット |
|---------|----------|
| 太字 | Ctrl+B |
| 斜体 | Ctrl+I |
| 取り消し線 | Ctrl+Shift+X |
| コードブロック | Ctrl+Shift+C |
| 見出し 1 | Ctrl+1 |
| 見出し 2 | Ctrl+2 |
| 見出し 3 | Ctrl+3 |
| 箇条書き | Ctrl+Shift+U |
| 番号付きリスト | Ctrl+Shift+O |
| 引用ブロック | Ctrl+Shift+Q |
| テーブル挿入 | — |
| 水平線 | — |
| 画像貼り付け | Ctrl+Shift+V |
| 検索 | Ctrl+F |
| 置換 | Ctrl+H |
| 次 / 前の一致へ | F3 / Shift+F3 |

![ツールバーショートカット](docs/images/toolbar-shortcuts.webp)

## 要件

- Unreal Engine 5.5 以降
- C++プロジェクト (プラグインにネイティブモジュールが含まれているため)
- `WebBrowserWidget` プラグイン (依存関係として自動的に有効になります)
- **オプション (Markitdown 使用時のみ)**: Python 3.10 以降 + `markitdown` パッケージ (`pip install "markitdown[all]"`)、または [`uv`](https://github.com/astral-sh/uv) が `PATH` 上にあること。`[all]` エクストラは `.pdf` / `.docx` / `.pptx` 変換に必要なフォーマット別依存を導入します。素の `pip install markitdown` ではこれらのフォーマットで依存不足エラーになる場合があります。`.pdf` / `.docx` / `.pptx` / `.html` 等のインポートでのみ必要で、`.md` 中心のワークフローでは不要です。

## インストール

1. `Plugins/MarkdownAsset`ディレクトリをプロジェクトの`Plugins/`フォルダにクローンまたはコピーします。
2. プロジェクトファイルを再生成してビルドします。
3. エディタ起動時にプラグインが自動的に読み込まれます。

## 使用方法

> **クイックスタート:** ステップバイステップのガイドは [QUICKSTART.ja.md](QUICKSTART.ja.md) をご覧ください。

1. コンテンツブラウザで右クリックし、**Markdown > Markdown Text** を選択して新しいアセットを作成します。
2. アセットをダブルクリックしてMarkdownエディタを開きます。
3. 左側のペインにMarkdownを記述すると、右側のペインでHTMLプレビューがリアルタイムに更新されます。

![アセットの作成](docs/images/create-asset.webp)

![ライブプレビュー](docs/images/live-preview.webp)

### インポート / エクスポート

- **インポート**: `.md` または `.markdown` ファイルをコンテンツブラウザにドラッグするとMarkdownアセットが作成されます。
- **リインポート**: インポートしたアセットを右クリックし、**Reimport** を選択すると元のソースファイルから再読み込みできます。
- **エクスポート**: Markdownアセットを右クリックし、**Asset Actions > Export** を選択すると `.md` ファイルとして保存できます。ファイル種別のドロップダウンで **Standalone HTML File** を選ぶと、自己完結した `.html`（UTF-8、選択中テーマのプレビュー CSS、見出しアンカー、参照テクスチャを PNG の `data:` URI として埋め込み）を書き出します。プレビュー専用の Content-Security-Policy はエクスポートには含まれないため、通常の外部画像もブラウザで表示されます。

### エディタ設定

**Editor Preferences > Plugins > Markdown Editor**（ユーザーごとに `EditorPerProjectUserSettings.ini` へ保存）で以下を設定できます:

| 設定 | 既定値 | 説明 |
|------|--------|------|
| Preview Theme | Dark | HTML プレビューと HTML エクスポートの配色（`Dark` / `Light`） |
| Preview Update Delay | 0.3 秒 | 最後の入力からプレビュー / アウトラインを更新するまでの遅延。`0` で即時更新 |
| Editor Font Size | 12 | Markdown テキストエディタのフォントサイズ |
| Pasted Image Folder | `/Game/Markdown/Images` | **Paste Image** が作成するテクスチャの保存先フォルダ |

変更は開いている Markdown エディタに即座に反映されます。

### 検索と置換

- **Ctrl+F** でテキストエディタ上部に検索バーが開き、1 行の選択範囲があれば検索語に引き継がれます。入力に応じて件数表示が更新され、最寄りの一致箇所が選択されます。
- **Enter** / **F3** で次の一致、**Shift+Enter** / **Shift+F3** で前の一致へ移動します（末尾・先頭で循環）。**Esc** または **X** ボタンでバーを閉じます。
- **Aa** で大文字小文字を区別します。
- **Ctrl+H**（または **Replace** トグル）で置換行を表示します。**Replace** は選択中の一致を置換して次へ移動し、**Replace All** は文書内のすべての一致を置換して件数を通知します。どちらもエディタのトランザクションを経由するため **Ctrl+Z** で元に戻せます。

### ドラッグ＆ドロップでリンク挿入

コンテンツブラウザから 1 つ以上のアセットをテキストエディタへドロップすると、カーソル位置にリンクが挿入されます:

| ドロップしたアセット | 挿入される Markdown |
|---------------------|---------------------|
| Markdown アセット | `[[アセット名]]` |
| テクスチャ（`UTexture2D`） | `![アセット名](/Game/Path/To/アセット名)` |
| それ以外（Blueprint、マテリアルなど） | `[アセット名](/Game/Path/To/アセット名)` |

複数のアセットは 1 行ずつ挿入されます。

### Markitdown 連携 (PDF / DOCX / PPTX / HTML)

Markdown 以外のソースファイルは [markitdown](https://github.com/microsoft/markitdown) CLI を経由して取り込めます。変換結果が新規 `UMarkdownAsset` の本文になります。

- **設定**: **Project Settings > Plugins > Markitdown** で実行モードを選択します:
  - `uvx`（デフォルト） — `uvx markitdown ...` を実行。[`uv`](https://github.com/astral-sh/uv) が `PATH` 上にある必要があります。フォーマット別エクストラを導入するには Extra Arguments を設定するか、`uvx --from "markitdown[all]" markitdown` のようなカスタムコマンドを使用してください
  - `System Python` — `python -m markitdown ...` を実行。`PATH` に無い場合は Python Executable Path を指定。事前にフォーマット別エクストラ付きでインストールしてください: `pip install "markitdown[all]"`
  - `Custom` — 任意の実行ファイルパスを Custom Command で指定
- **単一ファイル**: `.pdf` / `.docx` / `.pptx` / `.html` / `.htm` をコンテンツブラウザにドラッグ。markitdown 実行中は進捗ダイアログが表示され、ソースパスが保存されるので **Reimport** で再変換できます。
- **一括変換**: **Tools > Markdown > Batch Convert to Markdown...** からファイルを複数選択して `/Game/Markdown/` 配下（または Blueprint ヘルパーに渡したパス）に一括生成。進捗ダイアログはキャンセル可能です。
- **Blueprint / EUW**: `UMarkitdownBlueprintLibrary` が `PromptForSourceFiles` / `ConvertFileToMarkdownAsset` / `ConvertFilesToMarkdownAssets` / `RunBatchConvertWizard` を公開しているので、独自の Editor Utility Widget に組み込めます。

### リンク構文

Markdownアセットは他のMarkdownノート、Content Browserアセット、Blueprint、C++クラスへクロスリンクできます。ライブプレビューでリンクをクリックすると対象が開きます:

| 構文 | 対象 | 開かれるもの |
|------|------|-------------|
| `[[ノート名]]` | 他の `UMarkdownAsset` | Markdownエディタタブ |
| `[ラベル](/Game/Path/To/Asset)` | Content Browserの任意のアセット | アセットエディタ |
| `[ラベル](/Engine/BasicShapes/Cube)` | Engine同梱アセット | アセットエディタ |
| `[ラベル](class://クラス名)` | ネイティブC++クラス | IDEのソースファイル（`.cpp` 優先、`.h` フォールバック） |
| `[ラベル](class://BP_MyActor)` | Blueprintクラス | Blueprintエディタ |
| `[ラベル](https://...)` | 外部URL | システムブラウザ |
| `![代替テキスト](/Game/Path/To/Texture)` | `UTexture2D` アセット | プレビューに PNG `data:` URI として埋め込み |

Unrealアセットリンクとして認識されるパスルート: `/Game/`, `/Engine/`, `/Plugins/`, `/Script/`。クラス名はUHTのリフレクション名と照合されるため、プレフィックス付き (`AActor`) と除去済み (`Actor`) の両形式が正しく解決されます。解決できない対象は赤色で表示されます。

### Blueprint ノード

`UMarkdownAsset` は以下の Blueprint から呼び出し可能な関数を公開しています:

| ノード | 戻り値の型 | 説明 |
|------|-------------|-------------|
| `GetParsedHTML` | `FString` | md4c を使用して Markdown テキストを HTML 文字列に変換します |
| `GetRawMarkdownText` | `FString` | 生の Markdown テキストをそのまま返します |
| `GetPlainText` | `FString` | すべての Markdown 記号を除去したテキストを返します |

- **GetPlainText** は、Markdown / HTML の描画ができない UMG Widget や 3D テキストで Markdown コンテンツを表示する場合に便利です。
- **GetRawMarkdownText** は、ソースの Markdown をそのまま返します。将来の拡張（カスタムレンダリングパイプラインなど）を想定しています。

![Blueprintノード](docs/images/blueprint-nodes.webp)

`UMarkitdownBlueprintLibrary` (エディタ専用) は Editor Utility Widget やエディタスクリプトから呼び出せる一括変換ヘルパーを提供します:

| ノード | 戻り値の型 | 説明 |
|------|-------------|-------------|
| `PromptForSourceFiles` | `TArray<FString>` | markitdown 対応形式でフィルタした OS ファイルピッカーを開きます |
| `ConvertFileToMarkdownAsset` | `UMarkdownAsset*` | 単一ファイルを同期変換し、指定パッケージパス配下に新規アセットを作成します |
| `ConvertFilesToMarkdownAssets` | `TArray<UMarkdownAsset*>` | 複数ファイルをキャンセル可能な進捗ダイアログ付きで一括変換します |
| `RunBatchConvertWizard` | `void` | ファイル選択 → バッチ変換 → 完了通知までを一括実行するウィザード |

## プロジェクト構造

```
Plugins/MarkdownAsset/
├── Source/
│   ├── MarkdownAsset/            # ランタイムモジュール
│   │   └── Public/Private/       # UMarkdownAssetクラスとmd4cラッパー
│   ├── MarkdownAssetEditor/      # エディタモジュール
│   │   └── Public/Private/       # アセットファクトリ、アクション、エディタツールキット、
│   │                             # アウトライン、検索、リンク/画像ユーティリティ、エクスポータ、
│   │                             # エディタ設定、markitdown連携、テスト
│   └── ThirdParty/md4c/          # 組み込みのmd4cパーサーライブラリ
└── MarkdownAsset.uplugin
```

| モジュール | ロードフェーズ | 目的 |
|---|---|---|
| `MarkdownAsset` | Runtime | コアアセットクラスとMarkdownからHTMLへの変換 |
| `MarkdownAssetEditor` | Editor | ライブプレビューを備えたカスタムアセットエディタUI |

## 今後の実装予定

### エディタ
- **シンタックスハイライト** — テキストエディタ内でMarkdown構文をカラーハイライト表示
- **Wikilink 補完** — `[[` 入力時に Markdown アセット名を候補表示
- **バックリンク** — 現在のアセットを参照している Markdown アセットの一覧表示

### プレビュー
- **Mermaid図表サポート** — Mermaidによるフローチャート・シーケンス図などの描画

### アセットパイプライン
- **PDFエクスポート** — MarkdownアセットをPDFファイルとしてエクスポート

### プラットフォーム
- **マルチプラットフォーム対応** — macOSおよびLinuxへの対応

### ランタイム
- **UMG Markdownウィジェット** — ゲーム内UIでMarkdownを直接レンダリングするUMGウィジェット

## FAQ

**Q. このプラグインはパッケージ化されたゲームで動作しますか？**
A. はい、Windows（Win64）向けであれば動作します。Markdownエディタとライブプレビューはエディタ専用の機能ですが、`UMarkdownAsset` とそのBlueprintから呼び出し可能な関数（`GetParsedHTML` など）はランタイムモジュールの一部であり、パッケージ化されたビルドでも動作します。ただし現在ランタイムモジュールは Win64 限定（`MarkdownAsset.uplugin` の `PlatformAllowList`）のため、それ以外のターゲットプラットフォーム（macOS、Linux、コンソール、モバイル）向けにはビルドされず、それらのプラットフォーム向けにパッケージ化したゲームでは Markdown アセットを読み込めません。

**Q. Markdownの解析にインターネット接続は必要ですか？**
A. いいえ。プラグインはモジュールに静的リンクされた軽量な md4c Cライブラリを使用しています。すべてのMarkdownからHTMLへの変換はローカルで即座に行われます。

**Q. ゲームのUIでMarkdownコンテンツを表示するにはどうすればよいですか？**
A. いくつかの方法があります:
1. `GetParsedHTML` Blueprintノードを使用し、その結果を WebBrowser UMG ウィジェットに渡すことで、完全にスタイリングされたテキストを表示できます。
2. `GetPlainText` ノードを使用して、すべてのMarkdownフォーマットを除去し、標準の UMG Text Block に表示できます。

**Q. VSCodeなどの外部エディタで .md ファイルを編集できますか？**
A. はい。任意の `.md` または `.markdown` ファイルをコンテンツブラウザにインポートできます。外部で元のファイルを編集した場合は、Unreal Engineでアセットを右クリックし、**Reimport** を選択するだけで更新できます。

**Q. WebBrowserWidget プラグインは必須ですか？**
A. はい。カスタムエディタでライブHTMLプレビューを描画するには、エンジン組み込みの WebBrowserWidget プラグインが必要です。このプラグインが自動的に有効化します。

## テスト

本プラグインには Automation テスト（エディタモジュール内、カテゴリ `MarkdownAsset.*`）が含まれており、Markdown→HTML 変換、Wikilink / アセットリンクの書き換え、アウトライン抽出、プレビューのセキュリティ許可リスト・Content-Security-Policy・テーマ、プレビュー本文を差し替えるスクリプト、検索と置換のヘルパー、入力を Undo の区切りにまとめる処理、ドロップしたアセットのリンク構文、およびスタンドアロン HTML エクスポートを検証します。

- **機能ツアー**: [`docs/samples/MD_FeatureTour_1_5.md`](docs/samples/README.ja.md) をコンテンツブラウザにインポートし、本文の手順に沿ってエディタ設定、テーマ、検索と置換、ドラッグ＆ドロップ、HTML エクスポート、テクスチャキャッシュを手動で確認できます。
- **エディタ内で実行**: **Tools > Session Frontend > Automation** を開き、`MarkdownAsset` でフィルタしてチェックしたテストを実行します。
- **コマンドラインから実行**:

  ```
  UnrealEditor-Cmd.exe <Project>.uproject -ExecCmds="Automation RunTests MarkdownAsset; Quit" -unattended -nopause -nosplash -log
  ```

## ライセンス

このプロジェクトは [MIT License](LICENSE) の下でライセンスされています。
