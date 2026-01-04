#pragma once

#include "Parser.h"
#include "Hash.h"
#include <set>

class Checker
{
private:
	Hash vars;
public:
	Checker();
	~Checker();

	int freeMarkIndex = 0;

	bool check(ASTNode& node);

	std::string polskaDescrs(ASTNode& node);
	std::string polskaOperators(ASTNode& node);
	std::string polskaAssign(ASTNode& node);
	std::string polskaFor(ASTNode& node);
	std::string polskaBinOp(ASTNode& node);
	

};

