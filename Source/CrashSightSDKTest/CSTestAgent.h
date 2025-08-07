// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#ifdef USE_CRASHSIGHT

#include "CoreMinimal.h"

/**
 * 
 */
class CRASHSIGHTSDKTEST_API CSTestAgent
{
public:
	CSTestAgent();
	~CSTestAgent();


	static void TestInitCS();
};


#endif
