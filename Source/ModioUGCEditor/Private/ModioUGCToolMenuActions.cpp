/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io ModioUGC Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue-modiougc/blob/main/LICENSE>)
 *
 */

#include "ModioUGCToolMenuActions.h"

#include "ModioUGCEditor.h"
#include "Widgets/SModioEditorPackageUGCWidget.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(ModioUGCToolMenuActions)

void UModioCreateUGCToolMenuAction::Execute(FModioEditor* EditorContext) const
{
	FModuleManager::LoadModuleChecked<FModioUGCEditorModule>("ModioUGCEditor").CreateTemplateWindow(EUGCTemplateType::TT_Mod);
}

TSharedPtr<SWidget> UModioPackageUGCToolMenuAction::CreateWindowContent(FModioEditor* EditorContext) const
{
	return SNew(SModioEditorPackageUGCWidget).EditorContext(EditorContext);
}
