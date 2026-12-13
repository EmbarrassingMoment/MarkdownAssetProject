// Copyright (c) 2026 Kurorekishi (EmbarrassingMoment).

#include "Misc/AutomationTest.h"
#include "MarkdownTextUndo.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMarkdownTypingUndoGroupTest,
	"MarkdownAsset.Undo.TypingGroup",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
bool FMarkdownTypingUndoGroupTest::RunTest(const FString& Parameters)
{
	const FGuid StepTransaction = FGuid::NewGuid();
	const FGuid OtherTransaction = FGuid::NewGuid();
	const double Idle = FMarkdownTypingUndoGroup::IdleSeconds;
	const double Max = FMarkdownTypingUndoGroup::MaxSeconds;

	{
		const FMarkdownTypingUndoGroup Group;
		TestFalse(TEXT("Without a step the first edit starts one"), Group.CanJoin(StepTransaction, 0.0));
	}

	{
		FMarkdownTypingUndoGroup Group;
		Group.Start(StepTransaction, 100.0);
		TestTrue(TEXT("A quick follow-up edit joins the step"), Group.CanJoin(StepTransaction, 100.0 + Idle * 0.5));
		TestFalse(TEXT("Another transaction on top of the undo stack ends the step"), Group.CanJoin(OtherTransaction, 100.0 + Idle * 0.5));
		TestFalse(TEXT("An empty undo stack (the step was undone) ends the step"), Group.CanJoin(FGuid(), 100.0 + Idle * 0.5));
		TestFalse(TEXT("A pause of IdleSeconds ends the step"), Group.CanJoin(StepTransaction, 100.0 + Idle));
	}

	{
		// Continuous typing: every edit comes quickly after the previous one.
		FMarkdownTypingUndoGroup Group;
		Group.Start(StepTransaction, 0.0);
		const double Interval = Idle * 0.5;
		bool bAllJoined = true;
		double Now = 0.0;
		for (int32 Step = 1; Step * Interval < Max; ++Step)
		{
			Now = Step * Interval;
			bAllJoined &= Group.CanJoin(StepTransaction, Now);
			Group.Join(Now);
		}
		TestTrue(TEXT("Steady typing keeps joining the step until MaxSeconds"), bAllJoined);
		TestFalse(TEXT("A step never spans more than MaxSeconds"), Group.CanJoin(StepTransaction, Max));
	}

	{
		FMarkdownTypingUndoGroup Group;
		Group.Start(StepTransaction, 0.0);
		Group.Break();
		TestFalse(TEXT("After Break the next edit starts a new step"), Group.CanJoin(StepTransaction, Idle * 0.1));

		Group.Start(OtherTransaction, 5.0);
		TestTrue(TEXT("A new step can start after Break"), Group.CanJoin(OtherTransaction, 5.0 + Idle * 0.5));
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMarkdownUndoCursorOffsetTest,
	"MarkdownAsset.Undo.CursorAfterChange",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
bool FMarkdownUndoCursorOffsetTest::RunTest(const FString& Parameters)
{
	using MarkdownTextUndo::FindCursorOffsetAfterChange;

	TestEqual(TEXT("Undoing an insertion puts the cursor where the text was"),
		FindCursorOffsetAfterChange(TEXT("Hello brave world"), TEXT("Hello world")), 6);
	TestEqual(TEXT("Redoing an insertion puts the cursor after the text that came back"),
		FindCursorOffsetAfterChange(TEXT("Hello world"), TEXT("Hello brave world")), 12);
	TestEqual(TEXT("A replaced character leaves the cursor after the new one"),
		FindCursorOffsetAfterChange(TEXT("abc"), TEXT("aXc")), 2);
	TestEqual(TEXT("Text added at the end puts the cursor at the end"),
		FindCursorOffsetAfterChange(TEXT("# Title\n\nBody"), TEXT("# Title\n\nBody text")), 18);
	TestEqual(TEXT("Repeated characters never move the cursor past the change"),
		FindCursorOffsetAfterChange(TEXT("aa"), TEXT("aaa")), 3);
	TestEqual(TEXT("Removing everything puts the cursor at the start"),
		FindCursorOffsetAfterChange(TEXT("abc"), TEXT("")), 0);
	TestEqual(TEXT("Text from nothing puts the cursor at its end"),
		FindCursorOffsetAfterChange(TEXT(""), TEXT("abc")), 3);
	TestEqual(TEXT("Unchanged text puts the cursor at the end"),
		FindCursorOffsetAfterChange(TEXT("same"), TEXT("same")), 4);

	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
