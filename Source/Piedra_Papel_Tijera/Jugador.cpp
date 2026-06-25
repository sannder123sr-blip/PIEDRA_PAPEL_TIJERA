// Fill out your copyright notice in the Description page of Project Settings.

#include "Jugador.h"

UJugador::UJugador()
{
    opcionJugada = 0;
    puntaje = 0;
    nombre = TEXT("Default");
}

void UJugador::Inicializar(FString InNombre, int32 PuntajeInicial)
{
    nombre = InNombre;
    puntaje = PuntajeInicial;
}

void UJugador::seleccionar(short eleccion)
{
    // Selección (1: Piedra, 2: Papel, 3: Tijera)
    if (eleccion >= 1 && eleccion <= 3)
    {
        opcionJugada = eleccion;
    }
    else
    {
        opcionJugada = 1; // Por defecto Piedra si el valor es inválido
    }
}

FString UJugador::traducir()
{
    switch (opcionJugada)
    {
    case 1: return TEXT("()"); // Piedra
    case 2: return TEXT("[]"); // Papel
    case 3: return TEXT("8<"); // Tijera
    default: return TEXT("[ ]");
    }
}

int32 UJugador::evaluar(UJugador* contrario)
{
    if (this->opcionJugada == contrario->opcionJugada)
    {
        return 0; // Empate técnico
    }

    // Reglas tradicionales del juego
    if ((this->opcionJugada == 1 && contrario->opcionJugada == 3) || // Piedra gana a Tijera
        (this->opcionJugada == 2 && contrario->opcionJugada == 1) || // Papel gana a Piedra
        (this->opcionJugada == 3 && contrario->opcionJugada == 2))   // Tijera gana a Papel
    {
        return 1; // Gana el objeto actual (this)
    }

    return -1; // Pierde el objeto actual (gana el contrario)
}

void UJugador::jugar(UJugador* contrario)
{
    // 1. Invocar internamente al método evaluar
    int32 resultado = evaluar(contrario);

    // 2. Utilizar el método traducir() para mostrar visualmente el duelo
    FString mensajeDuelo = FString::Printf(TEXT("%s %s VS %s %s"),
        *this->nombre, *this->traducir(),
        *contrario->nombre, *contrario->traducir());
    UE_LOG(LogTemp, Warning, TEXT("%s"), *mensajeDuelo);

    // 3. Gestión de Puntos
    if (resultado == 1)
    {
        this->puntaje++;
        // 4. Imprimir el mensaje del ganador
        UE_LOG(LogTemp, Warning, TEXT(">>> RESULTADO: ¡%s gana la ronda!"), *this->nombre);
    }
    else if (resultado == -1)
    {
        contrario->puntaje++;
        // 4. Imprimir el mensaje del ganador
        UE_LOG(LogTemp, Warning, TEXT(">>> RESULTADO: ¡%s gana la ronda!"), *contrario->nombre);
    }
    else
    {
        // 4. Imprimir mensaje de empate
        UE_LOG(LogTemp, Warning, TEXT(">>> RESULTADO: Empate técnico."));
    }
}

float UJugador::obtenerEficiencia(int32 nroPartidas)
{
    if (nroPartidas <= 0) return 0.0f;
    // Conversión a float para representar los decimales correctamente
    return (static_cast<float>(puntaje) / static_cast<float>(nroPartidas)) * 100.0f;
}