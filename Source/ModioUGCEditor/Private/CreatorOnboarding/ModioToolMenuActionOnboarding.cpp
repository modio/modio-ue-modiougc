// Fill out your copyright notice in the Description page of Project Settings.


#include "CreatorOnboarding/ModioToolMenuActionOnboarding.h"
#include "ModioUGCEditor.h"

void UModioOnboardingWizardToolMenuAction::Execute(FModioEditor* EditorContext) const
{
	FModioUGCEditorModule& UGCEditor = FModuleManager::LoadModuleChecked<FModioUGCEditorModule>("ModioUGCEditor");
	UGCEditor.CreateCreatorOnboardingWizard();
}

void UModioOnboardingGettingStartedToolMenuAction::Execute(FModioEditor* EditorContext) const
{
	FModioUGCEditorModule& UGCEditor = FModuleManager::LoadModuleChecked<FModioUGCEditorModule>("ModioUGCEditor");
	UGCEditor.CreateCreatorOnboardingGettingStartedWindow();
}

void UModioOnboardingGuidesToolMenuAction::Execute(FModioEditor* EditorContext) const
{
	FModioUGCEditorModule& UGCEditor = FModuleManager::LoadModuleChecked<FModioUGCEditorModule>("ModioUGCEditor");
	UGCEditor.CreateCreatorOnboardingGuidesWindow();
}
