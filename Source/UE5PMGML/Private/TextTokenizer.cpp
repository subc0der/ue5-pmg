// Copyright Epic Games, Inc. All Rights Reserved.

#include "TextTokenizer.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonSerializer.h"
#include "Dom/JsonObject.h"

bool UTextTokenizer::Initialize(const FString& VocabularyPath)
{
	UE_LOG(LogTemp, Log, TEXT("TextTokenizer: Initializing with vocabulary: %s"), *VocabularyPath);

	if (!FPaths::FileExists(VocabularyPath))
	{
		UE_LOG(LogTemp, Error, TEXT("TextTokenizer: Vocabulary file not found: %s"), *VocabularyPath);
		return false;
	}

	// Load vocabulary
	if (!LoadVocabulary(VocabularyPath))
	{
		return false;
	}

	bIsInitialized = true;
	UE_LOG(LogTemp, Log, TEXT("TextTokenizer: Initialized with vocabulary size %d"), VocabularySize);
	return true;
}

bool UTextTokenizer::Tokenize(const FString& Text, TArray<int32>& OutTokenIDs, int32 MaxLength)
{
	if (!bIsInitialized)
	{
		UE_LOG(LogTemp, Error, TEXT("TextTokenizer: Not initialized"));
		return false;
	}

	OutTokenIDs.Empty();

	// Preprocess text
	FString ProcessedText = PreprocessText(Text);

	// Split into tokens
	TArray<FString> Tokens = SplitIntoTokens(ProcessedText);

	// Convert tokens to IDs
	for (const FString& Token : Tokens)
	{
		if (const int32* TokenID = TokenToID.Find(Token))
		{
			OutTokenIDs.Add(*TokenID);
		}
		else
		{
			// Unknown token - use a special UNK token ID (typically 0 or 1)
			OutTokenIDs.Add(0);
			UE_LOG(LogTemp, Warning, TEXT("TextTokenizer: Unknown token: %s"), *Token);
		}

		// Check max length
		if (MaxLength > 0 && OutTokenIDs.Num() >= MaxLength)
		{
			break;
		}
	}

	UE_LOG(LogTemp, Log, TEXT("TextTokenizer: Tokenized '%s' into %d tokens"), *Text, OutTokenIDs.Num());
	return true;
}

bool UTextTokenizer::Decode(const TArray<int32>& TokenIDs, FString& OutText)
{
	if (!bIsInitialized)
	{
		UE_LOG(LogTemp, Error, TEXT("TextTokenizer: Not initialized"));
		return false;
	}

	TArray<FString> Tokens;

	for (int32 TokenID : TokenIDs)
	{
		if (const FString* Token = IDToToken.Find(TokenID))
		{
			Tokens.Add(*Token);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("TextTokenizer: Unknown token ID: %d"), TokenID);
		}
	}

	OutText = FString::Join(Tokens, TEXT(" "));
	return true;
}

bool UTextTokenizer::LoadVocabulary(const FString& FilePath)
{
	FString JsonString;
	if (!FFileHelper::LoadFileToString(JsonString, *FilePath))
	{
		UE_LOG(LogTemp, Error, TEXT("TextTokenizer: Failed to read vocabulary file"));
		return false;
	}

	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);

	if (!FJsonSerializer::Deserialize(Reader, JsonObject) || !JsonObject.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("TextTokenizer: Failed to parse vocabulary JSON"));
		return false;
	}

	// Parse vocabulary from JSON
	// Expected format: {"token": id, ...}
	TokenToID.Empty();
	IDToToken.Empty();

	for (const auto& Pair : JsonObject->Values)
	{
		int32 TokenID = static_cast<int32>(Pair.Value->AsNumber());
		FString Token = Pair.Key;

		TokenToID.Add(Token, TokenID);
		IDToToken.Add(TokenID, Token);
	}

	VocabularySize = TokenToID.Num();

	UE_LOG(LogTemp, Log, TEXT("TextTokenizer: Loaded %d tokens from vocabulary"), VocabularySize);
	return true;
}

FString UTextTokenizer::PreprocessText(const FString& Text) const
{
	// Basic text preprocessing:
	// 1. Convert to lowercase
	// 2. Trim whitespace
	// 3. Remove extra spaces

	FString Processed = Text.ToLower().TrimStartAndEnd();

	// Replace multiple spaces with single space
	while (Processed.Contains(TEXT("  ")))
	{
		Processed = Processed.Replace(TEXT("  "), TEXT(" "));
	}

	return Processed;
}

TArray<FString> UTextTokenizer::SplitIntoTokens(const FString& Text) const
{
	TArray<FString> Tokens;

	// Simple whitespace tokenization
	// For production, you would use BPE (Byte Pair Encoding) or similar

	Text.ParseIntoArray(Tokens, TEXT(" "), true);

	return Tokens;
}
