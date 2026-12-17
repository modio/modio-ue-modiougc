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
#include "Widgets/SCompoundWidget.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Layout/SSplitter.h"
#include "Widgets/Views/SListView.h"
#include "Widgets/Views/STableRow.h"
#include "Widgets/Views/STableViewBase.h"
#include "Types/SlateEnums.h"

DECLARE_DELEGATE(FOnFinished);

struct MODIOUGCEDITOR_API FModioUGCWizardPage
{
	FText Name;

	TSharedPtr<SWidget> Widget;
};


struct MODIOUGCEDITOR_API FModioUGCWizardSection
{
	FText Name;
	TArray<FModioUGCWizardPage> Pages{};
};

/**
 * 
 */
class MODIOUGCEDITOR_API SModioUGCWizard : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SModioUGCWizard)
	{}
	SLATE_ARGUMENT(TArray<FModioUGCWizardSection>, Sections)
	SLATE_EVENT(FOnFinished, OnFinished)
	SLATE_END_ARGS()

	/** Constructs this widget with InArgs */
	void Construct(const FArguments& InArgs);

private:

	class SModioUGCWizardSection : public SCompoundWidget
	{
	public:
		SLATE_BEGIN_ARGS(SModioUGCWizardSection) {}
		SLATE_ARGUMENT(SModioUGCWizard*, Parent)
		SLATE_ARGUMENT(int32, SectionId)
		SLATE_END_ARGS()

		/** Constructs this widget with InArgs */
		void Construct(const FArguments& InArgs);
		
		void SelectPage(int32 PageId);
		void ClearSelection();

	private:

		TSharedRef<ITableRow> OnGenerateMenuRow(TSharedPtr<FModioUGCWizardPage> MenuEntry, const TSharedRef<STableViewBase>& OwnerTable);
		void OnSelectionChanged(TSharedPtr<FModioUGCWizardPage> SelectedEntry, ESelectInfo::Type SelectInfo);

	private:

		int32 SectionId = INDEX_NONE;
		SModioUGCWizard* Parent = nullptr;

		TSharedPtr<SListView<TSharedPtr<FModioUGCWizardPage>>> PageListView;
		TArray<TSharedPtr<FModioUGCWizardPage>> PageSource;

		friend class SModioUGCWizard;
	};

private:

	TSharedRef<SWidget> MakeContentPanel();
	TSharedRef<SWidget> MakeNavigationPanel();
	TSharedRef<SWidget> MakeButtonPanel();

	TSharedRef<SWidget> MakeEmptyContentPanel();
	TSharedRef<SWidget> MakeEmptyNavigationPanel();

	void RefreshContent();
	void UpdateSelection();

	void NextPage();
	void PreviousPage();
	bool SelectPage(int32 SectionId, int32 PageId);
	bool UpdateIndexes(int32 SectionId, int32 PageId);
	bool CurrentSection(FModioUGCWizardSection& Section);
	bool CurrentPage(FModioUGCWizardPage& Page);
	void Finish();

	bool IsFirstPage() const;
	bool IsLastPage() const;

	FOnFinished OnFinished;

private:

	TArray<FModioUGCWizardSection> Sections{};

	int32 PageIndex = 0;
	int32 SectionIndex = 0;

	TSharedPtr<SVerticalBox> SectionContainer = nullptr;
	TArray<TSharedPtr<SModioUGCWizardSection>> SectionWidgets {};
	SSplitter::FSlot* ContentPanelSlot = nullptr;
	SSplitter::FSlot* NavigationPanelSlot = nullptr;
};
	