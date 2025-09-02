// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "HW9_GameModeBase.generated.h"

class AHW9_PlayerController;
/**
 * 
 */
UCLASS()
class HW9_API AHW9_GameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	virtual void OnPostLogin(AController* NewPlayer) override;

	FString GenerateSecretNumber();

	bool IsGuessNumberString(const FString& InNumberString);

	FString JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString);

	virtual void BeginPlay() override;

	void PrintChatMessageString(AHW9_PlayerController* InChattingPlayerController, const FString& InChatMessageString);

	void ResetGame();

	void JudgeGame(AHW9_PlayerController* InChattingPlayerController, int InStrikeCount);

	void IncreaseGuessCount(AHW9_PlayerController* InChattingPlayerController);

protected:
	FString SecretNumberString;

	TArray<TObjectPtr<AHW9_PlayerController>> AllPlayerControllers;
};
