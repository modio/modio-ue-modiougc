/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */


#include "Widgets/SModioCategoryTileWidget.h"
#include "SlateOptMacros.h"
#include "Engine/Texture2D.h"
#include "Slate/DeferredCleanupSlateBrush.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

BEGIN_SLATE_FUNCTION_BUILD_OPTIMIZATION
void SModioCategoryTileWidget::Construct(const FArguments& InArgs)
{
	CategoryView = InArgs._CategoryView;

	GenerateImageBrush();

	ChildSlot
	[
		SNew(SOverlay)
		+SOverlay::Slot()
		.Padding(2.0f)
		[
			SNew(SBox)
			.HeightOverride(64.0f)
			[
				SNew(SOverlay)
				+SOverlay::Slot()
				[
					SNew(SImage)
					.Image(BackgroundBrush->GetSlateBrush())
				]
				+SOverlay::Slot()
				.VAlign(VAlign_Bottom)
				.Padding(5.0f)
				[
					SNew(STextBlock)
					.Text(CategoryView->DisplayName)
					.ShadowOffset(FVector2D(1, 1))
					.ShadowColorAndOpacity(FLinearColor(0, 0, 0, .75))
					.Visibility(EVisibility::HitTestInvisible)
				]
			]
		]
	];
	
}
END_SLATE_FUNCTION_BUILD_OPTIMIZATION

void SModioCategoryTileWidget::GenerateImageBrush()
{
	UTexture2D* Image = TSoftObjectPtr<UTexture2D>(CategoryView->Image).LoadSynchronous();
	BackgroundBrush = FDeferredCleanupSlateBrush::CreateBrush(Image, FVector2D(64, 64)).ToSharedPtr();

	FSlateBrush* Brush = const_cast<FSlateBrush*>(BackgroundBrush->GetSlateBrush());
	Brush->DrawAs = ESlateBrushDrawType::RoundedBox;
	Brush->OutlineSettings.RoundingType = ESlateBrushRoundingType::FixedRadius;
	Brush->OutlineSettings.CornerRadii = FVector4(4.0f, 4.0f, 4.0f, 4.0f);
}