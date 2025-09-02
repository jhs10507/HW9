// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/HW9_PlayerController.h"
#include "UI/HW9_ChatInput.h"
#include "Kismet/KismetSystemLibrary.h"
#include "HW9.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Game/HW9_GameModeBase.h"
#include "Player/HW9_PlayerState.h"
#include "Net/UnrealNetwork.h"

AHW9_PlayerController::AHW9_PlayerController()
{
	bReplicates = true;
}

void AHW9_PlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController() == false)
	{
		return;
	}

	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);

	if (IsValid(ChatInputWidgetClass) == true)
	{
		ChatInputWidgetInstance = CreateWidget<UHW9_ChatInput>(this, ChatInputWidgetClass);
		if (IsValid(ChatInputWidgetInstance) == true)
		{
			ChatInputWidgetInstance->AddToViewport();
		}
	}

	if (IsValid(NotificationTextWidgetClass) == true)
	{
		NotificationTextWidgetInstance = CreateWidget<UUserWidget>(this, NotificationTextWidgetClass);
		if (IsValid(NotificationTextWidgetInstance) == true)
		{
			NotificationTextWidgetInstance->AddToViewport();
		}
	}
}

void AHW9_PlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	ChatMessageString = InChatMessageString;

	//PrintChatMessageString(ChatMessageString);
	if (IsLocalController() == true)
	{
		//ServerRPCPrintChatMessageString(InChatMessageString);

		AHW9_PlayerState* HW9PS = GetPlayerState<AHW9_PlayerState>();
		if (IsValid(HW9PS) == true)
		{
			//FString CombinedMessageString = HW9PS->PlayerNameString + TEXT(": ") + InChatMessageString;
			FString CombinedMessageString = HW9PS->GetPlayerInfoString() + TEXT(": ") + InChatMessageString;

			ServerRPCPrintChatMessageString(CombinedMessageString);
		}
	}
}

void AHW9_PlayerController::PrintChatMessageString(const FString& InChatMessageString)
{
	ChatXFuntionLibrary::MyPrintString(this, InChatMessageString, 10.f);
}

void AHW9_PlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, NotificationText);
}

void AHW9_PlayerController::ClientRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	PrintChatMessageString(InChatMessageString);
}

void AHW9_PlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	if (IsValid(GM) == true)
	{
		AHW9_GameModeBase* HW9GM = Cast<AHW9_GameModeBase>(GM);
		if (IsValid(HW9GM) == true)
		{
			HW9GM->PrintChatMessageString(this, InChatMessageString);
		}
	}
}
