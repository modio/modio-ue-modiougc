/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */


#include "CreatorOnboarding/Widgets/SModioUGCCreatorGettingStarted.h"
#include "SlateOptMacros.h"
#include "Widgets/SModioThumbnailSelectorWidget.h"
#include "Widgets/Layout/SScrollBox.h"
#include "ModioSubsystem.h"
#include "Types/ModioGuideInfoList.h"
#include "Misc/Optional.h"
#include "Widgets/Images/SThrobber.h"
#include "UGC/UGCSubsystem.h"
#include "CreatorOnboarding/Widgets/SModioUGCCreatorOnboardingWindow.h"
#include "WindowManager.h"
#include "Libraries/ModioSDKLibrary.h"
#include "Types/ModioGameInfo.h"
#include "ModioEditor.h"
#include "Engine/Engine.h"
#include "Styling/StyleColors.h"
#include "Widgets/Input/SButton.h"

#define LOCTEXT_NAMESPACE "ModioUGCCreatorGettingStartedWidget"

BEGIN_SLATE_FUNCTION_BUILD_OPTIMIZATION
void SModioUGCCreatorGettingStarted::Construct(const FArguments& InArgs)
{
	OnActionTriggered = InArgs._OnActionTriggered;

	FModioEditor& EditorContext = FModuleManager::LoadModuleChecked<FModioEditor>("ModioEditor");
	TArray<FModioEditorRecentUgc> RecentUGC = EditorContext.GetUgcContext().GetRecentUgc();
	RecentUGCThumbnailProvider = TScriptInterface<IThumbnailListProvider>(UModioRecentUGCThumbnailListProvider::Create(RecentUGC));

	if (UModioSubsystem* Subsystem = GEngine->GetEngineSubsystem<UModioSubsystem>())
	{
		FModioFilterParams FilterParams;
		Subsystem->ListAllGuidesAsync(FilterParams, 
			FOnListGuidesDelegateFast::CreateLambda([this, WeakThis = AsWeak()](FModioErrorCode ErrorCode,
																			 TOptional<FModioGuideInfoList> GuideInfoList)
				{
					if (!WeakThis.IsValid())
					{
						return;
					}
					if (GuideInfoList.IsSet() && GuidesSection.IsValid())
					{
						GuidesThumbnailProvider = TScriptInterface<IThumbnailListProvider>(UModioGuideThumbnailListProvider::Create(*GuideInfoList));
						GuidesSection->SetProvider(GuidesThumbnailProvider);
					}
				}
			)
		);
	}

	RecentUGCSection = CreateSection(LOCTEXT("ModioUGCCreateorGettingStartedRecentUGCTitle", "Recent UGC"), RecentUGCThumbnailProvider).ToSharedPtr();
	GuidesSection = CreateSection(LOCTEXT("ModioUGCCreateorGettingStartedGuidesTitle", "Guides"), GuidesThumbnailProvider).ToSharedPtr();
	
	RecentUGCSection->AddAction(LOCTEXT("ModioUGCCreatorGettingStartedNewUGCLabel", "New UGC"), SModioUGCGettingStartedSection::FOnActionSelected::CreateSP(this, &SModioUGCCreatorGettingStarted::ShowNewUGC));
	RecentUGCSection->AddAction(LOCTEXT("ModioUGCCreatorGettingStartedShowAllLabel", "Show All"), SModioUGCGettingStartedSection::FOnActionSelected::CreateSP(this, &SModioUGCCreatorGettingStarted::ShowAllUGC));
	GuidesSection->AddAction(LOCTEXT("ModioUGCCreatorGettingStartedShowAllLabel", "Show All"), SModioUGCGettingStartedSection::FOnActionSelected::CreateSP(this, &SModioUGCCreatorGettingStarted::ShowAllGuides));

	ChildSlot
	[
		SNew(SOverlay)
		+SOverlay::Slot()
		[
			SNew(SVerticalBox)
			+SVerticalBox::Slot()
			.AutoHeight()
			.Padding(8.0f)
			[
				//Recent
				SAssignNew(UGCBox, SBox)
				[
					RecentUGCSection.ToSharedRef()
				]
			]
			+SVerticalBox::Slot()
			.AutoHeight()
			.Padding(8.0f)
			[
				//Guides
				SAssignNew(GuidesBox, SBox)
				[
					GuidesSection.ToSharedRef()
				]
			]
		]
	];
	
}

TSharedRef<SModioUGCCreatorGettingStarted::SModioUGCGettingStartedSection> SModioUGCCreatorGettingStarted::CreateSection(FText Title, TScriptInterface<IThumbnailListProvider> ThumbnailProvider)
{
	return SNew(SModioUGCGettingStartedSection).Title(Title).ThumbnailProvider(ThumbnailProvider);
}


FReply SModioUGCCreatorGettingStarted::ShowAllGuides()
{
	OnActionTriggered.ExecuteIfBound(SHOW_ALL_GUIDES);

	return FReply::Handled();
}

FReply SModioUGCCreatorGettingStarted::ShowAllUGC() 
{
	OnActionTriggered.ExecuteIfBound(SHOW_ALL_UGC);

	return FReply::Handled();
}

FReply SModioUGCCreatorGettingStarted::ShowNewUGC()
{
	OnActionTriggered.ExecuteIfBound(NEW_UGC);

	return FReply::Handled();
}

void SModioUGCCreatorGettingStarted::SModioUGCGettingStartedSection::Construct(const FArguments& InArgs) 
{
	ThumbnailProvider = InArgs._ThumbnailProvider;

	ChildSlot
	[
		SNew(SBox)
		[
			SNew(SVerticalBox)
			+SVerticalBox::Slot()
			.AutoHeight()
			[
				SNew(SHorizontalBox)
				+SHorizontalBox::Slot()
				.Padding(8.0f)
				[
					SAssignNew(TitleTextBlock, STextBlock)
					.Text(InArgs._Title)
					.Font(FCoreStyle::GetDefaultFontStyle("Bold", 14))
				]
				+SHorizontalBox::Slot()
				.HAlign(HAlign_Right)
				.AutoWidth()
				[
					SNew(SBox)
					[
						SAssignNew(ActionsBox, SHorizontalBox)
					]
				]
			]
			+SVerticalBox::Slot()
			.AutoHeight()
			[
				SNew(SOverlay)
				+SOverlay::Slot()
				[
					// background
					SNew(SImage).ColorAndOpacity(FSlateColor(EStyleColor::Background))
				]
				+SOverlay::Slot()
				[
					SAssignNew(ContentBox, SBox)
					[
						GetContent()
					]
				]
			]
		]
	];
}

void SModioUGCCreatorGettingStarted::SModioUGCGettingStartedSection::SetProvider(TScriptInterface<IThumbnailListProvider> InThumbnailProvider)
{
	ThumbnailProvider = InThumbnailProvider;
	Refresh();
}

void SModioUGCCreatorGettingStarted::SModioUGCGettingStartedSection::AddAction(FText Label, FOnActionSelected OnActionSelected)
{
	ActionsBox->AddSlot()
	.AutoWidth()
	.Padding(8.0f)
	[
		SNew(SButton)
		.Text(Label)
		.OnClicked(OnActionSelected)
	];
}

void SModioUGCCreatorGettingStarted::SModioUGCGettingStartedSection::Refresh()
{
	ContentBox->SetContent(GetContent());
}

void SModioUGCCreatorGettingStarted::SModioUGCGettingStartedSection::OnThumbnailSelectionChanged(TSharedPtr<FThumbnailData> Item)
{
	if (ThumbnailProvider == nullptr)
	{
		return;
	}

	IThumbnailListProvider::Execute_Execute(ThumbnailProvider.GetObject(), *Item);
}

TSharedRef<SWidget> SModioUGCCreatorGettingStarted::SModioUGCGettingStartedSection::GetContent()
{
	if (ThumbnailProvider == nullptr)
	{
		return CreateLoadingContent();
	}

	TArray<FThumbnailData> ThumbnailData;
	IThumbnailListProvider::Execute_GetThumbnailData(ThumbnailProvider.GetObject(), ThumbnailData, "");
	if (ThumbnailData.Num() > 0)
	{
		return CreateThumbnailContent(ThumbnailData);
	}

	return CreateEmptyContent();
}

TSharedRef<SWidget> SModioUGCCreatorGettingStarted::SModioUGCGettingStartedSection::CreateEmptyContent()
{
	return	SNew(SOverlay) 
			+SOverlay::Slot()
			.HAlign(HAlign_Center)
			.VAlign(VAlign_Center)
			[
				SNew(STextBlock)
				.Text(LOCTEXT("ModioUGCGettingStartedSectionNoContent", "No content available"))
			];
}

TSharedRef<SWidget> SModioUGCCreatorGettingStarted::SModioUGCGettingStartedSection::CreateLoadingContent()
{
	return	SNew(SOverlay)
			+SOverlay::Slot()
			.HAlign(HAlign_Center)
			.VAlign(VAlign_Center)
			[
				SNew(SThrobber)
			];
}

TSharedRef<SWidget> SModioUGCCreatorGettingStarted::SModioUGCGettingStartedSection::CreateThumbnailContent(TArray<FThumbnailData> ThumbnailData)
{
	TArray<TSharedPtr<FThumbnailData>> ThumbnailDataSource;
	for (FThumbnailData& Thumbnail : ThumbnailData)
	{
		ThumbnailDataSource.Add(MakeShareable(new FThumbnailData(Thumbnail)));
	}

	return	SNew(SScrollBox)
			.Orientation(Orient_Horizontal)
			+SScrollBox::Slot()
			.AutoSize()
			[
				SNew(SModioThumbnailSelectorWidget)
				.Rows(1)
				.OnThumbnailSelected(this, &SModioUGCCreatorGettingStarted::SModioUGCGettingStartedSection::OnThumbnailSelectionChanged)
				.ThumbnailData(ThumbnailDataSource)
				.MakeDefaultSelection(false)
			];
}
END_SLATE_FUNCTION_BUILD_OPTIMIZATION

#undef LOCTEXT_NAMESPACE