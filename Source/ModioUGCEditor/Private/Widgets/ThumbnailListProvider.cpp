/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */


#include "Widgets/ThumbnailListProvider.h"
#include "UGC/Types/UGCPackage.h"
#include "Types/ModioGuideInfoList.h"
#include "Types/ModioGuideInfo.h"
#include "Types/ModioEditorSelectedUgc.h"
#include "ModioUgcContext.h"
#include "PluginDescriptor.h"
#include "Misc/Optional.h"
#include "Templates/SharedPointer.h"
#include "ModioEditor.h"
#include "Framework/Application/SlateApplication.h"
#include "GenericPlatform/GenericPlatformFile.h"
#include "HAL/PlatformFileManager.h"
#include "Rendering/SlateRenderer.h"

TObjectPtr<UUGCThumbnailListProvider> UUGCThumbnailListProvider::Create(TArray<struct FUGCPackage> InUGCPackages)
{
	TObjectPtr<UUGCThumbnailListProvider> UGCThumbnailListProvider = NewObject<UUGCThumbnailListProvider>();
	UGCThumbnailListProvider->UGCPackages = InUGCPackages;

	for (FUGCPackage& Package : InUGCPackages)
	{
		UGCThumbnailListProvider->Thumbnails.Add(
		{
			.Title = FText::FromString(Package.FriendlyName),
			.Description = FText::FromString(Package.Description),
			.Category = Package.Description
		});
	}

	return UGCThumbnailListProvider;
}

bool UUGCThumbnailListProvider::NativeGetThumbnailData(TArray<FThumbnailData>& ThumbnailData, const FString& Category /*= ""*/)
{
	ThumbnailData = Thumbnails;

	return true;
}

TObjectPtr<UModioGuideThumbnailListProvider> UModioGuideThumbnailListProvider::Create(
	FModioGuideInfoList& InGuideList)
{
	return Create(InGuideList.InternalList);
}

TObjectPtr<UModioGuideThumbnailListProvider> UModioGuideThumbnailListProvider::Create(
	TArray<FModioGuideInfo> InGuides)
{
	TObjectPtr<UModioGuideThumbnailListProvider> GuideThumbnailListProvider = NewObject<UModioGuideThumbnailListProvider>();
	GuideThumbnailListProvider->Guides = InGuides;

	for (FModioGuideInfo& Guide : InGuides)
	{
		GuideThumbnailListProvider->Thumbnails.Add(
		{
			.ID = "Guide_" + Guide.GuideID.ToString(),
			.Title = FText::FromString(Guide.Name),
			.Description = FText::FromString(Guide.Summary),
			.URL = Guide.Logo.Thumb320x180
		});
	}

	return GuideThumbnailListProvider;
}

bool UModioGuideThumbnailListProvider::NativeGetThumbnailData(TArray<FThumbnailData>& ThumbnailData, const FString& Category /*= ""*/)
{
	ThumbnailData = Thumbnails;

	return true;
}

void UModioGuideThumbnailListProvider::NativeExecute(const FThumbnailData& ThumbnailData)
{
	int32 Index = Thumbnails.Find(ThumbnailData);
	if (!Guides.IsValidIndex(Index))
	{
		return;
	}

	//TODO: Add any sanitation here
	FPlatformProcess::LaunchURL(*(Guides[Index].URL), nullptr, nullptr);
}

TObjectPtr<UModioRecentUGCThumbnailListProvider> UModioRecentUGCThumbnailListProvider::Create(TArray<struct FModioEditorRecentUgc> RecentUGC)
{
	TObjectPtr<UModioRecentUGCThumbnailListProvider> RecentThumbnailListProvider = NewObject<UModioRecentUGCThumbnailListProvider>();
	RecentThumbnailListProvider->Recents = RecentUGC;

	for (FModioEditorRecentUgc& Recent : RecentUGC)
	{
		if (TSharedPtr<IPlugin> AssociatedPlugin = FModioUgcContext::FindUgcPlugin(Recent.RootDirectory))
		{
			TOptional<FPluginDescriptor> Descriptor = FModioUgcContext::FindUgcPluginDescriptor(Recent.RootDirectory);
			RecentThumbnailListProvider->Thumbnails.Add(
			{
				.Title = FText::FromString(Recent.Name), 
				.Description = FText::FromString(Descriptor->Description),
				.ImageBrush = GetPluginThumbnail(AssociatedPlugin)
			});
		}
	}

	return RecentThumbnailListProvider;
}

bool UModioRecentUGCThumbnailListProvider::NativeGetThumbnailData(TArray<FThumbnailData>& ThumbnailData, const FString& Category /*= ""*/)
{
	ThumbnailData = Thumbnails;

	return true;
}

void UModioRecentUGCThumbnailListProvider::NativeExecute(const FThumbnailData& ThumbnailData)
{
	int32 Index = Thumbnails.Find(ThumbnailData);
	if (!Recents.IsValidIndex(Index))
	{
		return;
	}

	FModioEditor& EditorContext = FModuleManager::LoadModuleChecked<FModioEditor>("ModioEditor");
	EditorContext.GetUgcContext().SelectRecentUgc(Recents[Index], FOnModioSelectUgcComplete::CreateLambda([](const TOptional<FModioEditorSelectedUgc>& Selected, bool bSuperseded)
	{
		if (bSuperseded || !Selected.IsSet())
		{
			return;
		}
		FModioUgcContext::ShowInContentBrowser(Selected->RootDirectory);
	}));

}

TSharedPtr<FSlateDynamicImageBrush> UModioRecentUGCThumbnailListProvider::GetPluginThumbnail(TSharedPtr<IPlugin> Plugin)
{
	FString Icon128FilePath = Plugin->GetBaseDir() / TEXT("Resources/Icon128.png");
	if (!FPlatformFileManager::Get().GetPlatformFile().FileExists(*Icon128FilePath))
	{
		//TODO: Default icon
		//Icon128FilePath = IPluginManager::Get().FindPlugin(TEXT("PluginBrowser"))->GetBaseDir() / TEXT("Resources/DefaultIcon128.png");
		return nullptr;
	}
	
	const FName BrushName(*Icon128FilePath);
	const FIntPoint Size = FSlateApplication::Get().GetRenderer()->GenerateDynamicImageResource(BrushName);
	if ((Size.X > 0) && (Size.Y > 0))
	{
		return MakeShareable(new FSlateDynamicImageBrush(BrushName, FVector2D(Size.X, Size.Y)));
	}

	return nullptr;
}
