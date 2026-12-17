/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */


#include "Widgets/SModioCategorySelectorWidget.h"
#include "SlateOptMacros.h"
#include "Widgets/SModioCategoryTileWidget.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Views/SListView.h"
#include "Widgets/Views/STableRow.h"

BEGIN_SLATE_FUNCTION_BUILD_OPTIMIZATION
void SModioCategorySelectorWidget::Construct(const FArguments& InArgs)
{
	CategoryViews = InArgs._CategoryViews;
	OnCategorySelected = InArgs._OnCategorySelected;

	ChildSlot
	[
		SNew(SOverlay)
		+SOverlay::Slot()
		[
			SNew(SBox)
			[
				SNew(SScrollBox)
				+SScrollBox::Slot()
				[
					SNew(SListView<TSharedPtr<FUGCTemplateCategoryView>>)
					.ListItemsSource(&CategoryViews)
					.OnSelectionChanged(this, &SModioCategorySelectorWidget::OnCategoryClicked)
					.OnGenerateRow_Lambda([this](TSharedPtr<FUGCTemplateCategoryView> InItem, const TSharedRef<STableViewBase>& OwnerTable)
						{
							 return SNew(STableRow<TSharedPtr<FUGCTemplateCategoryView>>, OwnerTable)
									.Padding(0.0f)
									[
										SNew(SModioCategoryTileWidget)
										.CategoryView(InItem)
									];
						}
					)
				]
			]
		]
	];
	
}
END_SLATE_FUNCTION_BUILD_OPTIMIZATION

void SModioCategorySelectorWidget::OnCategoryClicked(TSharedPtr<FUGCTemplateCategoryView> CategoryTile,
													 ESelectInfo::Type SelectInfo)
{
	if (!OnCategorySelected.IsBound())
	{
		return;
	}

	FString Category = "";
	if (CategoryTile != nullptr)
	{
		Category = CategoryTile->Category;
	}

	OnCategorySelected.Execute(Category);
}
