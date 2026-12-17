/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */


#include "CreatorOnboarding/Widgets/SModioUGCCreatorOnboardingWindow.h"
#include "SlateOptMacros.h"
#include "UGCTemplates/UGCTemplateSettings.h"
#include "Widgets/SModioCategoryTileWidget.h"
#include "Widgets/SModioCategorySelectorWidget.h"
#include "Widgets/SModioThumbnailTileWidget.h"
#include "Widgets/Views/STileView.h"
#include "Widgets/ThumbnailListProvider.h"
#include "Widgets/SModioThumbnailSelectorWidget.h"
#include "ModioEditor.h"
#include "Engine/Texture2D.h"
#include "Slate/DeferredCleanupSlateBrush.h"
#include "Widgets/Input/SButton.h"

#define LOCTEXT_NAMESPACE "ModioUGCCreatorOnboardingWidget"

BEGIN_SLATE_FUNCTION_BUILD_OPTIMIZATION
void SModioUGCCreatorOnboardingWindow::Construct(const FArguments& InArgs)
{
	HeaderBackgroundBrush = new FSlateBrush();
	HeaderBackgroundBrush->TintColor = FLinearColor(0.025f, 0.025f, 0.025f, 1.f);
	HeaderBackgroundBrush->SetImageSize(FVector2D(64.f, 64.f));

	Categories = ConvertToOptionsSource(InArgs._Categories);
	ThumbnailListProvider = InArgs._ThumbnailListProvider;
	ButtonText = InArgs._ButtonText;

	float FillAdjust = (Categories.Num() > 0 ? 0.0f : 1.0f);

	TSharedRef<SWidget> DetailsWidget = CreateDetailsWidget(); //This needs to be created before the thumbnails widget

	ChildSlot
	[
		SNew(SVerticalBox)
		+SVerticalBox::Slot()
		[
			SNew(SVerticalBox)
			+SVerticalBox::Slot()
			.FillHeight(4.0f)
			[
				SNew(SBox)
				[
					SNew(SHorizontalBox)
					+SHorizontalBox::Slot()
					.Padding(0.0f, 0.0f, 2.0f, 4.0f)
					.FillWidth(1.0f - FillAdjust)
					[
						SNew(SOverlay)
						+SOverlay::Slot()
						.HAlign(HAlign_Fill)
						.VAlign(VAlign_Fill)
						[
							SNew(SImage)
							.Image(HeaderBackgroundBrush)
						]
						+SOverlay::Slot()
						[
							// Categories
							CreateCatergoriesWidget()
						]
					]
					+SHorizontalBox::Slot()
					.Padding(2.0f, 0.0f, 2.0f, 4.0f)
					.FillWidth(1.0f + FillAdjust)
					[
						SNew(SOverlay)
						+SOverlay::Slot()
						.HAlign(HAlign_Fill)
						.VAlign(VAlign_Fill)
						[
							SNew(SImage)
							.Image(HeaderBackgroundBrush)
						]
						+SOverlay::Slot()
						[
							// Templates
							CreateThumbnailsWidget()
						]
					]
					+SHorizontalBox::Slot()
					.Padding(2.0f, 0.0f, 0.0f, 4.0f)
					.FillWidth(1.0f)
					[
						// Details
						DetailsWidget
					]
				]
			]
			+SVerticalBox::Slot()
			.FillHeight(0.5f)
			[
				CreateOptionsWidget()
			]
		]
	].Padding(8.0f);
	
}
END_SLATE_FUNCTION_BUILD_OPTIMIZATION

TSharedRef<SWidget> SModioUGCCreatorOnboardingWindow::CreateCatergoriesWidget()
{
	return SNew(SModioCategorySelectorWidget)
		.CategoryViews(Categories)
		.OnCategorySelected(this, &SModioUGCCreatorOnboardingWindow::OnCategorySelected);
}

TSharedRef<SWidget> SModioUGCCreatorOnboardingWindow::CreateThumbnailsWidget()
{
	TArray<FThumbnailData> ThumbnailData;
	bool bSuccess = IThumbnailListProvider::Execute_GetThumbnailData(ThumbnailListProvider.GetObject(), ThumbnailData, "");

	FilteredThumbnailOptions = ConvertToOptionsSource(ThumbnailData);

	return SAssignNew(ThumbnailSelector, SModioThumbnailSelectorWidget)
		.ThumbnailData(FilteredThumbnailOptions)
		.OnThumbnailSelected(this, &SModioUGCCreatorOnboardingWindow::UpdateDetailPanel)
		.Rows(4);
}

TSharedRef<SWidget> SModioUGCCreatorOnboardingWindow::CreateDetailsWidget()
{
	auto BoldFont = FCoreStyle::GetDefaultFontStyle("Bold", 14);

	return SNew(SOverlay)
		+SOverlay::Slot()
		[
			SNew(SBox)
			.Padding(8.0f)
			[
				SNew(SVerticalBox)
				+SVerticalBox::Slot()
				.Padding(8.0f)
				.SizeParam(FAuto())
				.AutoHeight()
				[
					//TODO: Set size/aspect ratio
					SAssignNew(DetailsImage, SImage)
				] 
				+SVerticalBox::Slot()
				.SizeParam(FAuto())
				[
					SAssignNew(DetailsTitle, STextBlock)
					.Font(BoldFont)
				]
				+SVerticalBox::Slot()
				.SizeParam(FAuto())
				[
					SAssignNew(DetailsSubtitle, STextBlock)
				]
				+SVerticalBox::Slot()				
				.Padding(0.0f, 10.0f)
				.SizeParam(FAuto())
				[
					//TODO: Wrap in scroll box
					SAssignNew(DetailsDescription, STextBlock)
				]
			]
		];
}

TSharedRef<SWidget> SModioUGCCreatorOnboardingWindow::CreateOptionsWidget()
{
	return SNew(SOverlay)
		+SOverlay::Slot()
		[
			SNew(SVerticalBox) 
			+SVerticalBox::Slot()
			.HAlign(HAlign_Right)
			.AutoHeight()
			[
				SNew(SHorizontalBox)
				+SHorizontalBox::Slot()
				.VAlign(VAlign_Center)
				.Padding(8.0f)
				.AutoWidth()
				[
					SNew(SBox)
					[
						SNew(SButton)
						.IsEnabled_Lambda([this]() { return ThumbnailSelector->HasSelection();})
						.Text(ButtonText)
						.OnClicked(this, &SModioUGCCreatorOnboardingWindow::OnConfirmClicked)
					]
				]
			]
		];
}

FReply SModioUGCCreatorOnboardingWindow::OnConfirmClicked()
{
	if (ThumbnailListProvider.GetObject() == nullptr)
	{
		return FReply::Unhandled();
	}

	TSharedPtr<FThumbnailData> SelectedThumbnail = ThumbnailSelector->GetSelection();

	if (SelectedThumbnail == nullptr)
	{
		return FReply::Unhandled();
	}

	IThumbnailListProvider::Execute_Execute(ThumbnailListProvider.GetObject(), *SelectedThumbnail);

	return FReply::Handled();
}

void SModioUGCCreatorOnboardingWindow::OnCategorySelected(FString Category)
{
	TArray<FThumbnailData> ThumbnailData;
	bool bSuccess = IThumbnailListProvider::Execute_GetThumbnailData(ThumbnailListProvider.GetObject(), ThumbnailData, "");
	
	if (Category.IsEmpty())
	{
		FilteredThumbnailOptions = ConvertToOptionsSource(ThumbnailData);
	}
	else
	{
		FilteredThumbnailOptions = ConvertToOptionsSource(
			ThumbnailData.FilterByPredicate([Category](const FThumbnailData& Key) -> bool {
				return Key.Category.Equals(Category);
			}));
	}

	ThumbnailSelector->SetThumbnails(FilteredThumbnailOptions);
}

void SModioUGCCreatorOnboardingWindow::UpdateDetailPanel(const TSharedPtr<FThumbnailData> ThumbnailDataPtr)
{
	TObjectPtr<UTexture2D> DetailsImageTexture = (ThumbnailDataPtr != nullptr ? ThumbnailDataPtr->Image : nullptr);
	DetailsImageBrush = FDeferredCleanupSlateBrush::CreateBrush(DetailsImageTexture, FVector2D(128.0f, 128.0f)).ToSharedPtr();
	FText Title = (ThumbnailDataPtr != nullptr ? ThumbnailDataPtr->Title : FText::GetEmpty());
	FText Subtitle = (ThumbnailDataPtr != nullptr ? ThumbnailDataPtr->Subtitle : FText::GetEmpty());
	FText Description = (ThumbnailDataPtr != nullptr ? ThumbnailDataPtr->Description : FText::GetEmpty());
	FString ID = (ThumbnailDataPtr != nullptr ? ThumbnailDataPtr->ID : FString());

	if (DetailsTitle != nullptr)
	{
		DetailsTitle->SetText(Title);
	}

	if (DetailsSubtitle != nullptr)
	{
		DetailsSubtitle->SetText(Subtitle);
	}

	if (DetailsDescription != nullptr)
	{
		DetailsDescription->SetText(Description);
	}

	if (DetailsImage != nullptr)
	{
		FSlateBrush* ImageBrush = nullptr;
		if (DetailsImageTexture != nullptr)
		{
			ImageBrush = const_cast<FSlateBrush*>(DetailsImageBrush->GetSlateBrush());
		}
		else
		{
			FModioEditor& EditorContext = FModuleManager::LoadModuleChecked<FModioEditor>("ModioEditor");
			FString Key = "Thumb_" + ID;
			if (FSlateDynamicImageBrush** LogoBrushPtr = EditorContext.TexturePool.Find(Key))
			{
				ImageBrush = *LogoBrushPtr;
				ImageBrush->SetImageSize(FVector2D(320, 180));
			}
		}

		DetailsImage->SetImage(ImageBrush);

	}
}

#undef LOCTEXT_NAMESPACE