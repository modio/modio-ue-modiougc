/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io ModioUGC Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue-modiougc/blob/main/LICENSE>)
 *
 */


#include "ModioUGCWizardBuilder.h"


bool FModioUGCWizardBuilder::AddSection(const FString& SectionName)
{
	if (HasSection(SectionName))
	{
		// Log existing section
		return false;
	}

	int32 Index = Sections.Add(FModioUGCWizardSection {.Name = FText::FromString(SectionName)});
	return Index != INDEX_NONE;
}

bool FModioUGCWizardBuilder::InsertSection(const FString& SectionName, const FString& InsertionPoint,
										   EInsertionType InsertionType /*= EInsertionType::After*/)
{
	if (HasSection(SectionName))
	{
		return false;
	}

	if (!HasSection(InsertionPoint))
	{
		return false;
	}

	int32 InsertionIndex = FindSectionIndex(InsertionPoint) + (InsertionType == EInsertionType::After ? 1 : 0);

	int32 Index = Sections.Insert(FModioUGCWizardSection {.Name = FText::FromString(SectionName)}, InsertionIndex);
	return Index != INDEX_NONE;
}

bool FModioUGCWizardBuilder::AddPage(const FString& PageName, const FString& SectionName, TSharedPtr<SWidget> Widget) 
{
	if (!HasSection(SectionName))
	{
		return false;
	}

	FModioUGCWizardSection* Section = FindSection(SectionName);
	if (Section == nullptr)
	{
		return false;
	}

	int32 Index = Section->Pages.Add(FModioUGCWizardPage {.Name = FText::FromString(PageName), .Widget = Widget});
	return Index != INDEX_NONE;
}

bool FModioUGCWizardBuilder::InsertPage(const FString& PageName, const FString& SectionName, TSharedPtr<SWidget> Widget, const FString& InsertionPoint, EInsertionType InsertionType /*= EInsertionType::After*/)
{
	if (!HasSection(SectionName))
	{
		return false;
	}

	FModioUGCWizardSection* Section = FindSection(SectionName);
	if (Section == nullptr)
	{
		return false;
	}

	FText Key = FText::FromString(InsertionPoint);
	FModioUGCWizardPage* InsertPoint = Section->Pages.FindByPredicate([&](const FModioUGCWizardPage& Page) { return Page.Name.EqualTo(Key); });
	if (InsertPoint == nullptr)
	{
		return false;
	}

	int32 InsertionIndex = FindPageIndex(InsertionPoint, SectionName) + (InsertionType == EInsertionType::After ? 1 : 0);

	int32 Index = Section->Pages.Insert(FModioUGCWizardPage {.Name = FText::FromString(PageName), .Widget = Widget}, InsertionIndex);
	return Index != INDEX_NONE;
}

bool FModioUGCWizardBuilder::RemoveSection(const FString& SectionName) 
{
	if (!HasSection(SectionName))
	{
		return false;
	}

	Sections.RemoveAt(FindSectionIndex(SectionName));

	return true;
}

bool FModioUGCWizardBuilder::RemovePage(const FString& PageName, const FString& SectionName)
{
	FModioUGCWizardSection* Section = FindSection(SectionName);
	if (Section == nullptr)
	{
		return false;
	}

	int32 Index = FindPageIndex(PageName, SectionName);
	if (Index == INDEX_NONE)
	{
		return false;
	}

	Section->Pages.RemoveAt(Index);

	return true;
}

bool FModioUGCWizardBuilder::HasSection(const FString& SectionName) const
{
	return FindSectionIndex(SectionName) >= 0;
}

void FModioUGCWizardBuilder::SetFinished(FOnFinished InOnFinished) 
{
	OnFinished = InOnFinished;
}

void FModioUGCWizardBuilder::Reset()
{
	Sections.Empty();
	OnFinished = FOnFinished();
}

TSharedPtr<SModioUGCWizard> FModioUGCWizardBuilder::Get()
{
	return	SNew(SModioUGCWizard)
			.Sections(Sections)
			.OnFinished(OnFinished);
}

FModioUGCWizardSection* FModioUGCWizardBuilder::FindSection(const FString& SectionName)
{
	FText Key = FText::FromString(SectionName);
	return Sections.FindByPredicate([&](const FModioUGCWizardSection& Section) { return Section.Name.EqualTo(Key); });
}

FModioUGCWizardPage* FModioUGCWizardBuilder::FindPage(const FString& PageName, const FString& SectionName)
{
	FModioUGCWizardSection* Section = FindSection(SectionName);
	if (Section == nullptr)
	{
		return nullptr;
	}

	FText Key = FText::FromString(PageName);
	return Section->Pages.FindByPredicate([&](const FModioUGCWizardPage& Page) { return Page.Name.EqualTo(Key); });
}

int32 FModioUGCWizardBuilder::FindSectionIndex(const FString& SectionName) const
{
	return FindIndexByName(Sections, SectionName);
}

int32 FModioUGCWizardBuilder::FindPageIndex(const FString& PageName, const FString& SectionName)
{
	FModioUGCWizardSection* Section = FindSection(SectionName);
	if (Section == nullptr)
	{
		return INDEX_NONE;
	}

	return FindIndexByName(Section->Pages, PageName);
}
