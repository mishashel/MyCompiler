#pragma once

#include <vector>
#include <string>
#include <map>

#include "Hash.h"

using namespace std;

class Perehod {
public:
	int index;
	LeksemType type;
};

class Automat {
	vector<map<char, Perehod>> perehodTable;
	int index;
public:
	Automat();
	void add(const string& str, const LeksemType& type);
	int newPerehod();
	LeksemType predict(const string& str);
};

class NumAutomat {
	vector<map<char, Perehod>> perehodTable;
	int index;
public:
	NumAutomat();
	void add(const string& str, const LeksemType& type);
	int newPerehod();
	LeksemType predict(const string& str);
};

class IdAutomat {
	vector<map<char, Perehod>> perehodTable;
	int index;
public:
	IdAutomat();
	void add(const string& str, const LeksemType& type);
	int newPerehod();
	LeksemType predict(const string& str);

};

