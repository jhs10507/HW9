// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/HW9_GameStateBase.h"

#include "Kismet/GameplayStatics.h"
#include "Player/HW9_PlayerController.h"

void AHW9_GameStateBase::MulticastRPCBroadcastLoginMessage_Implementation(const FString& InNameString)
{
	if (HasAuthority() == false)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (IsValid(PC) == true)
		{
			AHW9_PlayerController* HW9PC = Cast<AHW9_PlayerController>(PC);
			if (IsValid(HW9PC) == true)
			{
				FString NotificationString = InNameString + TEXT("has joined the game.");
				HW9PC->PrintChatMessageString(NotificationString);
			}
		}
	}
}