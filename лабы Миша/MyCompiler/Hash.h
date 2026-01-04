#pragma once

#include <string>
#include <ostream>
#include <iostream>

using namespace std;

enum LeksemType {
	Nothing,
	Key,
	Name,
	Razdel,
	Const,
	OP,
	Oshibka,
};

struct Token {

	Token(const string& str, LeksemType typ) {
		type = typ;
		leksem = str;
	}
	Token(const string& str, LeksemType typ, int num) {
		type = typ;
		leksem = str;
		line = num;
	}
	Token() {};
	~Token() {};

	Token operator=(const Token& token) {
		this->leksem = token.leksem;
		this->type = token.type;
		return *this;
	}

	LeksemType type = LeksemType::Nothing;
	string leksem;
	int line = -1;

};

class Hash {

public:
	Hash();

	void insert(const string& leksem, const LeksemType& type);

	Token& operator[](const string& leksem);
	Token* operator[](const int& index);
	ostream& operator<<(ostream& stream);

	int hashFunction(const string& leksem);

	Token** arr;
	int sizes[512];

};
