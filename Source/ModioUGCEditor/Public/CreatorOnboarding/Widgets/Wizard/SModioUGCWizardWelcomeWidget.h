/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io ModioUGC Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue-modiougc/blob/main/LICENSE>)
 *
 */

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

#define LOCTEXT_NAMESPACE "SModioUGCWizardWelcomeWidget"

/**
 * 
 */
class MODIOUGCEDITOR_API SModioUGCWizardWelcomeWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SModioUGCWizardWelcomeWidget)
	{}
	SLATE_ARGUMENT_DEFAULT(FText, Title) { LOCTEXT("ModioUGCWizardWelcomeWidgetTitleMissing", "<Missing Welcome Title>") };
	SLATE_ARGUMENT_DEFAULT(FText, Description) { LOCTEXT("ModioUGCWizardWelcomeWidgetDescriptionMissing", "<Missing Welcome Description>") };
	SLATE_END_ARGS()

	/** Constructs this widget with InArgs */
	void Construct(const FArguments& InArgs);
};

#undef LOCTEXT_NAMESPACE