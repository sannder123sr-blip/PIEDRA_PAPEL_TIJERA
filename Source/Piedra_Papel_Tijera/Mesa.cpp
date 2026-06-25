// Fill out your copyright notice in the Description page of Project Settings.

#include "Mesa.h"

AMesa::AMesa()
{
	bEsMesa = true; // Indicamos que este objeto es la mesa, para evitar partículas

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/Modelos/Mesa/Meshy_AI_Piedra_Papel_o_Tijer_0624172446_texture.Meshy_AI_Piedra_Papel_o_Tijer_0624172446_texture'"));
    if (MeshAsset.Succeeded()) { MallaVisual->SetStaticMesh(MeshAsset.Object); }
}