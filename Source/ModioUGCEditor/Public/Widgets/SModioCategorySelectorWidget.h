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

DECLARE_DELEGATE_OneParam(FOnCategorySelected, FString);

/**
 * 
 */
class MODIOUGCEDITOR_API SModioCategorySelectorWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SModioCategorySelectorWidget)
	{}
	SLATE_ARGUMENT(TArray<TSharedPtr<FUGCTemplateCategoryView>>, CategoryViews)
	SLATE_EVENT(FOnCategorySelected, OnCategorySelected)
	SLATE_END_ARGS()

	/** Constructs this widget with InArgs */
	void Construct(const FArguments& InArgs);

private:

	void OnCategoryClicked(TSharedPtr<FUGCTemplateCategoryView> CategoryTile, ESelectInfo::Type SelectInfo);

private:

	TArray<TSharedPtr<FUGCTemplateCategoryView>> CategoryViews;
	FOnCategorySelected OnCategorySelected;
};
