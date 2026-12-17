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
#include "Widgets/SModioUGCWizard.h"

UENUM()
enum class EInsertionType : uint8
{
	Before,
	After
};

/**
 * FModioUGCWizardBuilder is a type that provides a convenient way to build a ModioUGCWizard incrementally
 */
struct MODIOUGCEDITOR_API FModioUGCWizardBuilder
{
public:

	/**
	 * Adds a new section
	 * @param SectionName The name of the new section
	 * @return true if the new section was added successfully
	 */
	bool AddSection(const FString& SectionName);

	/**
	 * Inserts a new section at a specific point
	 * @param SectionName The name of the new section
	 * @param InsertionPoint The name of the section where the new section should be inserted
	 * @param InsertionType Whether the new section should be added before or after the insertion point
	 * @return true if the new section was added successfully
	 */
	bool InsertSection(const FString& SectionName, const FString& InsertionPoint, EInsertionType InsertionType = EInsertionType::After);

	/**
	 * Adds a new page to a section
	 * @param PageName The name of the new page
	 * @param SectionName The name of the section to add the new page to
	 * @param Widget The Wigdet that the page displays when active
	 * @return true if the new page was added successfully
	 */
	bool AddPage(const FString& PageName, const FString& SectionName, TSharedPtr<SWidget> Widget);

	/**
	 * Inserts a new page at a specific point in a section
	 * @param PageName The name of the new page
	 * @param SectionName The name of the section to add the page to
	 * @param InsertionPoint The name of the page where the new page should be inserted
	 * @param InsertionType Whether the new section should be added before or after the insertion point
	 * @return true if the new page was added successfully
	 */
	bool InsertPage(const FString& PageName, const FString& SectionName, TSharedPtr<SWidget> Widget, const FString& InsertionPoint, EInsertionType InsertionType = EInsertionType::After);

	/**
	 * Removes a section
	 * @param SectionName The name of the section to remove
	 * @return true if the section was removed successfully
	 */
	bool RemoveSection(const FString& SectionName);

	/**
	 * Removes a page form a section
	 * @param PageName The name of the page to remove
	 * @param SectionName The name of the section to remove the page from
	 * @return true if the page was removed successfully
	 */
	bool RemovePage(const FString& PageName, const FString& SectionName);

	/**
	 * Checks if a section with a given name exists
	 * @param SectionName The name of the section to check
	 * @return true if the section exists
	 */
	bool HasSection(const FString& SectionName) const;

	/**
	 * Sets the behaviour of the wizard when it finishes
	 * @param OnFinished An on finished delegate that is called when the Wizard is completed
	 */
	void SetFinished(FOnFinished OnFinished);

	/**
	 * Resets the builder
	 */
	void Reset();

	/**
	 * Builds a wizard widget based on the current state of the builder
	 * @return A constructed SModioUGCWizard widget pointer
	 */
	TSharedPtr<SModioUGCWizard> Get();

private:


	FModioUGCWizardSection* FindSection(const FString& SectionName);
	FModioUGCWizardPage* FindPage(const FString& PageName, const FString& SectionName);
	int32 FindSectionIndex(const FString& SectionName) const;
	int32 FindPageIndex(const FString& PageName, const FString& SectionName);

	template<typename T>
	int32 FindIndexByName(const TArray<T>& Container, const FString& Name) const
	{
		FText Key = FText::FromString(Name);
		for (int i = 0; i < Container.Num(); ++i)
		{
			if (Container[i].Name.EqualTo(Key))
			{
				return i;
			}
		}

		return INDEX_NONE;
	}

private:

	FOnFinished OnFinished;
	TArray<FModioUGCWizardSection> Sections;

};