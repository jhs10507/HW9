// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "HW9_PlayerController.generated.h"

class UHW9_ChatInput;
/**
 * 
 */
UCLASS()
class HW9_API AHW9_PlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	virtual void BeginPlay() override;

	void SetChatMessageString(const FString& InChatMessageString);

	void PrintChatMessageString(const FString& InChatMessageString);

protected:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UHW9_ChatInput> ChatInputWidgetClass;

	UPROPERTY()
	TObjectPtr<UHW9_ChatInput> ChatInputWidgetInstance;

	FString ChatMessageString;
};
