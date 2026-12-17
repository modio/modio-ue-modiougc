// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Objects/ModioToolMenuAction.h"
#include "ModioToolMenuActionOnboarding.generated.h"

/**
 * 
 */
UCLASS()
class MODIOUGCEDITOR_API UModioOnboardingWizardToolMenuAction : public UModioToolMenuAction
{
	GENERATED_BODY()
	
public:
	void Execute(FModioEditor* EditorContext) const override;
};

UCLASS()
class MODIOUGCEDITOR_API UModioOnboardingGettingStartedToolMenuAction : public UModioToolMenuAction
{
	GENERATED_BODY()

public:
	void Execute(FModioEditor* EditorContext) const override;
};

UCLASS()
class MODIOUGCEDITOR_API UModioOnboardingGuidesToolMenuAction : public UModioToolMenuAction
{
	GENERATED_BODY()

public:
	void Execute(FModioEditor* EditorContext) const override;
};