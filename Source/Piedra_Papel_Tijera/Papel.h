// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Objetos.h"
#include "Papel.generated.h"

UCLASS()
class PIEDRA_PAPEL_TIJERA_API APapel : public AObjetos
{
    GENERATED_BODY()
public:
    APapel();
    virtual void ReaccionarSeleccion() override;
};
