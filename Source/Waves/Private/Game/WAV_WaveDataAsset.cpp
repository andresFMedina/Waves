// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WAV_WaveDataAsset.h"

#include "Character/WAV_Enemy.h"
#include "Curves/CurveFloat.h"

int32 UWAV_WaveDataAsset::GetEnemyCount(int32 Wave) const
{
	const float Count = EnemyCountCurve ? EnemyCountCurve->GetFloatValue(Wave) : 2.f + Wave;
	return FMath::Max(1, FMath::RoundToInt(Count));
}

int32 UWAV_WaveDataAsset::GetEnemyLevel(int32 Wave) const
{
	const float Level = EnemyLevelCurve ? EnemyLevelCurve->GetFloatValue(Wave) : static_cast<float>(Wave);
	return FMath::Max(1, FMath::FloorToInt(Level));
}

TSubclassOf<AWAV_Enemy> UWAV_WaveDataAsset::PickEnemyClass(int32 Wave, const FRandomStream& Stream) const
{
	float TotalWeight = 0.f;
	for (const FWAV_WaveEnemyEntry& Entry : Enemies)
	{
		if (Entry.EnemyClass && Entry.MinWave <= Wave && Entry.Weight > 0.f)
		{
			TotalWeight += Entry.Weight;
		}
	}
	if (TotalWeight <= 0.f) return nullptr;

	float Roll = Stream.FRandRange(0.f, TotalWeight);
	TSubclassOf<AWAV_Enemy> LastValid = nullptr;
	for (const FWAV_WaveEnemyEntry& Entry : Enemies)
	{
		if (!Entry.EnemyClass || Entry.MinWave > Wave || Entry.Weight <= 0.f) continue;

		LastValid = Entry.EnemyClass;
		Roll -= Entry.Weight;
		if (Roll <= 0.f) return Entry.EnemyClass;
	}
	return LastValid;
}
