// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PPT_PlayerController.generated.h"

UCLASS()
class PIEDRA_PAPEL_TIJERA_API APPT_PlayerController : public APlayerController
{
    GENERATED_BODY()

protected:
    virtual void SetupInputComponent() override;

private:
    // Selección de Modos
    void SeleccionarModoCPU();
    void SeleccionarModoPvP();

    // Inputs
    void P1_ElegirPiedra();
    void P1_ElegirPapel();
    void P1_ElegirTijera();

    void P2_ElegirPiedra();
    void P2_ElegirPapel();
    void P2_ElegirTijera();

    void EnviarJugada(int32 IDJugador, short Opcion);
};
