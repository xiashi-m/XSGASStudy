// Fill out your copyright notice in the Description page of Project Settings.


#include "XSCharacterClassInfo.h"

FCharacterClassDefaultInfo UXSCharacterClassInfo::GetClassDefaultInfo(ECharacterClass CharacterClass)
{
	return CharacterClassInformation.FindChecked(CharacterClass);
}
