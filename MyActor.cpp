// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"

// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();
	
	int32 EventCount = 0; // 이벤트 터진 횟수
	float Distance = 0.0; // 거리

	SetActorLocation(FVector(0, 0, 50)); // cube 위치 0, 0, 50에서 시작
	for (int32 i = 0; i < 10; i++) // 10번 반복!
	{
		if (GEngine) // 현재n번째 이동
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("%dMove! "), i + 1));
		}
		UE_LOG(LogTemp, Warning, TEXT("%dMove! "), i + 1);

		Distance += TriggerEvent(EventCount); // 50% 확률로 이벤트가 터지면 카운트, Move함수 호출, 거리 저장

		Turn(); // Turn함수는 상시 호출

		FVector CurrentLocation = GetActorLocation(); // Move
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, CurrentLocation.ToCompactString()); // -1 안넣으면 첫번째 줄에 전부 적음, 5초동안 보이기
		}
		UE_LOG(LogTemp, Warning, TEXT("Location = %s"), *CurrentLocation.ToCompactString()); // TEXT안에 ("Location = %s") 이런식으로 작성 가능

		FRotator CurrentRotation = GetActorRotation(); // Turn
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, CurrentRotation.ToCompactString());
		}
		UE_LOG(LogTemp, Warning, TEXT("RoTation = %s"), *CurrentRotation.ToCompactString());
	}

	if (GEngine) // 총 이동거리, 이벤트카운트 출력
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("Total moving distance: %f"), Distance));
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("EventCount : %d"), EventCount));
	}
	UE_LOG(LogTemp, Warning, TEXT("Distance: %f"), Distance);
	UE_LOG(LogTemp, Warning, TEXT("Event: %d"), EventCount);

}

void AMyActor::Move()
{
	FVector Target;
	Target.X = FMath::FRandRange(-50.0, 50.0); // x축 -50 ~ 50 이동
	Target.Y = FMath::FRandRange(-50.0, 50.0); // y축 -50 ~ 50 이동
	Target.Z = 0; // z 건드리면 땅 아래로 들어갈수도 있어서 안건드림

	AddActorWorldOffset(Target);
}

void AMyActor::Turn()
{
	FRotator DeltaRotation;
	DeltaRotation.Yaw = FMath::FRandRange(-180.0, 180.0);
	DeltaRotation.Pitch = 0;
	DeltaRotation.Roll = 0;

	AddActorWorldRotation(DeltaRotation);
}

float AMyActor::TriggerEvent(int32& EC)
{
	FVector StartingPoint; // 시작위치
	FVector ArrivalPoint; // 도착위치

	if(FMath::RandRange(0, 1))
	{
		StartingPoint = GetActorLocation(); // 현재위치
		EC++;
		Move();
		ArrivalPoint = GetActorLocation(); // 이동한 위치
	}

	return FVector::Dist(StartingPoint, ArrivalPoint);
}

