// Fill out your copyright notice in the Description page of Project Settings.


#include "ZxyrisAnimFunctions.h"

#include "Animation/AnimMetaData.h"

UAnimSequence* UZxyrisAnimFunctions::GetCurrentAnimSequenceFromMontage(UAnimMontage* InMontage, UAnimInstance* AnimInstance)
{
	if (!InMontage || !AnimInstance)
	{
		return nullptr;
	}

	// Get the montage instance for the active montage
	FAnimMontageInstance* MontageInstance = AnimInstance->GetActiveMontageInstance();
    
	if (!MontageInstance || MontageInstance->Montage != InMontage)
	{
		return nullptr;
	}

	// Get current position in the montage
	float CurrentPosition = MontageInstance->GetPosition();
    
	// Find which track and segment we're currently in
	for (const FSlotAnimationTrack& Track : InMontage->SlotAnimTracks)
	{
		for (const FAnimSegment& Segment : Track.AnimTrack.AnimSegments)
		{
			// Check if current position falls within this segment
			if (CurrentPosition >= Segment.StartPos && CurrentPosition < Segment.StartPos + Segment.GetLength())
			{
				// Get the anim reference and cast to UAnimSequence
				if (UAnimSequenceBase* AnimSeqBase = Segment.GetAnimReference())
				{
					return Cast<UAnimSequence>(AnimSeqBase);
				}
			}
		}
	}

	return nullptr;
}

UAnimSequence* UZxyrisAnimFunctions::GetAnimSequenceFromMontageSlot(UAnimMontage* InMontage, FName SlotName, float Position)
{
	if (!InMontage)
	{
		return nullptr;
	}

	for (const FSlotAnimationTrack& Track : InMontage->SlotAnimTracks)
	{
		if (Track.SlotName == SlotName)
		{
			for (const FAnimSegment& Segment : Track.AnimTrack.AnimSegments)
			{
				if (Position >= Segment.StartPos && Position < Segment.StartPos + Segment.GetLength())
				{
					return Cast<UAnimSequence>(Segment.GetAnimReference());
				}
			}
		}
	}

	return nullptr;
}

TArray<UAnimMetaData*> UZxyrisAnimFunctions::FindAllMetaDataByClass(UAnimationAsset* AnimInstance, const TSubclassOf<UAnimMetaData> MetaDataClass)
{
	TArray<UAnimMetaData*> FoundMetaData;

	if (UClass* TargetClass = MetaDataClass.Get())
	{
		for (UAnimMetaData* MetaDataInstance : AnimInstance->GetMetaData())
		{
			if (MetaDataInstance && MetaDataInstance->IsA(TargetClass))
			{
				FoundMetaData.Add(MetaDataInstance);
			}
		}
	}

	return FoundMetaData;
}

int32 UZxyrisAnimFunctions::GetNumberOfFrames(const UAnimSequenceBase* AnimationSequence)
{
	if (!AnimationSequence)
	{
		return 0;
	}

	return AnimationSequence->GetNumberOfSampledKeys();
}

int32 UZxyrisAnimFunctions::GetFrameAtTime(const UAnimSequenceBase* AnimationSequence, float Time)
{
	if (!AnimationSequence)
	{
		return 0;
	}

	const float SequenceLength = AnimationSequence->GetPlayLength();
	const int32 NumFrames = AnimationSequence->GetNumberOfSampledKeys();
    
	// Clamp time to valid range
	Time = FMath::Clamp(Time, 0.0f, SequenceLength);
    
	// Calculate frame index
	if (SequenceLength > 0.0f && NumFrames > 1)
	{
		return FMath::RoundToInt((Time / SequenceLength) * (NumFrames - 1));
	}
    
	return 0;
}

float UZxyrisAnimFunctions::GetTimeAtFrame(const UAnimSequenceBase* AnimationSequence, int32 Frame)
{
	if (!AnimationSequence)
	{
		return 0.0f;
	}

	const int32 NumFrames = AnimationSequence->GetNumberOfSampledKeys();
	const float SequenceLength = AnimationSequence->GetPlayLength();
    
	// Clamp frame to valid range
	Frame = FMath::Clamp(Frame, 0, NumFrames - 1);
    
	if (NumFrames > 1)
	{
		return (static_cast<float>(Frame) / (NumFrames - 1)) * SequenceLength;
	}
    
	return 0.0f;
}

FFrameRate UZxyrisAnimFunctions::GetFrameRate(const UAnimSequenceBase* AnimationSequence)
{
	if (!AnimationSequence)
	{
		return FFrameRate(30, 1); // Default fallback
	}

	return AnimationSequence->GetSamplingFrameRate();
}