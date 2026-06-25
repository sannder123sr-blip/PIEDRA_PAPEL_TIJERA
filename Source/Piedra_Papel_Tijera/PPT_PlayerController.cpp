// Fill out your copyright notice in the Description page of Project Settings.

#include "PPT_PlayerController.h"
#include "Piedra_Papel_TijeraGameModeBase.h"
#include "Kismet/GameplayStatics.h"

void APPT_PlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    // Teclas de Modo
    InputComponent->BindKey(EKeys::C, IE_Pressed, this, &APPT_PlayerController::SeleccionarModoCPU);
    InputComponent->BindKey(EKeys::P, IE_Pressed, this, &APPT_PlayerController::SeleccionarModoPvP);

    // Jugador 1: Teclas 1, 2, 3
    InputComponent->BindKey(EKeys::One, IE_Pressed, this, &APPT_PlayerController::P1_ElegirPiedra);
    InputComponent->BindKey(EKeys::Two, IE_Pressed, this, &APPT_PlayerController::P1_ElegirPapel);
    InputComponent->BindKey(EKeys::Three, IE_Pressed, this, &APPT_PlayerController::P1_ElegirTijera);

    // Jugador 2: Teclas 8, 9, 0
    InputComponent->BindKey(EKeys::Eight, IE_Pressed, this, &APPT_PlayerController::P2_ElegirPiedra);
    InputComponent->BindKey(EKeys::Nine, IE_Pressed, this, &APPT_PlayerController::P2_ElegirPapel);
    InputComponent->BindKey(EKeys::Zero, IE_Pressed, this, &APPT_PlayerController::P2_ElegirTijera);
}

void APPT_PlayerController::SeleccionarModoCPU()
{
    APiedra_Papel_TijeraGameModeBase* GameMode = Cast<APiedra_Papel_TijeraGameModeBase>(UGameplayStatics::GetGameMode(this));
    if (GameMode) { GameMode->CambiarModoJuego(0); } // 0 = CPU
}

void APPT_PlayerController::SeleccionarModoPvP()
{
    APiedra_Papel_TijeraGameModeBase* GameMode = Cast<APiedra_Papel_TijeraGameModeBase>(UGameplayStatics::GetGameMode(this));
    if (GameMode) { GameMode->CambiarModoJuego(1); } // 1 = 2 Jugadores
}

void APPT_PlayerController::P1_ElegirPiedra() { EnviarJugada(1, 1); }
void APPT_PlayerController::P1_ElegirPapel() { EnviarJugada(1, 2); }
void APPT_PlayerController::P1_ElegirTijera() { EnviarJugada(1, 3); }

void APPT_PlayerController::P2_ElegirPiedra() { EnviarJugada(2, 1); }
void APPT_PlayerController::P2_ElegirPapel() { EnviarJugada(2, 2); }
void APPT_PlayerController::P2_ElegirTijera() { EnviarJugada(2, 3); }

void APPT_PlayerController::EnviarJugada(int32 IDJugador, short Opcion)
{
    APiedra_Papel_TijeraGameModeBase* GameMode = Cast<APiedra_Papel_TijeraGameModeBase>(UGameplayStatics::GetGameMode(this));
    if (GameMode) { GameMode->ProcesarInput(IDJugador, Opcion); }
}