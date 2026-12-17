/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io ModioUGC Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue-modiougc/blob/main/LICENSE>)
 *
 */


#include "CreatorOnboarding/Widgets/Wizard/SModioUGCWizardWelcomeWidget.h"
#include "SlateOptMacros.h"
#include "Styling/CoreStyle.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "SModioUGCWizardWelcomeWidget"

BEGIN_SLATE_FUNCTION_BUILD_OPTIMIZATION
void SModioUGCWizardWelcomeWidget::Construct(const FArguments& InArgs)
{
	ChildSlot
	[
		SNew(SOverlay)
		+SOverlay::Slot()
		[
			SNew(SVerticalBox)
			+SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0.0, 8.0)
			[
				//Title
				SNew(STextBlock)
				.Font(FCoreStyle::GetDefaultFontStyle("Bold", 20))
				.Text(InArgs._Title)
			]
			+SVerticalBox::Slot()
			.AutoHeight()
			[
				//Description
				SNew(STextBlock)
				.Text(InArgs._Description)
				.AutoWrapText(true)
			]
		]
	];
	
}
END_SLATE_FUNCTION_BUILD_OPTIMIZATION

#undef LOCTEXT_NAMESPACE
