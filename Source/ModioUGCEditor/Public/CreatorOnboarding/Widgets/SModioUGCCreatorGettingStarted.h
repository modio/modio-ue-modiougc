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
#include "Widgets/Images/SImage.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/ThumbnailListProvider.h"
#include "Delegates/DelegateCombinations.h"

DECLARE_DELEGATE_OneParam(FOnActionTriggered, int32);

/**
 * 
 */
class MODIOUGCEDITOR_API SModioUGCCreatorGettingStarted : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SModioUGCCreatorGettingStarted)
	{}
	SLATE_EVENT(FOnActionTriggered, OnActionTriggered)
	SLATE_END_ARGS()

	/** Constructs this widget with InArgs */
	void Construct(const FArguments& InArgs);

	static constexpr int32 NEW_UGC			= 0;
	static constexpr int32 SHOW_ALL_UGC		= 1;
	static constexpr int32 SHOW_ALL_GUIDES	= 2;

private:

	class SModioUGCGettingStartedSection : public SCompoundWidget
	{
	public:

		SLATE_BEGIN_ARGS(SModioUGCGettingStartedSection)
		{}
		SLATE_ARGUMENT_DEFAULT(FText, Title) { FText::FromString("Title") };
		SLATE_ARGUMENT_DEFAULT(TScriptInterface<IThumbnailListProvider>, ThumbnailProvider) { nullptr };
		SLATE_END_ARGS()

		/** Constructs this widget with InArgs */
		void Construct(const FArguments& InArgs);

		DECLARE_DELEGATE_RetVal(FReply, FOnActionSelected);

		void SetProvider(TScriptInterface<IThumbnailListProvider> InThumbnailProvider);
		void AddAction(FText Label, FOnActionSelected OnActionSelected);

		void Refresh();

	private:

		void OnThumbnailSelectionChanged(TSharedPtr<FThumbnailData> Item);

		TSharedRef<SWidget> GetContent();
		TSharedRef<SWidget> CreateEmptyContent();
		TSharedRef<SWidget> CreateLoadingContent();
		TSharedRef<SWidget> CreateThumbnailContent(TArray<FThumbnailData> ThumbnailData);

		TSharedPtr<SBox> ContentBox = nullptr;
		TSharedPtr<STextBlock> TitleTextBlock = nullptr;
		TSharedPtr<SHorizontalBox> ActionsBox = nullptr;

		TScriptInterface<IThumbnailListProvider> ThumbnailProvider = nullptr;

	};

	TSharedRef<SModioUGCGettingStartedSection> CreateSection(FText Title, TScriptInterface<IThumbnailListProvider> ThumbnailProvider);

	FReply ShowAllGuides();
	FReply ShowAllUGC();
	FReply ShowNewUGC();

private:

	FOnActionTriggered OnActionTriggered;

	TSharedPtr<SModioUGCGettingStartedSection> RecentUGCSection = nullptr;
	TSharedPtr<SModioUGCGettingStartedSection> GuidesSection = nullptr;

	TSharedPtr<SBox> UGCBox = nullptr;
	TSharedPtr<SBox> GuidesBox = nullptr;

	TScriptInterface<IThumbnailListProvider> RecentUGCThumbnailProvider = nullptr;
	TScriptInterface<IThumbnailListProvider> GuidesThumbnailProvider = nullptr;

	//Header
	TSharedPtr<SImage> HeaderImage = nullptr;
	TSharedPtr<STextBlock> HeaderTitle = nullptr;
	TSharedPtr<STextBlock> HeaderDescription = nullptr;


};
