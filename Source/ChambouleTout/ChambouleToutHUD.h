// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GameplayWidget.h"
#include "EndScreenWidget.h"
#include "GameMode_ChambouleTout.h"
#include "PawnLauncher.h"
#include "ChambouleToutHUD.generated.h"

/**
 * 
 */
UCLASS()
class CHAMBOULETOUT_API AChambouleToutHUD : public AHUD
{
	GENERATED_BODY()
	
public:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UGameplayWidget> GameplayWidgetBP;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UEndScreenWidget> EndScreenWidgetBP;

	UFUNCTION()
	void UpdateScore(int32 NewScore);
	UFUNCTION()
	void UpdateProjectilesCount(int32 NewProjectiles);
	UFUNCTION()
	void ShowLevelEnding(int32 FinalScore);
	
private:
	UPROPERTY()
	UGameplayWidget* GameplayWidget;

	UPROPERTY()
	UEndScreenWidget* EndScreenWidget;
};
