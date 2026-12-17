/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io ModioUGC Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue-modiougc/blob/main/LICENSE>)
 *
 */


#include "Widgets/SModioUGCWizard.h"
#include "SlateOptMacros.h"
#include "Styling/AppStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SSeparator.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "SModioUGCWizard"

BEGIN_SLATE_FUNCTION_BUILD_OPTIMIZATION
void SModioUGCWizard::Construct(const FArguments& InArgs)
{
	Sections = InArgs._Sections;
	OnFinished = InArgs._OnFinished;
	
	ChildSlot
	[
		SNew(SBorder)
		.Padding(0.f)
		[
			SNew(SVerticalBox)

			+ SVerticalBox::Slot()
			[
				SNew(SSplitter)
					.Orientation(Orient_Horizontal)
					.PhysicalSplitterHandleSize(2.0f)

				+ SSplitter::Slot()
					.Value(0.25f)
					.MinSize(192.0f)
					.Expose(NavigationPanelSlot)

				+ SSplitter::Slot()
					.Value(0.75f)
					.Expose(ContentPanelSlot)
			]
			+ SVerticalBox::Slot()
			.AutoHeight()
			[
				SNew(SSeparator)
					.Orientation(Orient_Horizontal)
					.Thickness(2.0f)
			]
			+ SVerticalBox::Slot()
			.AutoHeight()
			[
				MakeButtonPanel()
			]
		]
	];

	NavigationPanelSlot->AttachWidget(MakeNavigationPanel());
	RefreshContent();
	
}
END_SLATE_FUNCTION_BUILD_OPTIMIZATION

TSharedRef<SWidget> SModioUGCWizard::MakeContentPanel()
{
	FModioUGCWizardPage Page;
	if (!CurrentPage(Page) || Page.Widget == nullptr)
	{
		return MakeEmptyContentPanel();
	}

	return SNew(SBorder)
		.Padding(16.0f)
		[
			Page.Widget.ToSharedRef()
		];
}

TSharedRef<SWidget> SModioUGCWizard::MakeNavigationPanel()
{
	if (Sections.IsEmpty())
	{
		return MakeEmptyNavigationPanel();
	}

	auto Panel = SNew(SBorder)
		.Padding(16.0f)
		[
			SAssignNew(SectionContainer, SVerticalBox)
		];

	for (int i = 0; i < Sections.Num(); ++i)
	{
		auto SectionSlot = SectionContainer->AddSlot();
		SectionSlot.AutoHeight();

		TSharedPtr<SModioUGCWizardSection> NewSectionWidget = SNew(SModioUGCWizardSection).Parent(this).SectionId(i);
		SectionWidgets.Add(NewSectionWidget);

		SectionSlot
		[
			NewSectionWidget.ToSharedRef()
		];
		
	}

	return Panel;
}

TSharedRef<SWidget> SModioUGCWizard::MakeButtonPanel()
{
	return SNew(SBorder)
		.BorderImage(FAppStyle::Get().GetBrush("Brushes.Panel"))
		.Padding(16.0f)
		.HAlign(HAlign_Right)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot()
			.MinWidth(118.0f)
			.MaxWidth(118.0f)
			.VAlign(VAlign_Center)
			.Padding(0.0f, 0.0f, 8.0f, 0.0f)
			[
				SNew(SButton)
				.Text(LOCTEXT("ModioUGCWizardBackLabel", "Back"))
				.HAlign(HAlign_Center)
				.IsEnabled_Lambda([this](){return !IsFirstPage();})
				.OnClicked_Lambda([this]() { PreviousPage(); return FReply::Handled(); })
			]
			+ SHorizontalBox::Slot()
			.MinWidth(118.0f)
			.MaxWidth(118.0f)
			.VAlign(VAlign_Center)
			[
				SNew(SButton)
				.Text_Lambda([this]() { return IsLastPage() ? LOCTEXT("ModioUGCWizardFinishLabel", "Finish") : LOCTEXT("ModioUGCWizardNextLabel", "Next"); })
				.HAlign(HAlign_Center)
				.OnClicked_Lambda([this]() { NextPage(); return FReply::Handled(); })
			]
		];
}

TSharedRef<SWidget> SModioUGCWizard::MakeEmptyContentPanel()
{
	return	SNew(SBorder)
			.Padding(16.0f)
			[
				SNew(STextBlock)
				.Text(LOCTEXT("ModioUGCWizardNoPageContent", "No page content"))
			];
}

TSharedRef<SWidget> SModioUGCWizard::MakeEmptyNavigationPanel() 
{
	return	SNew(SBorder)
			.Padding(16.0f)
			[
				SNew(STextBlock)
				.Text(LOCTEXT("ModioUGCWizardNoSectionContent", "No section content"))
			];
}

void SModioUGCWizard::RefreshContent()
{
	ContentPanelSlot->AttachWidget(MakeContentPanel());
}

void SModioUGCWizard::UpdateSelection()
{
	if (SectionIndex >= Sections.Num() || PageIndex >= Sections[SectionIndex].Pages.Num())
	{
		return;
	}

	for (TSharedPtr<SModioUGCWizardSection> SectionWidget : SectionWidgets)
	{
		SectionWidget->ClearSelection();
	}

	SectionWidgets[SectionIndex]->SelectPage(PageIndex);
}

void SModioUGCWizard::NextPage()
{
	if (IsLastPage())
	{
		Finish();
		return;
	}

	++PageIndex;
	if (PageIndex >= Sections[SectionIndex].Pages.Num())
	{
		++SectionIndex;
		PageIndex = 0;
	}

	UpdateSelection();
}

void SModioUGCWizard::PreviousPage()
{
	if (IsFirstPage())
	{
		return;
	}

	--PageIndex;
	if (PageIndex < 0)
	{
		--SectionIndex;
		PageIndex = Sections[SectionIndex].Pages.Num() - 1;
	}

	UpdateSelection();
}

bool SModioUGCWizard::SelectPage(int32 SectionId, int32 PageId)
{
	if (!UpdateIndexes(SectionId, PageId))
	{
		return false;
	}

	UpdateSelection();

	return true;
}

bool SModioUGCWizard::UpdateIndexes(int32 SectionId, int32 PageId)
{
	if (SectionIndex == SectionId && PageIndex == PageId)
	{
		return false;
	}

	if (!Sections.IsValidIndex(SectionId) || !Sections[SectionId].Pages.IsValidIndex(PageId))
	{
		return false;
	}

	SectionIndex = SectionId;
	PageIndex = PageId;

	for (int i = 0; i < SectionWidgets.Num(); ++i)
	{
		if (i != SectionIndex)
		{
			SectionWidgets[i]->ClearSelection();
		}
	}

	return true;
}

bool SModioUGCWizard::CurrentSection(FModioUGCWizardSection& Section)
{
	if (Sections.IsEmpty())
	{
		return false;
	}

	if (!Sections.IsValidIndex(SectionIndex))
	{
		return false;
	}

	Section = Sections[SectionIndex];
	return true;
}

bool SModioUGCWizard::CurrentPage(FModioUGCWizardPage& Page)
{
	FModioUGCWizardSection Section;
	if (!CurrentSection(Section))
	{
		return false;
	}

	if (!Section.Pages.IsValidIndex(PageIndex))
	{
		return false;
	}

	Page = Sections[SectionIndex].Pages[PageIndex];
	return true;
}

void SModioUGCWizard::Finish()
{
	OnFinished.ExecuteIfBound();
}

bool SModioUGCWizard::IsFirstPage() const
{
	return SectionIndex == 0 && PageIndex == 0;
}

bool SModioUGCWizard::IsLastPage() const 
{
	if (Sections.IsEmpty())
	{
		return true;
	}

	return SectionIndex == Sections.Num() - 1 && PageIndex == Sections[SectionIndex].Pages.Num() - 1;
}

void SModioUGCWizard::SModioUGCWizardSection::Construct(const FArguments& InArgs)
{
	Parent = InArgs._Parent;
	SectionId = InArgs._SectionId;

	if (Parent == nullptr)
	{
		//No parent
		return;
	}

	if (SectionId >= Parent->Sections.Num())
	{
		//Section index oob
		return;
	}

	TSharedPtr<SVerticalBox> Container;
	FModioUGCWizardSection& Section = Parent->Sections[SectionId];

	for (FModioUGCWizardPage& Page : Section.Pages)
	{
		PageSource.Add(MakeShareable(new FModioUGCWizardPage(Page)));
	}

	ChildSlot
	[
		SAssignNew(Container, SVerticalBox)
		+SVerticalBox::Slot()
		.AutoHeight()
		[
			SNew(STextBlock)
			.Text(Section.Name)
			.Font(FAppStyle::Get().GetFontStyle("NormalFontBold"))
		]
		+SVerticalBox::Slot()
		.AutoHeight()
		[
			SAssignNew(PageListView, SListView<TSharedPtr<FModioUGCWizardPage>>)
			.ListItemsSource(&PageSource)
			.SelectionMode(ESelectionMode::Single)
			.OnGenerateRow(this, &SModioUGCWizardSection::OnGenerateMenuRow)
			.OnSelectionChanged(this, &SModioUGCWizardSection::OnSelectionChanged)
		]
	];

}

void SModioUGCWizard::SModioUGCWizardSection::SelectPage(int32 PageId)
{
	if (!PageSource.IsValidIndex(PageId))
	{
		return;
	}

	PageListView->SetSelection(PageSource[PageId]);
}

void SModioUGCWizard::SModioUGCWizardSection::ClearSelection()
{
	PageListView->ClearSelection();
}

TSharedRef<ITableRow> SModioUGCWizard::SModioUGCWizardSection::OnGenerateMenuRow(TSharedPtr<FModioUGCWizardPage> MenuEntry, const TSharedRef<STableViewBase>& OwnerTable)
{
	return SNew(STableRow<TSharedPtr<FModioUGCWizardPage>>, OwnerTable)
		.ShowSelection(true)
		.Padding(FMargin(4.0f, 4.0f, 0.0f, 4.0f))
		.Content()
		[
			SNew(SHorizontalBox)
			+SHorizontalBox::Slot()
			.AutoWidth()
			[
				SNew(STextBlock)
				.Text(MenuEntry->Name)
			]
		];
}

void SModioUGCWizard::SModioUGCWizardSection::OnSelectionChanged(TSharedPtr<FModioUGCWizardPage> SelectedEntry, ESelectInfo::Type SelectInfo)
{
	if (SelectInfo != ESelectInfo::Direct)
	{
		Parent->UpdateIndexes(SectionId, PageSource.Find(SelectedEntry));
	}
	Parent->RefreshContent();
}

#undef LOCTEXT_NAMESPACE