// Fill out your copyright notice in the Description page of Project Settings.

#include "GameManager.h"

UGameManager::UGameManager()
{
    bJugador1Listo = false;
    bJugador2Listo = false;
    ModoActual = EModoJuego::ModoCPU;
    VictoriasP1 = 0;
    VictoriasP2 = 0;
}

// AQUÍ ESTÁ LA FUNCIÓN QUE FALTABA
void UGameManager::ReiniciarMarcador()
{
    VictoriasP1 = 0;
    VictoriasP2 = 0;
    bJugador1Listo = false;
    bJugador2Listo = false;
}

void UGameManager::InicializarArbitro(EModoJuego NuevoModo)
{
    ModoActual = NuevoModo;

    Jugador1 = NewObject<UJugador>(this);
    Jugador1->Inicializar(TEXT("Jugador 1"));

    Jugador2 = NewObject<UJugador>(this);
    if (ModoActual == EModoJuego::ModoCPU)
    {
        Jugador2->Inicializar(TEXT("CPU Bot"));
    }
    else
    {
        Jugador2->Inicializar(TEXT("Jugador 2"));
    }
}

void UGameManager::RegistrarJugada(int32 IDJugador, short Eleccion)
{
    if (IDJugador == 1 && !bJugador1Listo)
    {
        Jugador1->seleccionar(Eleccion);
        bJugador1Listo = true;
        UE_LOG(LogTemp, Warning, TEXT("Árbitro: Jugador 1 eligió %s"), *Jugador1->traducir());

        // Si es modo CPU, la computadora elige instantáneamente
        if (ModoActual == EModoJuego::ModoCPU)
        {
            Jugador2->seleccionar(FMath::RandRange(1, 3));
            bJugador2Listo = true;
            UE_LOG(LogTemp, Warning, TEXT("Árbitro: CPU eligió %s"), *Jugador2->traducir());
        }
    }
    else if (IDJugador == 2 && !bJugador2Listo && ModoActual == EModoJuego::Modo2Jugadores)
    {
        Jugador2->seleccionar(Eleccion);
        bJugador2Listo = true;
        UE_LOG(LogTemp, Warning, TEXT("Árbitro: Jugador 2 eligió %s"), *Jugador2->traducir());
    }
}

bool UGameManager::EstanListos()
{
    return bJugador1Listo && bJugador2Listo;
}

int32 UGameManager::EjecutarDuelo()
{
    if (!EstanListos()) return 0;

    // Usamos la lógica de la clase Jugador que creaste
    Jugador1->jugar(Jugador2);

    // Calculamos el ganador para retornar al GameMode y sumamos victorias
    int32 ResultadoVisual = 0;
    short Opcion1 = Jugador1->GetOpcionJugada();
    short Opcion2 = Jugador2->GetOpcionJugada();

    if ((Opcion1 == 1 && Opcion2 == 3) || (Opcion1 == 2 && Opcion2 == 1) || (Opcion1 == 3 && Opcion2 == 2))
    {
        ResultadoVisual = 1; // Gana P1
        VictoriasP1++;       // Sumamos punto a P1
    }
    else if (Opcion1 != Opcion2)
    {
        ResultadoVisual = -1; // Gana P2
        VictoriasP2++;        // Sumamos punto a P2
    }

    // Reiniciar banderitas para la siguiente ronda
    bJugador1Listo = false;
    bJugador2Listo = false;

    return ResultadoVisual;
}

short UGameManager::GetOpcionP1()
{
    return Jugador1 ? Jugador1->GetOpcionJugada() : 1;
}

short UGameManager::GetOpcionP2()
{
    return Jugador2 ? Jugador2->GetOpcionJugada() : 1;
}