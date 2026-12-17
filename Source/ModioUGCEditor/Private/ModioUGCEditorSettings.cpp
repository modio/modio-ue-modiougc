/*
 *  Copyright (C) 2025-2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io ModioUGC Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue-modiougc/blob/main/LICENSE>)
 *
 */

#include "ModioUGCEditorSettings.h"

#include "ModioUGCToolMenuActions.h"
#include "Objects/ModioOpenWeblinkAction.h"
#include "Types/ModioToolMenuEntry.h"
#include "CreatorOnboarding/ModioToolMenuActionOnboarding.h"

#define LOCTEXT_NAMESPACE "FModioUGCEditorSettings"

UModioUGCEditorSettings::UModioUGCEditorSettings(const FObjectInitializer& Initializer) : Super(Initializer)
{
	// Maybe move this to some other class for neatness, in case we need to add more later.
	GettingStartedEntries.Add(FModioGettingStartedEntry(
		true, LOCTEXT("ModioUGCEntryName", "Modio UGC"),
		LOCTEXT("ModioUGCEntryDescription",
				"Framework for adding dynamic user generated content management in the form of PAK files."),
		TSoftObjectPtr<UTexture2D>(FSoftObjectPath("/Modio/GettingStarted/T_modbrowser_D.T_modbrowser_D")),
		UModioOpenWeblinkAction::StaticClass(), "https://github.com/modio/modio-ue-modiougc"));

	// Mod creation tool entries
	const TSoftObjectPtr<UObject> CogIcon(FSoftObjectPath("/Modio/GettingStarted/T_cog_D.T_cog_D"));

	FModioToolMenuSection UgcProfileSection;
	UgcProfileSection.Name = LOCTEXT("UgcProfileSectionName", "mod.io UGC");
	UgcProfileSection.Entries.Add(
		FModioToolMenuEntry(LOCTEXT("ModioUGCCreate", "Create [UGC_NAME] content"),
							LOCTEXT("ModioUGCCreateDescription", "Create new [UGC_NAME] content to upload to mod.io"),
							UModioCreateUGCToolMenuAction::StaticClass(), CogIcon));
	UgcProfileSection.Entries.Add(
		FModioToolMenuEntry(LOCTEXT("ModioUGCPackage", "Package [UGC_NAME]"),
							LOCTEXT("ModioUGCPackageDescription", "Cook and package [UGC_NAME] for uploading to mod.io"),
							UModioPackageUGCToolMenuAction::StaticClass(), CogIcon));
	ToolEntries.Add(UgcProfileSection);

	//Creator onboarding defaults
	FModioToolMenuSection CoreOnboardingSection;
	CoreOnboardingSection.Name = LOCTEXT("ModioUGCOnboardingSectionName", "Onboarding");
	CoreOnboardingSection.Entries.Add(
		FModioToolMenuEntry(LOCTEXT("ModioUGCOnboardingEntryWizard", "Setup"),
							LOCTEXT("ModioUGCOnboardingEntryWizardDescription", "Run Onboarding Wizard"),
							UModioOnboardingWizardToolMenuAction::StaticClass(), CogIcon));

	CoreOnboardingSection.Entries.Add(
		FModioToolMenuEntry(LOCTEXT("ModioUGCOnboardingEntryGettingStarted", "Getting Started"),
							LOCTEXT("ModioUGCOnboardingEntryGettingStartedDescription", "Open Landing Page"),
							UModioOnboardingGettingStartedToolMenuAction::StaticClass(), CogIcon));

	CoreOnboardingSection.Entries.Add(
		FModioToolMenuEntry(LOCTEXT("ModioUGCOnboardingEntryGuides", "Guides"),
							LOCTEXT("ModioUGCOnboardingEntryGuidesDescription", "View Guides"),
							UModioOnboardingGuidesToolMenuAction::StaticClass(), CogIcon));
	CreatorOnboardingEntries.Add(CoreOnboardingSection);

	WizardWelcomeMessageTitle = LOCTEXT("ModioUGCWizardWelcomeWidgetTitle", "Creator Onboarding Setup");
	WizardWelcomeMessageDescription = LOCTEXT("ModioUGCWizardWelcomeWidgetDescription", "Welcome to the Creator Onboarding Setup!\n\nThis wizard will will guide you through the steps to get you ready!");
}

#undef LOCTEXT_NAMESPACE