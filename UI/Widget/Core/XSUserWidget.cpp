// Fill out your copyright notice in the Description page of Project Settings.


#include "XSUserWidget.h"

void UXSUserWidget::SetWidgetController(UObject* InWidgetController)
{
	WidgetController = InWidgetController;
	WidgetControllerSetEvent();
}
