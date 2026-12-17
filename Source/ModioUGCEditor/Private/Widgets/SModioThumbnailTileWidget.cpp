/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */


#include "Widgets/SModioThumbnailTileWidget.h"
#include "SlateOptMacros.h"
#include "Brushes/SlateDynamicImageBrush.h"
#include "Engine/Texture2D.h"
#include "Slate/DeferredCleanupSlateBrush.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Images/SThrobber.h"
#include "ModioEditor.h"

const FVector2D ThumbnailSize = FVector2D(128.f, 96.f);
const FVector2D ThumbnailBrushSize = FVector2D(320.f, 180.f);
const float TextAreaSize = 60.0f;

float SModioThumbnailTileWidget::TileWidth()
{
	return ThumbnailSize.X;
}

float SModioThumbnailTileWidget::TileHeight()
{
	return ThumbnailSize.Y + TextAreaSize;
}

BEGIN_SLATE_FUNCTION_BUILD_OPTIMIZATION
void SModioThumbnailTileWidget::Construct(const FArguments& InArgs)
{
	ID = InArgs._ThumbnailData.ID;
	Title = InArgs._ThumbnailData.Title;
	Description = InArgs._ThumbnailData.Description;
	Thumbnail = InArgs._ThumbnailData.Image;
	URL = InArgs._ThumbnailData.URL;

	BackgroundBrush = new FSlateBrush();
	BackgroundBrush->TintColor = FLinearColor(0.05f, 0.05f, 0.05f, 1.f);
	BackgroundBrush->DrawAs = ESlateBrushDrawType::RoundedBox;
	BackgroundBrush->OutlineSettings.CornerRadii = FVector4(4.0f);
	BackgroundBrush->OutlineSettings.RoundingType = ESlateBrushRoundingType::FixedRadius;

	ChildSlot
	[
		SNew(SOverlay)
		+SOverlay::Slot()
		[
			SNew(SImage)
			.Image(BackgroundBrush)
		]
		+SOverlay::Slot()
		[
			SNew(SVerticalBox)
			+SVerticalBox::Slot()
			.AutoHeight()
			[
				SAssignNew(ImageBox, SBox)
				.WidthOverride(ThumbnailSize.X)
				.HeightOverride(ThumbnailSize.Y)
				.HAlign(HAlign_Center)
				.VAlign(VAlign_Center)
				[
					GetDefaultContent()
				]
			]
			+SVerticalBox::Slot()
			.AutoHeight()
			[
				SNew(SBox)
				.HeightOverride(TextAreaSize)
				.VAlign(VAlign_Top)
				.Padding(5.0f)
				[
					SNew(STextBlock)
					.Text(Title)
				]
			]
		]
	];
	
	if (Thumbnail != nullptr)
	{
		ThumbnailBrush = FDeferredCleanupSlateBrush::CreateBrush(Thumbnail, ThumbnailSize).ToSharedPtr();
		ImageBox->SetContent(SNew(SImage).Image(ThumbnailBrush->GetSlateBrush()));
	}
	else if (InArgs._ThumbnailData.ImageBrush != nullptr)
	{
		ImageBrush = InArgs._ThumbnailData.ImageBrush;
		ImageBox->SetContent(SNew(SImage).Image(ImageBrush.Get()));
	}
	else if (!InArgs._ThumbnailData.URL.IsEmpty())
	{
		ImageBox->SetContent(GetLoadingContent());
		LoadThumbnailURL(URL, ThumbnailBrushSize);
	}
}

void SModioThumbnailTileWidget::LoadThumbnailURL(FString InURL, FVector2D InSize)
{
	FModioEditor& EditorContext = FModuleManager::LoadModuleChecked<FModioEditor>("ModioEditor");

	const FString ImagePath = EditorContext.ResourcesPath + "Downloaded/" + "Thumb_" + ID + ".png";
	const FString Key = FPaths::GetBaseFilename(ImagePath);

	if (!EditorContext.TexturePool.Contains(Key) && FPaths::FileExists(ImagePath))
	{
		EditorContext.TexturePool.Add(Key, new FSlateDynamicImageBrush(FName(*ImagePath), InSize));
	}

	if (EditorContext.TexturePool.Contains(Key))
	{
		ImageBox->SetContent(GetImageContent(Key));
		return;
	}

	TWeakPtr<SModioThumbnailTileWidget> WeakWidget = SharedThis(this);
	EditorContext.DownloadImage(InURL, InSize, ImagePath, [WeakWidget, Key](bool bSuccess) {
		TSharedPtr<SModioThumbnailTileWidget> This = WeakWidget.Pin();
		if (!This.IsValid())
		{
			return;
		}

		if (bSuccess)
		{
			This->ImageBox->SetContent(This->GetImageContent(Key));
		}
		else
		{
			This->ImageBox->SetContent(This->GetDefaultContent());
		}
	});
}

TSharedRef<SWidget> SModioThumbnailTileWidget::GetLoadingContent()
{
	return SNew(SThrobber);
}

TSharedRef<SWidget> SModioThumbnailTileWidget::GetImageContent(FString Key)
{
	FModioEditor& EditorContext = FModuleManager::LoadModuleChecked<FModioEditor>("ModioEditor");
	if (FSlateDynamicImageBrush** LogoBrushPtr = EditorContext.TexturePool.Find(Key))
	{
		(*LogoBrushPtr)->SetImageSize(ThumbnailBrushSize);
		return SNew(SImage).Image(*LogoBrushPtr);
	}
	
	return GetDefaultContent();
}

TSharedRef<SWidget> SModioThumbnailTileWidget::GetDefaultContent()
{
	// TODO: Fallback image
	return SNew(SThrobber);
}
END_SLATE_FUNCTION_BUILD_OPTIMIZATION