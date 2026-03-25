// Fill out your copyright notice in the Description page of Project Settings.


#include "ChambouleToutHUD.h"

void AChambouleToutHUD::BeginPlay()
{
	Super::BeginPlay();

    if (!GameplayWidgetBP) return;

    // Création et affichage du widget
    GameplayWidget = CreateWidget<UGameplayWidget>(GetWorld(), GameplayWidgetBP);
    if (GameplayWidget)
    {
        GameplayWidget->AddToViewport(); 
    }

    if (!EndScreenWidgetBP) return;

    // Création du widget
    EndScreenWidget = CreateWidget<UEndScreenWidget>(GetWorld(), EndScreenWidgetBP);
    
    // Abonnement au GameMode
    if (AGameMode_ChambouleTout* GM = Cast<AGameMode_ChambouleTout>(UGameplayStatics::GetGameMode(this)))
    {
        GM->OnScoreChanged.AddDynamic(this, &AChambouleToutHUD::UpdateScore);
        GM->OnEndGame.AddDynamic(this, &AChambouleToutHUD::ShowLevelEnding);
        GM->OnProjectileCountChanged.AddDynamic(this, &AChambouleToutHUD::UpdateProjectilesCount);

        UpdateScore(GM->GetTotalCollisionCount());
    }
}

void AChambouleToutHUD::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    Super::EndPlay(EndPlayReason);

    if (AGameMode_ChambouleTout* GM = Cast<AGameMode_ChambouleTout>(UGameplayStatics::GetGameMode(this)))
    {
        GM->OnScoreChanged.RemoveDynamic(this, &AChambouleToutHUD::UpdateScore);
        GM->OnEndGame.RemoveDynamic(this, &AChambouleToutHUD::ShowLevelEnding);
        GM->OnProjectileCountChanged.RemoveDynamic(this, &AChambouleToutHUD::UpdateProjectilesCount);
    }
}

void AChambouleToutHUD::UpdateScore(int32 NewScore)
{
    if (GameplayWidget)
    {
        GameplayWidget->OnScoreUpdated(NewScore);
    }
}

void AChambouleToutHUD::UpdateProjectilesCount(int32 NewProjectiles)
{
    if (GameplayWidget)
    {
        GameplayWidget->OnProjectileUpdated(NewProjectiles);
    }
}

void AChambouleToutHUD::ShowLevelEnding(int32 FinalScore)
{
    if (GameplayWidget)
    {
        GameplayWidget->RemoveFromParent();
    }

    // Ajoute l'écran de fin
    if (EndScreenWidget)
    {
        EndScreenWidget->AddToViewport();
        EndScreenWidget->OnLevelEnding(FinalScore);
    }
}
