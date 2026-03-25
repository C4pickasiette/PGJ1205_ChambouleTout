#include "GameMode_ChambouleTout.h"
#include "PawnLauncher.h"
#include "Target.h"

AGameMode_ChambouleTout::AGameMode_ChambouleTout() {

}

void AGameMode_ChambouleTout::NotifyProjectilesCount(int32 ProjectileCount)
{
    OnProjectileCountChanged.Broadcast(ProjectileCount);

    if (ProjectileCount == 0)
    {
        FTimerHandle TimerHUDHandle;
        GetWorld()->GetTimerManager().SetTimer(TimerHUDHandle, this, &AGameMode_ChambouleTout::CallOnEndGame, 5.0f, false);
    }
}

void AGameMode_ChambouleTout::CallOnEndGame()
{
    OnEndGame.Broadcast(TotalCollisionCount);
    FTimerHandle TimerLevelHandle;
    GetWorld()->GetTimerManager().SetTimer(TimerLevelHandle, this, &AGameMode_ChambouleTout::ReloadLevel, 5.0f, false);
}

void AGameMode_ChambouleTout::ReloadLevel()
{
    // Obtention du nom du niveau actuel
    FString LevelName = UGameplayStatics::GetCurrentLevelName(this, true);

    // Rechargement du niveau
    UGameplayStatics::OpenLevel(this, FName(*LevelName));
}

void AGameMode_ChambouleTout::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
    Super::InitGame(MapName, Options, ErrorMessage);
    TotalCollisionCount = 0;
}

void AGameMode_ChambouleTout::IncreaseScore()
{
    // Incrementation de 1 de de la variable TotalCollisionCount
    TotalCollisionCount++;
    // Affichage du score mis a jour
    LogScore();
}

void AGameMode_ChambouleTout::LogScore()
{
    OnScoreChanged.Broadcast(TotalCollisionCount);
}

int32 AGameMode_ChambouleTout::GetTotalCollisionCount() const
{
    return TotalCollisionCount;
}