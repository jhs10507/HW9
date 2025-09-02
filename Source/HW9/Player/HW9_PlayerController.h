// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "HW9_PlayerController.generated.h"

class UHW9_ChatInput;
class UUserWidget;
/**
 * 
 */
UCLASS()
class HW9_API AHW9_PlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AHW9_PlayerController();

	virtual void BeginPlay() override;

	void SetChatMessageString(const FString& InChatMessageString);

	void PrintChatMessageString(const FString& InChatMessageString);

	UFUNCTION(Client, Reliable)
	void ClientRPCPrintChatMessageString(const FString& InChatMessageString);

	UFUNCTION(Server, Reliable)
	void ServerRPCPrintChatMessageString(const FString& InChatMessageString);

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UHW9_ChatInput> ChatInputWidgetClass;

	UPROPERTY()
	TObjectPtr<UHW9_ChatInput> ChatInputWidgetInstance;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> NotificationTextWidgetClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> NotificationTextWidgetInstance;

public:
	FString ChatMessageString;

	UPROPERTY(Replicated, BlueprintReadOnly)
	FText NotificationText;
};
