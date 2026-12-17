/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/ThumbnailListProvider.h"
#include "Widgets/Views/STileView.h"

DECLARE_DELEGATE_OneParam(FOnThumbnailSelected, TSharedPtr<FThumbnailData>);

/**
 * 
 */
class MODIOUGCEDITOR_API SModioThumbnailSelectorWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SModioThumbnailSelectorWidget)
	{}
	SLATE_ARGUMENT(TArray<TSharedPtr<FThumbnailData>>, ThumbnailData)
	SLATE_ARGUMENT_DEFAULT(int32, Rows) { 1 };
	SLATE_ARGUMENT_DEFAULT(bool, MakeDefaultSelection) { true };
	SLATE_EVENT(FOnThumbnailSelected, OnThumbnailSelected)
	SLATE_END_ARGS()

	/** Constructs this widget with InArgs */
	void Construct(const FArguments& InArgs);

	void SetThumbnails(TArray<TSharedPtr<FThumbnailData>> NewThumbnailData);
	
	bool HasSelection() const;
	TSharedPtr<FThumbnailData> GetSelection();

private:

	void SetDefaultSelection();
	void OnThumbnailSelectionChanged(TSharedPtr<FThumbnailData> Item, ESelectInfo::Type SelectInfo);

private:

	bool bMakeDefaultSelection;
	FOnThumbnailSelected OnThumbnailSelected;
	TArray<TSharedPtr<FThumbnailData>> ThumbnailOptions;

	TSharedPtr<STileView<TSharedPtr<FThumbnailData>>> ThumbnailView;
};
