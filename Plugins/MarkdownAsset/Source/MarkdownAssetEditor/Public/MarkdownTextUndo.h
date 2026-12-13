// Copyright (c) 2026 Kurorekishi (EmbarrassingMoment).

#pragma once

#include "CoreMinimal.h"
#include "Misc/Guid.h"

/**
 * Decides which edits in the Markdown editor share one undo step.
 *
 * Every step is an editor transaction. The step's first edit records the text from
 * before the step (UObject::Modify); edits that join the step change the asset
 * without a transaction of their own. Undo restores the text from before the whole
 * step, and Redo restores the text the asset held when the step was undone, so a
 * burst of typing is undone and redone as one step.
 */
class FMarkdownTypingUndoGroup
{
public:
	/** A pause in typing at least this long (seconds) starts a new undo step. */
	static constexpr double IdleSeconds = 1.0;

	/** One step never spans more than this many seconds of continuous typing. */
	static constexpr double MaxSeconds = 10.0;

	/**
	 * Whether an edit made at Now can join the current step. TopTransactionId is the
	 * transaction Undo would revert next: once that is no longer the step's own
	 * (another edit was recorded, or the step was undone), the edit starts a new step.
	 */
	bool CanJoin(const FGuid& TopTransactionId, double Now) const;

	/** Begins a step whose transaction, TransactionId, was recorded for the edit made at Now. */
	void Start(const FGuid& TransactionId, double Now);

	/** Records that the edit made at Now joined the current step. */
	void Join(double Now);

	/** Ends the current step, so the next edit starts a new one. */
	void Break();

private:
	/** Transaction of the current step; invalid when there is none. */
	FGuid StepTransactionId;
	/** When the current step's first edit was made. */
	double StepStartTime = 0.0;
	/** When the current step's latest edit was made. */
	double LastEditTime = 0.0;
};

namespace MarkdownTextUndo
{
	/**
	 * Where the cursor goes after Undo / Redo replaced OldText with NewText: the end of
	 * the changed range in NewText, i.e. after text that came back, or where text was
	 * removed. Returns a character offset into NewText.
	 */
	int32 FindCursorOffsetAfterChange(const FString& OldText, const FString& NewText);
}
