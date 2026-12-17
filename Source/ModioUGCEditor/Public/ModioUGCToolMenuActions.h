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
#include "Objects/ModioToolMenuAction.h"
#include "ModioUGCToolMenuActions.generated.h"

/** Opens the tool for creating new UGC content. */
UCLASS()
class MODIOUGCEDITOR_API UModioCreateUGCToolMenuAction : public UModioToolMenuAction
{
	GENERATED_BODY()

public:
	virtual void Execute(FModioEditor* EditorContext) const override;
};

/** Opens the tool for cooking and packaging UGC for upload. */
UCLASS()
class MODIOUGCEDITOR_API UModioPackageUGCToolMenuAction : public UModioToolMenuAction
{
	GENERATED_BODY()

public:
	virtual TSharedPtr<SWidget> CreateWindowContent(FModioEditor* EditorContext) const override;
};
