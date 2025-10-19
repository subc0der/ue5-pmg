// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "TextTokenizer.generated.h"

/**
 * Text Tokenizer
 * Converts text prompts into token IDs for model input
 */
UCLASS(BlueprintType)
class UE5PMGML_API UTextTokenizer : public UObject
{
	GENERATED_BODY()

public:
	/**
	 * Initialize tokenizer with vocabulary file
	 * @param VocabularyPath Path to vocabulary JSON file
	 * @return True if initialization succeeded
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|ML")
	bool Initialize(const FString& VocabularyPath);

	/**
	 * Tokenize a text string into token IDs
	 * @param Text Input text to tokenize
	 * @param OutTokenIDs Array of token IDs
	 * @param MaxLength Maximum number of tokens (0 = no limit)
	 * @return True if tokenization succeeded
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|ML")
	bool Tokenize(const FString& Text, TArray<int32>& OutTokenIDs, int32 MaxLength = 0);

	/**
	 * Decode token IDs back to text
	 * @param TokenIDs Array of token IDs
	 * @param OutText Decoded text string
	 * @return True if decoding succeeded
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|ML")
	bool Decode(const TArray<int32>& TokenIDs, FString& OutText);

	/**
	 * Get vocabulary size
	 */
	UFUNCTION(BlueprintPure, Category = "PMG|ML")
	int32 GetVocabularySize() const { return VocabularySize; }

	/**
	 * Check if tokenizer is initialized
	 */
	UFUNCTION(BlueprintPure, Category = "PMG|ML")
	bool IsInitialized() const { return bIsInitialized; }

protected:
	/** Whether tokenizer is initialized */
	UPROPERTY()
	bool bIsInitialized = false;

	/** Size of vocabulary */
	UPROPERTY()
	int32 VocabularySize = 0;

	/** Token to ID mapping */
	UPROPERTY()
	TMap<FString, int32> TokenToID;

	/** ID to token mapping */
	UPROPERTY()
	TMap<int32, FString> IDToToken;

	/**
	 * Load vocabulary from JSON file
	 */
	bool LoadVocabulary(const FString& FilePath);

	/**
	 * Perform basic text preprocessing
	 */
	FString PreprocessText(const FString& Text) const;

	/**
	 * Split text into tokens (basic whitespace splitting)
	 */
	TArray<FString> SplitIntoTokens(const FString& Text) const;
};
