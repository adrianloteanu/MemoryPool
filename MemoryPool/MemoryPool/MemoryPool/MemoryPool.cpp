/*
Made by Adrian Loteanu - adrianloteanu@yaoo.com
All copy rights reserved.
*/

// MemoryPool.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include "MemoryPool.h"
#include "UnitTests.h"




int _tmain(int argc, _TCHAR* argv[])
{

	bool passed = true;

	//functionality tests
	passed &= test0();
	passed &= test1();
	passed &= test2();
	passed &= test3();
	passed &= test4();
	passed &= test5();
	passed &= test6();
	passed &= test7();
	passed &= test8();
	passed &= test9();

	if (passed == true){
		std::cout << " All functionality tests PASSED\n";
	}

	std::cout << "Running various multi threaded performance tests\n";
	// multi threaded perf stress tests
	test10();
	test11();
	test12();
	test13();
	test14();
	performance_control_test_double();
	performance_control_test_huge_object();
	return 0;
}

