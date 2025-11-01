// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ZxyrisAnimFunctions.generated.h"

UCLASS()
class ZXYRISHELPERS_API UZxyrisAnimFunctions : public UObject
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Zxyris|Helpers|Animation")
	static UAnimSequence* GetCurrentAnimSequenceFromMontage(UAnimMontage* InMontage, UAnimInstance* AnimInstance);
	
	UFUNCTION(BlueprintCallable, Category = "Zxyris|Helpers|Animation")
	static UAnimSequence* GetAnimSequenceFromMontageSlot(UAnimMontage* InMontage, FName SlotName, float Position);

	UFUNCTION(BlueprintCallable, Category = "Zxyris|Helpers|Animation")
	static TArray<UAnimMetaData*> FindAllMetaDataByClass(UAnimationAsset* AnimInstance, const TSubclassOf<UAnimMetaData> MetaDataClass);

	UFUNCTION(BlueprintPure, Category = "Zxyris|Animation")
	static int32 GetNumberOfFrames(const UAnimSequenceBase* AnimationSequence);

	UFUNCTION(BlueprintPure, Category = "Zxyris|Animation")
	static int32 GetFrameAtTime(const UAnimSequenceBase* AnimationSequence, float Time);

	UFUNCTION(BlueprintPure, Category = "Zxyris|Animation")
	static float GetTimeAtFrame(const UAnimSequenceBase* AnimationSequence, int32 Frame);

	UFUNCTION(BlueprintPure, Category = "Zxyris|Animation")
	static FFrameRate GetFrameRate(const UAnimSequenceBase* AnimationSequence);
};
