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
#include "Components/Widget.h"
#include "Blueprint/UserWidget.h"
#include "ModioUGCWizardWidget.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWizardFinished);

USTRUCT(BlueprintType)
struct FModioUGCWizardWidgetPage
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "mod.io|UI|Wizard")
	FText Name;

	UPROPERTY(BlueprintReadWrite, Category = "mod.io|UI|Wizard")
	TObjectPtr<UUserWidget> Widget;
};

USTRUCT(BlueprintType)
struct FModioUGCWizardWidgetSection
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "mod.io|UI|Wizard")
	FText Name;

	UPROPERTY(BlueprintReadWrite, Category = "mod.io|UI|Wizard")
	TArray<FModioUGCWizardWidgetPage> Pages{};
};

/**
 * 
 */
UCLASS(BlueprintType)
class MODIOUGCEDITOR_API UModioUGCWizardWidget : public UWidget
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Wizard")
	void Populate(TArray<FModioUGCWizardWidgetSection> WithSections);

	UPROPERTY(BlueprintAssignable)
	FOnWizardFinished OnFinished;

private:

	TArray<FModioUGCWizardWidgetSection> Sections;
	
protected:
	TSharedRef<SWidget> RebuildWidget() override;

};
