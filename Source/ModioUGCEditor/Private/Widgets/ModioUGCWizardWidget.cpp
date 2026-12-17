/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io ModioUGC Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue-modiougc/blob/main/LICENSE>)
 *
 */


#include "Widgets/ModioUGCWizardWidget.h"
#include "Widgets/SModioUGCWizard.h"

void UModioUGCWizardWidget::Populate(TArray<FModioUGCWizardWidgetSection> WithSections) 
{
	Sections = WithSections;

	InvalidateLayoutAndVolatility();
}

TSharedRef<SWidget> UModioUGCWizardWidget::RebuildWidget()
{
	TArray<FModioUGCWizardSection> ConvertedSections;

	for (FModioUGCWizardWidgetSection& Section : Sections)
	{
		FModioUGCWizardSection ConvertedSection;
		ConvertedSection.Name = Section.Name;

		for (FModioUGCWizardWidgetPage& Page : Section.Pages)
		{
			FModioUGCWizardPage ConvertedPage;
			ConvertedPage.Name = Page.Name;
			ConvertedPage.Widget = (Page.Widget != nullptr ? Page.Widget->TakeWidget().ToSharedPtr() : nullptr);

			ConvertedSection.Pages.Add(ConvertedPage);
		}

		ConvertedSections.Add(ConvertedSection);
	}

	return SNew(SModioUGCWizard).Sections(ConvertedSections).OnFinished_Lambda([this]() { OnFinished.Broadcast(); });
}
