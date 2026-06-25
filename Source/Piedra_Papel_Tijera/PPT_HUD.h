// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "PPT_HUD.generated.h"

UCLASS()
class PIEDRA_PAPEL_TIJERA_API APPT_HUD : public AHUD
{
    GENERATED_BODY()

public:
    // Esta función nativa se ejecuta cada frame para dibujar en pantalla
    virtual void DrawHUD() override;
};
