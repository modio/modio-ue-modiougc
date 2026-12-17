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
#include "Widgets/Layout/SBox.h"
#include "Brushes/SlateDynamicImageBrush.h"
#include "Slate/DeferredCleanupSlateBrush.h"
#include "ThumbnailListProvider.h"

/**
 * 
 */
class MODIOUGCEDITOR_API SModioThumbnailTileWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SModioThumbnailTileWidget)
	{}
	SLATE_ARGUMENT(FThumbnailData, ThumbnailData)
	SLATE_END_ARGS()

	/** Constructs this widget with InArgs */
	void Construct(const FArguments& InArgs);

	static float TileWidth();
	static float TileHeight();

private:

	void LoadThumbnailURL(FString URL, FVector2D Size);

	TSharedRef<SWidget> GetLoadingContent();
	TSharedRef<SWidget> GetImageContent(FString Key);
	TSharedRef<SWidget> GetDefaultContent();

private:

	TSharedPtr<SBox> ImageBox = nullptr;

	FSlateBrush* BackgroundBrush = nullptr;
	TSharedPtr<FDeferredCleanupSlateBrush> ThumbnailBrush = nullptr;
	TSharedPtr<FSlateDynamicImageBrush> ImageBrush = nullptr;

	FString ID;
	FText Title;
	FText Description;
	TObjectPtr<UTexture2D> Thumbnail = nullptr;
	FString URL;
};
