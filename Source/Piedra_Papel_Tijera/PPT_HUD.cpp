// Fill out your copyright notice in the Description page of Project Settings.

#include "PPT_HUD.h"
#include "Engine/Canvas.h"
#include "Piedra_Papel_TijeraGameModeBase.h"
#include "GameManager.h"

void APPT_HUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas) return;

    APiedra_Papel_TijeraGameModeBase* GM = Cast<APiedra_Papel_TijeraGameModeBase>(GetWorld()->GetAuthGameMode());
    if (!GM) return;

    float CentroX = Canvas->SizeX / 2.0f;
    float CentroY = Canvas->SizeY / 2.0f;

    if (!GM->bJuegoIniciado)
    {
        DrawText(TEXT("--- ELIJA MODO DE JUEGO ---"), FLinearColor::White, CentroX - 220, CentroY - 100, nullptr, 2.0f);
        DrawText(TEXT("Pulse [C] para Modo CPU"), FLinearColor::Yellow, CentroX - 160, CentroY, nullptr, 1.5f);
        DrawText(TEXT("Pulse [P] para 2 Jugadores"), FLinearColor::Green, CentroX - 170, CentroY + 50, nullptr, 1.5f);
    }
    else
    {
        DrawText(TEXT("AL MEJOR DE 3 RONDAS"), FLinearColor::Yellow, 50, 30, nullptr, 1.2f);
        DrawText(TEXT("J1: [1] Piedra | [2] Papel | [3] Tijera"), FLinearColor::Green, 50, 70, nullptr, 1.2f);
        DrawText(TEXT("J2: [8] Piedra | [9] Papel | [0] Tijera"), FLinearColor::Red, 50, 100, nullptr, 1.2f);

        if (GM->GetArbitro())
        {
            FString Marcador = FString::Printf(TEXT("MARCADOR: J1 [%d] - [%d] J2"), GM->GetArbitro()->VictoriasP1, GM->GetArbitro()->VictoriasP2);
            DrawText(Marcador, FLinearColor::White, CentroX - 150, 30, nullptr, 1.8f);
        }

        // AVISOS DINÁMICOS DE TIEMPO Y PUNTOS
        if (!GM->MensajeRonda.IsEmpty())
        {
            // Muestra si ganaste punto o fue empate durante la explosión
            DrawText(GM->MensajeRonda, FLinearColor::Red, CentroX - 200, CentroY + 150, nullptr, 1.8f);
        }
        else if (GM->bEvaluando)
        {
            DrawText(TEXT("¡VERIFICANDO GANADOR!"), FLinearColor::Yellow, CentroX - 150, CentroY + 150, nullptr, 1.5f);
        }
        else if (GM->GetArbitro()->ModoActual == EModoJuego::Modo2Jugadores)
        {
            if (!GM->bTurnoP1 && !GM->bTurnoP2)
            {
                DrawText(TEXT("Ocultando jugada del P1..."), FLinearColor::Gray, CentroX - 150, CentroY + 150, nullptr, 1.3f);
            }
            else if (GM->bTurnoP2)
            {
                DrawText(TEXT("¡TURNO DEL JUGADOR 2!"), FLinearColor::Red, CentroX - 150, CentroY + 150, nullptr, 1.5f);
            }
        }

        // MENSAJE DE VICTORIA FINAL
        if (!GM->MensajeGanadorFinal.IsEmpty())
        {
            DrawText(GM->MensajeGanadorFinal, FLinearColor::White, CentroX - 250, CentroY - 50, nullptr, 2.5f);
            DrawText(TEXT("Pulse [C] o [P] para jugar otra vez"), FLinearColor::Yellow, CentroX - 190, CentroY + 50, nullptr, 1.5f);
        }
    }
}