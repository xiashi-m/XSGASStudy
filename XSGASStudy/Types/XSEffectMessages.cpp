// Fill out your copyright notice in the Description page of Project Settings.


#include "XSEffectMessages.h"

FEffectMessageRow UXSEffectMessages::FindEffectRowByTag(const FGameplayTag& Tag)
{
	for (const FEffectMessageRow& Row : MessageRows)
	{
		if (Row.MessageTag.MatchesTagExact(Tag))
		{
			return Row;
		}
	}

	return FEffectMessageRow();
}
