/*
 *  Copyright (C) 2025-2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#pragma once

#include "CoreMinimal.h"

#include "IPluginWizardDefinition.h"
#include "ModioEditor.h"
#include "Widgets/SCompoundWidget.h"

/**
 *
 */
class MODIOUGCEDITOR_API SModioEditorCreateUGCWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SModioEditorCreateUGCWidget) {}
	SLATE_ARGUMENT(FModioEditor*, EditorContext)
	SLATE_END_ARGS()

	/** Constructs this widget with InArgs */
	void Construct(const FArguments& InArgs, const TSharedPtr<IPluginWizardDefinition>& InPluginWizardDefinition = nullptr);

private:
	FModioEditor* EditorContext = nullptr;

	/** The current plugin wizard definition */
	TSharedPtr<IPluginWizardDefinition> PluginWizardDefinition;

	FString GetModfilePath() const;

	void OnBackButtonPressed();

	void OnModNameTextChanged(const FText& InText);

	bool IsContentOnlyProject();

	FReply OnCreatePluginClicked();
	void DiscoveringAssetsCallback();

	FString PluginBaseDir;
	FString PluginFolderPath;
	FText ModNameText;
	FString CreatedBy;
	FString CreatedByURL;
	FString Description;
	bool bIsBetaVersion = false;

	bool bSelectInContentBrowser = false;
	bool bIsWaitingForAssetDiscoveryToFinish = false;
};