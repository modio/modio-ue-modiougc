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

/**
 * 
 */
class MODIOUGCEDITOR_API SModioUGCWizardLogInWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SModioUGCWizardLogInWidget)
	{}
	SLATE_ARGUMENT_DEFAULT(FString, RegisterURL) { "http://www.mod.io" };
	SLATE_END_ARGS()

	/** Constructs this widget with InArgs */
	void Construct(const FArguments& InArgs);

private:

	TSharedPtr<SWidget> MakeLoginWidget();
	TSharedPtr<SWidget> MakeLoggedinWidget();

	FReply OnLogInClicked();
	FReply OnRegisterClicked();

	bool IsLoggedIn() const;
	int32 SelectWidget() const;
	FString GetProfileUsername() const;

	void UpdateLoggedInTitle();

private:

	TSharedPtr<class SWidgetSwitcher> ContentSwitcher = nullptr;
	TSharedPtr<class STextBlock> LoggedInTitleText = nullptr;

	FString RegisterURL;

};
