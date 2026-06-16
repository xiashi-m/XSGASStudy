// Fill out your copyright notice in the Description page of Project Settings.


#include "XSAttributesInfo.h"

FXSAttributeInfo UXSAttributesInfo::FindAttributeInfoByTag(const FGameplayTag& AttributeTag) const
{
	for (const FXSAttributeInfo& Info : AttributeInfos)
	{
		if (Info.AttributeTag.MatchesTagExact(AttributeTag))
		{
			return Info;
		}
	}
	
	return FXSAttributeInfo();
}
