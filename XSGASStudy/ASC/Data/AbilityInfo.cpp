// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilityInfo.h"

#include "XSGASStudy/Log/XSGASLog.h"


FXSAbilityInfo UAbilityInfo::FindAbilityInfoForTag(const FGameplayTag& AbilityTag, bool bLogNotFound) const
{
	for (const FXSAbilityInfo& Info : XSAbilityInfos)
	{
		if (Info.AbilityTag == AbilityTag)
		{
			return Info;
		}
	}

	if (bLogNotFound)
	{
		UE_LOG(LogXSGAS, Error, TEXT("Can't find info for AbilityTag [%s] on AbilityInfo [%s]"), *AbilityTag.ToString(), *GetNameSafe(this));
	}

	return FXSAbilityInfo();
}
