#include "Automat.h"

Automat::Automat() {
	newPerehod();
	add("begin", LeksemType::Key);
	add("integer", LeksemType::Key);
	add("end", LeksemType::Key);
	add("procedure", LeksemType::Key);
	add("var", LeksemType::Key);
	add("for", LeksemType::Key);
	add("to", LeksemType::Key);
	add("do", LeksemType::Key);
	add("(", LeksemType::Razdel);
	add(")", LeksemType::Razdel);
	add(":", LeksemType::Razdel);
	add(";", LeksemType::Razdel);
	add(",", LeksemType::Razdel);
	add("+", LeksemType::OP);
	add("-", LeksemType::OP);
	add(":=", LeksemType::OP);
	add("=", LeksemType::OP);
	add("<", LeksemType::OP);
	add(">", LeksemType::OP);
}

void Automat::add(const string& str, const LeksemType& type) {
	index = 0;
	for (int i = 0; i < str.size(); ++i) {
		if (perehodTable[index].find(str[i]) == perehodTable[index].end()) {
			Perehod node;
			node.index = newPerehod();

			if (i != str.size() - 1)
				node.type = LeksemType::Oshibka;
			else
				node.type = type;

			perehodTable[index][str[i]] = node;
		}
		index = perehodTable[index][str[i]].index;
	}
}

LeksemType Automat::predict(const string& str) {
	index = 0;
	LeksemType state = LeksemType::Oshibka;
	for (char c : str) {
		if (perehodTable[index].find(c) == perehodTable[index].end())
			return LeksemType::Oshibka;
		state = perehodTable[index][c].type;
		index = perehodTable[index][c].index;
	}
	return state;
}

int Automat::newPerehod() {
	perehodTable.push_back(map<char, Perehod>());
	return perehodTable.size() - 1;
}

IdAutomat::IdAutomat() {
	newPerehod();
	newPerehod();
	Perehod perehod;
	perehod.index = 0;
	perehod.type = LeksemType::Name;
	for (int i = 65; i <= 90; ++i)
		perehodTable[0][char(i)] = perehod;
	for (int i = 97; i <= 122; ++i)
		perehodTable[0][char(i)] = perehod;
}

void IdAutomat::add(const string& str, const LeksemType& type) {
	index = 0;
	for (int i = 0; i < str.size(); ++i) {
		if (perehodTable[index].find(str[i]) == perehodTable[index].end()) {
			Perehod node;
			node.index = newPerehod();
			if (i != str.size() - 1)
				node.type = LeksemType::Oshibka;
			else
				node.type = type;
			perehodTable[index][str[i]] = node;
		}
		index = perehodTable[index][str[i]].index;
	}
}

LeksemType IdAutomat::predict(const string& str) {
	index = 0;
	LeksemType state = LeksemType::Oshibka;
	for (char c : str) {
		if (perehodTable[index].find(c) == perehodTable[index].end())
			return LeksemType::Oshibka;
		state = perehodTable[index][c].type;
		index = perehodTable[index][c].index;
	}
	return state;
}

int IdAutomat::newPerehod() {
	perehodTable.push_back(map<char, Perehod>());
	return perehodTable.size() - 1;
}

NumAutomat::NumAutomat() {
	newPerehod();
	newPerehod();
	Perehod perehod;
	perehod.index = 1;
	perehod.type = LeksemType::Const;
	for (int i = 1; i < 10; ++i)
		perehodTable[0][char('0' + i)] = perehod;
	for (int i = 0; i < 10; ++i)
		perehodTable[1][char('0' + i)] = perehod;
}

void NumAutomat::add(const string& str, const LeksemType& type) {
	index = 0;
	for (int i = 0; i < str.size(); ++i) {
		if (perehodTable[index].find(str[i]) == perehodTable[index].end()) {
			Perehod node;
			node.index = newPerehod();
			if (i != str.size() - 1)
				node.type = LeksemType::Oshibka;
			else
				node.type = type;
			perehodTable[index][str[i]] = node;
		}
		index = perehodTable[index][str[i]].index;
	}
}

LeksemType NumAutomat::predict(const string& str) {
	index = 0;
	LeksemType state = LeksemType::Oshibka;
	for (char c : str) {
		if (perehodTable[index].find(c) == perehodTable[index].end())
			return LeksemType::Oshibka;
		state = perehodTable[index][c].type;
		index = perehodTable[index][c].index;
	}
	return state;
}

int NumAutomat::newPerehod() {
	perehodTable.push_back(map<char, Perehod>());
	return perehodTable.size() - 1;
}