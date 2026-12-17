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
#include "Brushes/SlateDynamicImageBrush.h"
#include "Interfaces/IPluginManager.h"
#include "Types/ModioEditorSelectedUgc.h"
#include "UObject/Interface.h"
#include "ThumbnailListProvider.generated.h"

USTRUCT(BlueprintType)
struct FThumbnailData
{
	GENERATED_BODY()

public:

	UPROPERTY()
	FString ID;

	UPROPERTY()
	FText Title;

	UPROPERTY()
	FText Subtitle;

	UPROPERTY()
	FText Description;

	UPROPERTY()
	TObjectPtr<class UTexture2D> Image = nullptr;

	TSharedPtr<FSlateDynamicImageBrush> ImageBrush = nullptr;

	UPROPERTY()
	FString URL;

	UPROPERTY()
	FString Category;

	friend bool operator==(FThumbnailData A, FThumbnailData B)
	{
		//TODO: Titles may not be guaranteed to be unique
		return A.Title.ToString() == B.Title.ToString();
	}
};

UINTERFACE(BlueprintType)
class UThumbnailListProvider : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class MODIOUGCEDITOR_API IThumbnailListProvider
{
	GENERATED_BODY()

protected:

	virtual bool NativeGetThumbnailData(TArray<FThumbnailData>& ThumbnailData, const FString& Category = "")
	{
		return false;
	}

	bool GetThumbnailData_Implementation(TArray<FThumbnailData>& ThumbnailData, const FString& Category = "")
	{
		return NativeGetThumbnailData(ThumbnailData, Category);
	}

	virtual void NativeExecute(const FThumbnailData& ThumbnailData)
	{
		
	}

	void Execute_Implementation(const FThumbnailData& ThumbnailData)
	{
		NativeExecute(ThumbnailData);
	}

public:

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "UGC|Thumbnail List Provider") 
	bool GetThumbnailData(TArray<FThumbnailData>& ThumbnailData, const FString& Category = "");

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "UGC|Thumbnail List Provider") 
	void Execute(const FThumbnailData& ThumbnailData);

};

UCLASS()
class MODIOUGCEDITOR_API UUGCThumbnailListProvider : public UObject, public IThumbnailListProvider
{
	GENERATED_BODY()

public:

	static TObjectPtr<UUGCThumbnailListProvider> Create(TArray<struct FUGCPackage> InUGCPackages);

protected:

	virtual bool NativeGetThumbnailData(TArray<FThumbnailData>& ThumbnailData, const FString& Category = "") override;

private:

	UPROPERTY()
	TArray<struct FUGCPackage> UGCPackages;

	UPROPERTY()
	TArray<FThumbnailData> Thumbnails;

};

UCLASS()
class MODIOUGCEDITOR_API UModioGuideThumbnailListProvider : public UObject, public IThumbnailListProvider
{
	GENERATED_BODY()

public:

	static TObjectPtr<UModioGuideThumbnailListProvider> Create(struct FModioGuideInfoList& GuideList);
	static TObjectPtr<UModioGuideThumbnailListProvider> Create(TArray<struct FModioGuideInfo> Guides);

protected:

	virtual bool NativeGetThumbnailData(TArray<FThumbnailData>& ThumbnailData, const FString& Category = "") override;
	virtual void NativeExecute(const FThumbnailData& ThumbnailData) override;

private:

	UPROPERTY()
	TArray<struct FModioGuideInfo> Guides;

	UPROPERTY()
	TArray<FThumbnailData> Thumbnails;

};

UCLASS()
class MODIOUGCEDITOR_API UModioRecentUGCThumbnailListProvider : public UObject, public IThumbnailListProvider
{
	GENERATED_BODY()

public:

	static TObjectPtr<UModioRecentUGCThumbnailListProvider> Create(TArray<struct FModioEditorRecentUgc> RecentUGC);

protected:

	virtual bool NativeGetThumbnailData(TArray<FThumbnailData>& ThumbnailData, const FString& Category = "") override;
	virtual void NativeExecute(const FThumbnailData& ThumbnailData) override;

private:

	static TSharedPtr<FSlateDynamicImageBrush> GetPluginThumbnail(TSharedPtr<IPlugin> Plugin);

private:

	TArray<struct FModioEditorRecentUgc> Recents;

	UPROPERTY()
	TArray<FThumbnailData> Thumbnails;

};