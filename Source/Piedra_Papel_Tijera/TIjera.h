// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Objetos.h"
#include "Tijera.generated.h"

UCLASS()
class PIEDRA_PAPEL_TIJERA_API ATijera : public AObjetos
{
    GENERATED_BODY()
public:
    ATijera();
    virtual void ReaccionarSeleccion() override;
};
