#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <string>
#include <cstdio>
#include "../lab11_3.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest
{
	TEST_CLASS(UnitTest11_3)
	{
	public:
		TEST_METHOD(TestFileFormat_WriteAndRead)
		{
			string filename = "test_schedule.txt";

			ofstream fout(filename);
			fout << "Kyiv Express 10 30" << endl;
			fout << "Lviv Ordinary 15 45" << endl;
			fout.close();

			ifstream fin(filename);
			Assert::IsTrue(fin.is_open(), L"Could not open test file");

			string dest, type;
			int h, m;

			fin >> dest >> type >> h >> m;
			Assert::AreEqual(string("Kyiv"), dest, L"Destination mismatch (Line 1)");
			Assert::AreEqual(string("Express"), type, L"Type mismatch (Line 1)");
			Assert::AreEqual(10, h, L"Hour mismatch (Line 1)");
			Assert::AreEqual(30, m, L"Minute mismatch (Line 1)");

			fin >> dest >> type >> h >> m;
			Assert::AreEqual(string("Lviv"), dest, L"Destination mismatch (Line 2)");
			Assert::AreEqual(15, h, L"Hour mismatch (Line 2)");

			fin.close();

			remove(filename.c_str());
		}

		TEST_METHOD(TestSearchLogic_TrainsAfterTime)
		{
			string filename = "test_search.txt";

			ofstream fout(filename);
			fout << "EarlyTrain Ordinary 08 00" << endl;
			fout << "TargetTrain Express 12 30" << endl;
			fout << "LateTrain Comfort 20 00" << endl;
			fout.close();

			TrainTime limit;
			limit.h = 10;
			limit.m = 0;

			ifstream fin(filename);
			string dest, type;
			int h, m;
			int foundCount = 0;

			while (fin >> dest >> type >> h >> m) {
				if (h > limit.h || (h == limit.h && m > limit.m)) {
					foundCount++;
					Assert::AreNotEqual(string("EarlyTrain"), dest, L"Logic Error: Found train earlier than limit!");
				}
			}
			fin.close();

			Assert::AreEqual(2, foundCount, L"Should find exactly 2 trains after 10:00");

			remove(filename.c_str());
		}
	};
}