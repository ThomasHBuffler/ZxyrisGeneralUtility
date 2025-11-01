// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ZxyrisDataFunctions.generated.h"

UCLASS()
class ZXYRISHELPERS_API UZxyrisDataFunctions : public UObject
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, CustomThunk, Category = "Utilities|Struct", 
		meta = (CustomStructureParam = "StructValue"))
	static int32 GetStructHash(const FName StructValue);

	// The actual implementation
	DECLARE_FUNCTION(execGetStructHash)
	{
		// Get the struct parameter from the Blueprint stack
		Stack.MostRecentProperty = nullptr;
		Stack.StepCompiledIn<FStructProperty>(nullptr);
        
		void* StructAddr = Stack.MostRecentPropertyAddress;
		FStructProperty* StructProperty = CastField<FStructProperty>(Stack.MostRecentProperty);
        
		P_FINISH; // End parameter processing
        
		if (StructProperty && StructAddr)
		{
			// Get the UScriptStruct
			UScriptStruct* ScriptStruct = StructProperty->Struct;
            
			// Calculate hash
			uint32 Hash = ScriptStruct->GetStructTypeHash(StructAddr);
            
			*(int32*)RESULT_PARAM = (int32)Hash;
		}
		else
		{
			*(int32*)RESULT_PARAM = 0;
		}
	}
	UFUNCTION(BlueprintPure, Category = "Utilities|StructValue", DisplayName=HasCombine)
	static int32 BP_HashCombine(int32 A, int32 B) 
	{ return HashCombine(A,B); }
};
