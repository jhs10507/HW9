// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HW9_ChatInput.h"

#include "Components/EditableTextBox.h"
#include "Player/HW9_PlayerController.h"

void UHW9_ChatInput::NativeConstruct()
{
	Super::NativeConstruct();

	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(
		this, &ThisClass::OnchatInputTextCommitted) == false)
	{
		EditableTextBox_ChatInput->OnTextCommitted.AddDynamic(this, &ThisClass::OnchatInputTextCommitted);
	}
}

void UHW9_ChatInput::NativeDestruct()
{
	Super::NativeDestruct();

	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnchatInputTextCommitted) == true)
	{
		EditableTextBox_ChatInput->OnTextCommitted.RemoveDynamic(this, &ThisClass::OnchatInputTextCommitted);
	}
}

void UHW9_ChatInput::OnchatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (CommitMethod == ETextCommit::OnEnter)
	{
		APlayerController* OwningPlayerController = GetOwningPlayer();
		if (IsValid(OwningPlayerController) == true)
		{
			AHW9_PlayerController* OwningHW9_PlayerController = Cast<AHW9_PlayerController>(OwningPlayerController);
			if (IsValid(OwningHW9_PlayerController) == true)
			{
				OwningHW9_PlayerController->SetChatMessageString(Text.ToString());

				EditableTextBox_ChatInput->SetText(FText());
			}
		}
	}
}
