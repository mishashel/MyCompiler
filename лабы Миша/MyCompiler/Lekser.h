#pragma once

#include "Automat.h"
#include "Parser.h"

#include <string>
#include <vector>
#include <fstream>

using namespace std;

class Lekser {

public:
	fstream file;
	NumAutomat numAutomat;
	Automat automat;
	IdAutomat idAutomat;
	string path;
	Parser parser;

	Hash hash;
	int lineCounter = 1;
	vector<string> oshibki;
	Lekser();
	void start();
	void add(string& str, char& sign);
	void printToFile();
	
};
