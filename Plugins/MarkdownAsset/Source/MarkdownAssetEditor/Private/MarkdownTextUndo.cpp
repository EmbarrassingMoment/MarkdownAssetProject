// Copyright (c) 2026 Kurorekishi (EmbarrassingMoment).

#include "MarkdownTextUndo.h"

bool FMarkdownTypingUndoGroup::CanJoin(const FGuid& TopTransactionId, double Now) const
{
	return StepTransactionId.IsValid()
		&& StepTransactionId == TopTransactionId
		&& Now - LastEditTime < IdleSeconds
		&& Now - StepStartTime < MaxSeconds;
}

void FMarkdownTypingUndoGroup::Start(const FGuid& TransactionId, double Now)
{
	StepTransactionId = TransactionId;
	StepStartTime = Now;
	LastEditTime = Now;
}

void FMarkdownTypingUndoGroup::Join(double Now)
{
	LastEditTime = Now;
}

void FMarkdownTypingUndoGroup::Break()
{
	StepTransactionId.Invalidate();
}

int32 MarkdownTextUndo::FindCursorOffsetAfterChange(const FString& OldText, const FString& NewText)
{
	const int32 MaxCommon = FMath::Min(OldText.Len(), NewText.Len());

	int32 Prefix = 0;
	while (Prefix < MaxCommon && OldText[Prefix] == NewText[Prefix])
	{
		++Prefix;
	}

	// The common suffix must not overlap the common prefix in either text.
	int32 Suffix = 0;
	while (Suffix < MaxCommon - Prefix
		&& OldText[OldText.Len() - 1 - Suffix] == NewText[NewText.Len() - 1 - Suffix])
	{
		++Suffix;
	}

	return NewText.Len() - Suffix;
}
