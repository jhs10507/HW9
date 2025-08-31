// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/HW9_PlayerController.h"
#include "UI/HW9_ChatInput.h"
#include "Kismet/KismetSystemLibrary.h"
#include "HW9.h"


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
}

void AHW9_PlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	ChatMessageString = InChatMessageString;

	PrintChatMessageString(ChatMessageString);
}

void AHW9_PlayerController::PrintChatMessageString(const FString& InChatMessageString)
{
	//UKismetSystemLibrary::PrintString(this, ChatMessageString, true, true, FLinearColor::Red, 5.0f);

	FString NetModeString = ChatXFuntionLibrary::GetNetModeString(this);
	FString CombinedMessageString = FString::Printf(TEXT("%s : %s"), *NetModeString, *InChatMessageString);

	ChatXFuntionLibrary::MyPrintString(this, CombinedMessageString, 10.f);
}
