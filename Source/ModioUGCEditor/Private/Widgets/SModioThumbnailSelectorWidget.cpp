/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */


#include "Widgets/SModioThumbnailSelectorWidget.h"
#include "SlateOptMacros.h"
#include "Widgets/ThumbnailListProvider.h"
#include "Widgets/Views/STileView.h"
#include "Widgets/SModioThumbnailTileWidget.h"

BEGIN_SLATE_FUNCTION_BUILD_OPTIMIZATION
void SModioThumbnailSelectorWidget::Construct(const FArguments& InArgs)
{
	float ITEM_WIDTH = SModioThumbnailTileWidget::TileWidth();
	float ITEM_HEIGHT = SModioThumbnailTileWidget::TileHeight();

	bMakeDefaultSelection = InArgs._MakeDefaultSelection;
	OnThumbnailSelected = InArgs._OnThumbnailSelected;
	ThumbnailOptions = InArgs._ThumbnailData;

	int32 ItemsPerRow = ThumbnailOptions.Num() / InArgs._Rows;
	float ExpectedWidth = ItemsPerRow * (ITEM_WIDTH + 5.0f);

	ChildSlot
	[
		SNew(SBox)
		.WidthOverride(ExpectedWidth)
		.MinDesiredWidth(ExpectedWidth)
		.MaxDesiredWidth(ExpectedWidth)
		[
			SAssignNew(ThumbnailView, STileView<TSharedPtr<FThumbnailData>>)
			.ItemAlignment(EListItemAlignment::LeftAligned)
			.ListItemsSource(&ThumbnailOptions)
			.OnSelectionChanged(this, &SModioThumbnailSelectorWidget::OnThumbnailSelectionChanged)
			.ItemWidth(ITEM_WIDTH)
			.ItemHeight(ITEM_HEIGHT)
			.SelectionMode(ESelectionMode::Single)
			.OnGenerateTile_Lambda([](TSharedPtr<FThumbnailData> ThumbnailDataPtr, const TSharedRef<STableViewBase>& OwnerTable)
				{
						 return SNew(STableRow<TSharedPtr<FThumbnailData>>, OwnerTable)
							 .Padding(FMargin(5.0f, 0.0f))
							 [
								SNew(SModioThumbnailTileWidget)
								.ThumbnailData(*ThumbnailDataPtr)
							 ];
				})
		]
	];

	SetDefaultSelection();

}
END_SLATE_FUNCTION_BUILD_OPTIMIZATION

void SModioThumbnailSelectorWidget::SetThumbnails(TArray<TSharedPtr<FThumbnailData>> NewThumbnailData)
{
	ThumbnailOptions = NewThumbnailData;
	ThumbnailView->SetItemsSource(&ThumbnailOptions);
	ThumbnailView->RebuildList();

	SetDefaultSelection();
}

TSharedPtr<FThumbnailData> SModioThumbnailSelectorWidget::GetSelection()
{
	TArray<TSharedPtr<FThumbnailData>> SelectedThumbnails = ThumbnailView->GetSelectedItems();
	if (SelectedThumbnails.IsEmpty())
	{
		return nullptr;
	}

	return SelectedThumbnails[0];
}

bool SModioThumbnailSelectorWidget::HasSelection() const
{
	return ThumbnailView->GetNumItemsSelected() > 0;
}

void SModioThumbnailSelectorWidget::SetDefaultSelection()
{
	if (!bMakeDefaultSelection)
	{
		return;
	}

	if (ThumbnailOptions.Num() > 0)
	{
		ThumbnailView->SetSelection(ThumbnailOptions[0]);
	}
}

void SModioThumbnailSelectorWidget::OnThumbnailSelectionChanged(TSharedPtr<FThumbnailData> Item,
																ESelectInfo::Type SelectInfo)
{
	OnThumbnailSelected.ExecuteIfBound(Item);
}
