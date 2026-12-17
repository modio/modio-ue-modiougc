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
#include "Slate/DeferredCleanupSlateBrush.h"
#include "UGCTemplates/UGCTemplateSettings.h"

/**
 * 
 */
class MODIOUGCEDITOR_API SModioCategoryTileWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SModioCategoryTileWidget)
	{}
	SLATE_ARGUMENT(TSharedPtr<FUGCTemplateCategoryView>, CategoryView)
	SLATE_END_ARGS()

	/** Constructs this widget with InArgs */
	void Construct(const FArguments& InArgs);

private:

	void GenerateImageBrush();

private:

	TSharedPtr<FUGCTemplateCategoryView> CategoryView;
	TSharedPtr<class FDeferredCleanupSlateBrush> BackgroundBrush;
};
