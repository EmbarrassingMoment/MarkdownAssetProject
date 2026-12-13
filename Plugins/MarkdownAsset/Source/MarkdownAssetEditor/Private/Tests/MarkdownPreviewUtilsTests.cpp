// Copyright (c) 2026 Kurorekishi (EmbarrassingMoment).

#include "Misc/AutomationTest.h"
#include "MarkdownPreviewUtils.h"

#if WITH_DEV_AUTOMATION_TESTS

using MarkdownPreviewUtils::EPreviewUrlAction;

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMarkdownPreviewSchemeAllowlistTest,
	"MarkdownAsset.Preview.SchemeAllowlist",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
bool FMarkdownPreviewSchemeAllowlistTest::RunTest(const FString& Parameters)
{
	// In-page schemes used by the preview itself.
	TestTrue(TEXT("data: URLs load in-page"),
		MarkdownPreviewUtils::ClassifyPreviewUrl(TEXT("data:text/html;base64,abc")) == EPreviewUrlAction::AllowInPage);
	TestTrue(TEXT("about:blank loads in-page"),
		MarkdownPreviewUtils::ClassifyPreviewUrl(TEXT("about:blank")) == EPreviewUrlAction::AllowInPage);

	// Custom asset/class schemes with their decoded payloads.
	FString Payload;
	TestTrue(TEXT("mdasset:// opens a Markdown asset"),
		MarkdownPreviewUtils::ClassifyPreviewUrl(TEXT("mdasset://My%20Note"), &Payload) == EPreviewUrlAction::OpenMarkdownAsset);
	TestEqual(TEXT("mdasset:// payload is percent-decoded"), Payload, FString(TEXT("My Note")));

	TestTrue(TEXT("ueasset:// opens an Unreal asset"),
		MarkdownPreviewUtils::ClassifyPreviewUrl(TEXT("ueasset:///Game/Characters/Hero"), &Payload) == EPreviewUrlAction::OpenUnrealAsset);
	TestEqual(TEXT("ueasset:// payload keeps the package path"), Payload, FString(TEXT("/Game/Characters/Hero")));

	TestTrue(TEXT("class:// opens a class"),
		MarkdownPreviewUtils::ClassifyPreviewUrl(TEXT("class://AActor"), &Payload) == EPreviewUrlAction::OpenClass);
	TestEqual(TEXT("class:// payload is the class name"), Payload, FString(TEXT("AActor")));

	// External URLs always require a user prompt.
	TestTrue(TEXT("https:// prompts before opening externally"),
		MarkdownPreviewUtils::ClassifyPreviewUrl(TEXT("https://example.com")) == EPreviewUrlAction::PromptExternal);
	TestTrue(TEXT("http:// prompts before opening externally"),
		MarkdownPreviewUtils::ClassifyPreviewUrl(TEXT("http://example.com")) == EPreviewUrlAction::PromptExternal);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMarkdownPreviewSchemeDenyTest,
	"MarkdownAsset.Preview.UnknownSchemesBlocked",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
bool FMarkdownPreviewSchemeDenyTest::RunTest(const FString& Parameters)
{
	// Default-deny regression guard: none of these may ever navigate.
	const TCHAR* BlockedUrls[] = {
		TEXT("javascript:alert(1)"),
		TEXT("JaVaScRiPt:alert(1)"),
		TEXT("file:///etc/passwd"),
		TEXT("vbscript:msgbox(1)"),
		TEXT("ftp://example.com/file"),
		TEXT("chrome://settings"),
		TEXT(""),
	};

	for (const TCHAR* Url : BlockedUrls)
	{
		TestTrue(FString::Printf(TEXT("Blocked: '%s'"), Url),
			MarkdownPreviewUtils::ClassifyPreviewUrl(Url) == EPreviewUrlAction::Block);
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMarkdownPreviewPercentDecodeTest,
	"MarkdownAsset.Preview.PercentDecode",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
bool FMarkdownPreviewPercentDecodeTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("Plain ASCII passes through"),
		MarkdownPreviewUtils::PercentDecode(TEXT("plain")), FString(TEXT("plain")));

	TestEqual(TEXT("%20 decodes to a space"),
		MarkdownPreviewUtils::PercentDecode(TEXT("My%20Note")), FString(TEXT("My Note")));

	TestEqual(TEXT("Plus decodes to a space"),
		MarkdownPreviewUtils::PercentDecode(TEXT("a+b")), FString(TEXT("a b")));

	TestEqual(TEXT("UTF-8 sequences decode to multibyte characters"),
		MarkdownPreviewUtils::PercentDecode(TEXT("%E3%83%8E%E3%83%BC%E3%83%88")), FString(TEXT("ノート")));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMarkdownPreviewStyledHtmlTest,
	"MarkdownAsset.Preview.StyledHtmlContentSecurityPolicy",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
bool FMarkdownPreviewStyledHtmlTest::RunTest(const FString& Parameters)
{
	const FString Html = MarkdownPreviewUtils::GenerateStyledHtml(TEXT("<p>content</p>"));

	// CSP regression guard: the preview page must keep blocking external
	// requests and script execution.
	TestTrue(TEXT("CSP meta tag is present"),
		Html.Contains(TEXT("Content-Security-Policy")));
	TestTrue(TEXT("CSP defaults to deny-all"),
		Html.Contains(TEXT("default-src 'none'")));
	TestTrue(TEXT("CSP allows inline styles only"),
		Html.Contains(TEXT("style-src 'unsafe-inline'")));
	TestTrue(TEXT("CSP restricts images to data: URIs"),
		Html.Contains(TEXT("img-src data:")));

	TestTrue(TEXT("Parsed content is embedded in the document"),
		Html.Contains(TEXT("<p>content</p>")));

	const int32 CspPos = Html.Find(TEXT("Content-Security-Policy"));
	const int32 BodyPos = Html.Find(TEXT("<body>"));
	TestTrue(TEXT("CSP meta tag appears in the head, before the body"),
		CspPos != INDEX_NONE && BodyPos != INDEX_NONE && CspPos < BodyPos);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMarkdownPreviewThemeTest,
	"MarkdownAsset.Preview.StyledHtmlThemes",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
bool FMarkdownPreviewThemeTest::RunTest(const FString& Parameters)
{
	MarkdownPreviewUtils::FStyledHtmlOptions DarkOptions;
	DarkOptions.Theme = EMarkdownPreviewTheme::Dark;
	const FString Dark = MarkdownPreviewUtils::GenerateStyledHtml(TEXT("<p>x</p>"), DarkOptions);

	MarkdownPreviewUtils::FStyledHtmlOptions LightOptions;
	LightOptions.Theme = EMarkdownPreviewTheme::Light;
	const FString Light = MarkdownPreviewUtils::GenerateStyledHtml(TEXT("<p>x</p>"), LightOptions);

	TestTrue(TEXT("Dark theme uses the dark background"), Dark.Contains(TEXT("background-color: #1e1e1e")));
	TestTrue(TEXT("Light theme uses a white background"), Light.Contains(TEXT("background-color: #ffffff")));
	TestFalse(TEXT("Light theme does not carry the dark background"), Light.Contains(TEXT("#1e1e1e")));

	TestEqual(TEXT("Default overload is the dark preview"),
		MarkdownPreviewUtils::GenerateStyledHtml(TEXT("<p>x</p>")), Dark);

	// Both themes keep the preview lockdown and the link styling hooks.
	for (const FString* Html : { &Dark, &Light })
	{
		TestTrue(TEXT("CSP is present"), Html->Contains(TEXT("default-src 'none'")));
		TestTrue(TEXT("Broken-link class is styled"), Html->Contains(TEXT("a.md-broken-link")));
		TestTrue(TEXT("Missing-image class is styled"), Html->Contains(TEXT("span.md-missing-image")));
		TestTrue(TEXT("Wikilink scheme is styled"), Html->Contains(TEXT("a[href^=\"mdasset://\"]")));
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMarkdownPreviewStyledHtmlOptionsTest,
	"MarkdownAsset.Preview.StyledHtmlOptions",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
bool FMarkdownPreviewStyledHtmlOptionsTest::RunTest(const FString& Parameters)
{
	MarkdownPreviewUtils::FStyledHtmlOptions Options;
	Options.bIncludeContentSecurityPolicy = false;
	Options.Title = TEXT("A <b>\"quoted\"</b> & title");

	const FString Html = MarkdownPreviewUtils::GenerateStyledHtml(TEXT("<p>x</p>"), Options);

	TestFalse(TEXT("CSP can be omitted for export"), Html.Contains(TEXT("Content-Security-Policy")));
	TestTrue(TEXT("Title is emitted and HTML-escaped"),
		Html.Contains(TEXT("<title>A &lt;b&gt;&quot;quoted&quot;&lt;/b&gt; &amp; title</title>")));
	TestTrue(TEXT("Charset meta stays first"), Html.Contains(TEXT("<meta charset=\"utf-8\">")));

	TestEqual(TEXT("EscapeHtml escapes the four reserved characters"),
		MarkdownPreviewUtils::EscapeHtml(TEXT("<a href=\"x\">&</a>")),
		FString(TEXT("&lt;a href=&quot;x&quot;&gt;&amp;&lt;/a&gt;")));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMarkdownPreviewJavaScriptEscapeTest,
	"MarkdownAsset.Preview.EscapeJavaScriptString",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
bool FMarkdownPreviewJavaScriptEscapeTest::RunTest(const FString& Parameters)
{
	using MarkdownPreviewUtils::EscapeJavaScriptString;

	TestEqual(TEXT("Plain text passes through"),
		EscapeJavaScriptString(TEXT("plain <p>text</p> 'single'")), FString(TEXT("plain <p>text</p> 'single'")));
	TestEqual(TEXT("Multibyte text passes through"),
		EscapeJavaScriptString(TEXT("ノート")), FString(TEXT("ノート")));

	TestEqual(TEXT("Backslash is escaped"),
		EscapeJavaScriptString(TEXT("a\\b")), FString(TEXT("a\\\\b")));
	TestEqual(TEXT("Double quotes are escaped"),
		EscapeJavaScriptString(TEXT("say \"hi\"")), FString(TEXT("say \\\"hi\\\"")));
	TestEqual(TEXT("Line breaks and tabs are escaped"),
		EscapeJavaScriptString(TEXT("l1\nl2\r\n\tx")), FString(TEXT("l1\\nl2\\r\\n\\tx")));

	TestEqual(TEXT("U+2028 / U+2029 are escaped"),
		EscapeJavaScriptString(FString(TEXT("a")) + FString::Chr(TCHAR(0x2028)) + TEXT("b") + FString::Chr(TCHAR(0x2029))),
		FString(TEXT("a\\u2028b\\u2029")));
	TestEqual(TEXT("Other control characters are escaped"),
		EscapeJavaScriptString(FString::Chr(TCHAR(0x01)) + FString::Chr(TCHAR(0x1f))),
		FString(TEXT("\\u0001\\u001f")));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMarkdownPreviewBodyUpdateScriptTest,
	"MarkdownAsset.Preview.BodyUpdateScript",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
bool FMarkdownPreviewBodyUpdateScriptTest::RunTest(const FString& Parameters)
{
	const FString Body = FString(TEXT("<h1 id=\"md-h-0\">T</h1>\n<p>a\\b \"q\"</p>\r\n")) + FString::Chr(TCHAR(0x2028));
	const FString Script = MarkdownPreviewUtils::BuildBodyUpdateScript(Body);

	TestTrue(TEXT("Script is a self-invoking function"), Script.StartsWith(TEXT("(function(h){")));
	TestTrue(TEXT("The escaped body is the only argument"),
		Script.EndsWith(FString(TEXT("})(\"")) + MarkdownPreviewUtils::EscapeJavaScriptString(Body) + TEXT("\");")));

	// A raw line terminator would end the string literal and break the whole script.
	TestFalse(TEXT("No raw LF"), Script.Contains(TEXT("\n")));
	TestFalse(TEXT("No raw CR"), Script.Contains(TEXT("\r")));
	TestFalse(TEXT("No raw U+2028"), Script.Contains(FString::Chr(TCHAR(0x2028))));

	TestTrue(TEXT("Replaces the body in place"), Script.Contains(TEXT("b.innerHTML=h")));
	TestTrue(TEXT("Restores the scroll position"), Script.Contains(TEXT("s.scrollTop=y")));
	TestTrue(TEXT("Holds the page height while images load"), Script.Contains(TEXT("r.style.minHeight=s.scrollHeight+'px'")));

	TestEqual(TEXT("An empty body still yields a valid call"),
		MarkdownPreviewUtils::BuildBodyUpdateScript(FString()).Right(5), FString(TEXT("(\"\");")));

	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
