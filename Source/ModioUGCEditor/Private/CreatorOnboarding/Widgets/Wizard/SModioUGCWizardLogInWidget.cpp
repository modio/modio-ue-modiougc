/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io ModioUGC Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue-modiougc/blob/main/LICENSE>)
 *
 */


#include "CreatorOnboarding/Widgets/Wizard/SModioUGCWizardLogInWidget.h"
#include "SlateOptMacros.h"
#include "Objects/ModioCoreToolMenuActions.h"
#include "ModioEditor.h"
#include "ModioSubsystem.h"
#include "Types/ModioUser.h"
#include "Misc/Optional.h"
#include "Widgets/Layout/SWidgetSwitcher.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "SModioUGCWizardLogInWidget"


BEGIN_SLATE_FUNCTION_BUILD_OPTIMIZATION
void SModioUGCWizardLogInWidget::Construct(const FArguments& InArgs)
{
	RegisterURL = InArgs._RegisterURL;

	ChildSlot
	[
		SNew(SOverlay)
		+SOverlay::Slot()
		[
			SAssignNew(ContentSwitcher, SWidgetSwitcher)
			.WidgetIndex(this, &SModioUGCWizardLogInWidget::SelectWidget)
			+SWidgetSwitcher::Slot()
			[
				MakeLoginWidget().ToSharedRef()
			]
			+SWidgetSwitcher::Slot()
			[
				MakeLoggedinWidget().ToSharedRef()
			]
		]
	];
	
	//If the user is already logged in we can update the widget now
	UpdateLoggedInTitle();
}

TSharedPtr<SWidget> SModioUGCWizardLogInWidget::MakeLoginWidget()
{
	FText TitleText = LOCTEXT("ModioUGCWizardLogInWidgetTitle", "Log In");
	FText DescriptionText = LOCTEXT("ModioUGCWizardLogInWidgetDescription",
									"To publish your UGC you will need to log into your account. If you have not "
									"registered yet, click the register button to create an account.");

	return	SNew(SVerticalBox)
			+SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0.0, 8.0)
			[
				SNew(STextBlock)
				.Text(TitleText)
				.Font(FCoreStyle::GetDefaultFontStyle("Bold", 20))
			]
			+SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0.0, 8.0)
			[
				SNew(STextBlock)
				.Text(DescriptionText)
			]
			+SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0.0, 8.0)
			[
				SNew(SButton)
				.HAlign(HAlign_Center)
				.Text(LOCTEXT("ModioUGCWizardLogInWidgetLogInButtonLabel", "Log In"))
				.OnClicked(this, &SModioUGCWizardLogInWidget::OnLogInClicked)
			] 
			+SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0.0, 8.0)
			[
				SNew(SButton)
				.HAlign(HAlign_Center)
				.Text(LOCTEXT("ModioUGCWizardLogInWidgetRegisterButtonLabel", "Register"))
				.OnClicked(this, &SModioUGCWizardLogInWidget::OnRegisterClicked)
			];
}

TSharedPtr<SWidget> SModioUGCWizardLogInWidget::MakeLoggedinWidget()
{
	return	SNew(SOverlay)
			+SOverlay::Slot()
			[
				SNew(SVerticalBox)
				+SVerticalBox::Slot()
				.AutoHeight()
				.Padding(0.0, 8.0)
				[
					SAssignNew(LoggedInTitleText, STextBlock)
					.Text(LOCTEXT("ModioUGCWizardLogInWidgetLoggedInTitle", "Logged In!"))
					.Font(FCoreStyle::GetDefaultFontStyle("Bold", 20))
				]
				+SVerticalBox::Slot()
				.AutoHeight()
				.Padding(0.0, 8.0)
				[
					SNew(STextBlock)
					.Text(LOCTEXT("ModioUGCWizardLogInWidgetLoggedInLabel", "You are logged in and ready to go!"))
				]
			];
}

END_SLATE_FUNCTION_BUILD_OPTIMIZATION

FReply SModioUGCWizardLogInWidget::OnLogInClicked()
{
	UModioLogInToolMenuAction::OpenLogInDialog(
		FOnErrorOnlyDelegateFast::CreateLambda([this](FModioErrorCode ErrorCode)
		{
			if (ErrorCode)
			{
				//TODO: Handle error
			}

			UpdateLoggedInTitle();
		}));
	return FReply::Handled();
}

FReply SModioUGCWizardLogInWidget::OnRegisterClicked()
{
	FPlatformProcess::LaunchURL(*RegisterURL, nullptr, nullptr);
	return FReply::Handled();
}

bool SModioUGCWizardLogInWidget::IsLoggedIn() const
{
	FModioEditor& EditorContext = FModuleManager::LoadModuleChecked<FModioEditor>("ModioEditor");
	if (EditorContext.ModioSubsystem == nullptr)
	{
		return false;
	}

	TOptional<FModioUser> UserProfile = EditorContext.ModioSubsystem->QueryUserProfile();
	return UserProfile.IsSet();
}

int32 SModioUGCWizardLogInWidget::SelectWidget() const
{
	return IsLoggedIn() ? 1 : 0;
}

FString SModioUGCWizardLogInWidget::GetProfileUsername() const
{
	FModioEditor& EditorContext = FModuleManager::LoadModuleChecked<FModioEditor>("ModioEditor");
	if (EditorContext.ModioSubsystem == nullptr)
	{
		return "Unknown User";
	}

	TOptional<FModioUser> UserProfile = EditorContext.ModioSubsystem->QueryUserProfile();
	if (!UserProfile.IsSet())
	{
		return "Unknown User";
	}

	return UserProfile->Username;
}

void SModioUGCWizardLogInWidget::UpdateLoggedInTitle()
{
	if (LoggedInTitleText == nullptr)
	{
		return;
	}

	FString Username = GetProfileUsername();

	LoggedInTitleText->SetText(FText::Format(LOCTEXT("ModioUGCWizardLogInWidgetWelcomeTitle", "Welcome {0}!"), FText::FromString(Username)));
}

#undef LOCTEXT_NAMESPACE




