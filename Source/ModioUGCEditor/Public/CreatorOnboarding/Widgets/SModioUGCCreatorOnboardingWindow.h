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
#include "UGCTemplates/UGCTemplateSettings.h"
#include "Widgets/ThumbnailListProvider.h"
#include "Slate/DeferredCleanupSlateBrush.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "ModioUGCCreatorOnboardingWidget"

/**
 * 
 */
class MODIOUGCEDITOR_API SModioUGCCreatorOnboardingWindow : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SModioUGCCreatorOnboardingWindow)
	{}
	SLATE_ARGUMENT(TArray<FUGCTemplateCategoryView>, Categories)
	SLATE_ARGUMENT(TScriptInterface<IThumbnailListProvider>, ThumbnailListProvider)
	SLATE_ARGUMENT_DEFAULT(FText, ButtonText) { LOCTEXT("UGCCreatorOnboardingWindowSelectLabel", "Select") };
	SLATE_END_ARGS()

	/** Constructs this widget with InArgs */
	void Construct(const FArguments& InArgs);

private:

	TSharedRef<SWidget> CreateCatergoriesWidget();
	TSharedRef<SWidget> CreateThumbnailsWidget();
	TSharedRef<SWidget> CreateDetailsWidget();
	TSharedRef<SWidget> CreateOptionsWidget();

	FReply OnConfirmClicked();

	void OnCategorySelected(FString Category);

	void UpdateDetailPanel(const TSharedPtr<FThumbnailData> ThumbnailDataPtr);

private:

	FText ButtonText;
	TArray<TSharedPtr<FUGCTemplateCategoryView>> Categories;
	TArray<TSharedPtr<FThumbnailData>> FilteredThumbnailOptions;
	TScriptInterface<IThumbnailListProvider> ThumbnailListProvider;

	TSharedPtr<class SModioThumbnailSelectorWidget> ThumbnailSelector = nullptr;
	TSharedPtr<SImage> DetailsImage = nullptr;
	TSharedPtr<STextBlock> DetailsTitle = nullptr;
	TSharedPtr<STextBlock> DetailsSubtitle = nullptr;
	TSharedPtr<STextBlock> DetailsDescription = nullptr;
	

	FSlateBrush* HeaderBackgroundBrush = nullptr;
	TSharedPtr<FDeferredCleanupSlateBrush> DetailsImageBrush = nullptr;

	template<typename T>
	TArray<TSharedPtr<T>> ConvertToOptionsSource(TArray<T> Options)
	{
		TArray<TSharedPtr<T>> Source;
		for (auto& Option : Options)
		{
			Source.Add(MakeShareable(new T(Option)));
		}
		return Source;
	}
};

#undef LOCTEXT_NAMESPACE