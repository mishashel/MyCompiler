#include "Checker.h"

Checker::Checker()
{
}

Checker::~Checker()
{
}

bool Checker::check(ASTNode& node)
{


	if (node.nodeType == "Procedure")
	{
		
		if (!check(*node.children[1])) { return false; }
		
		if (!check(*node.children[2])) { return false; }

		return true;
	}
	else if (node.nodeType == "Descriptions")
	{
		
		if (!check(*node.children.front())) { return false; }

	}
	else if (node.nodeType == "DescrList")
	{
		for (int i = 0; i < node.children.size(); ++i)
		{
			if (!check(*node.children[i])) { return false; }
		}
	}
	else if (node.nodeType == "Descr")
	{
	
		if (!check(*node.children.front())) { return false; }
	}
	else if (node.nodeType == "VarList")
	{
		for (int i = 0; i < node.children.size(); ++i)
		{
			auto& child = *node.children[i];


			if (vars[child.value].type == LeksemType::Nothing)
			{
				vars.insert(child.value,LeksemType::Name);
			}
			else
			{
				std::cout << "ERROR: Redeclaring a variable!: " << child.value << '\n';
				return false;
			}
		}
	}
	else if (node.nodeType == "Operators")
	{
		for (int i = 0; i < node.children.size(); ++i)
		{
			if (!check(*node.children[i])) { return false; }
		}
	}
	else if (node.nodeType == "For")
	{
		auto& var_node = *node.children.front();
		if (vars[var_node.value].type == LeksemType::Nothing)
		{
			std::cout << "ERROR: Undefined variable!: " << var_node.value << '\n';
			return false;
		}
	
		if (!check(*node.children.back())) { return false; }

	}
	else if (node.nodeType == "Assign")
	{
		for (int i = 0; i < node.children.size(); ++i)
		{
			auto& child = *node.children[i];
			if (child.nodeType == "Id")
			{
				if (vars[child.value].type == LeksemType::Nothing )
				{
					std::cout << "ERROR: Undefined variable!: " << child.value << '\n';
					return false;
				}
			}
			else if(child.nodeType == "BinOp")
			{
				if (!check(child)) { return false; }
			}
		}
	}
	else if (node.nodeType == "BinOp")
	{
		for (int i = 0; i < node.children.size(); ++i)
		{
			auto& child = *node.children[i];
			if (child.nodeType == "Id")
			{
				if (vars[child.value].type == LeksemType::Nothing)
				{
					std::cout << "ERROR: Undefined variable!: " << child.value << '\n';
					return false;
				}
			}
			else if (child.nodeType == "BinOp")
			{
				if (!check(child)) { return false; }
			}
		}
	}
}

std::string Checker::polskaDescrs(ASTNode& node)
{
	if (node.nodeType == "Descriptions")
	{
	
		return polskaDescrs(*node.children[0]);
	}
	else
	{
		int vars_counts = 0;

		std::string descrs_pol = "integer ";
		for (int i = 0; i < node.children.size(); ++i)
		{
			ASTNode& Descr = *node.children[i];
			ASTNode& VarList = *Descr.children[0];

			for (int j = 0; j < VarList.children.size(); ++j)
			{
				descrs_pol += (*VarList.children[j]).value;
				descrs_pol += " ";

				++vars_counts;
			}
		}
		descrs_pol += std::to_string(vars_counts + 1);
		descrs_pol += " decl\n";

		return descrs_pol;
	}
}

std::string Checker::polskaOperators(ASTNode& node)
{
	std::string opers = "";

	for (int i = 0; i < node.children.size(); ++i)
	{
		ASTNode& oper = *node.children[i];
		if (oper.nodeType == "For")
		{
			opers += polskaFor(oper);
		}
		else
		{
			opers += polskaAssign(oper);
		}
	}
	return opers;
}

std::string Checker::polskaAssign(ASTNode& node)
{
	std::string Assign = "";

	Assign = Assign + (*node.children[0]).value;

	if ((*node.children[1]).nodeType == "BinOp")
	{
		return Assign + " " + polskaBinOp((*node.children[1])) + " assign\n";
	}
	
	return Assign = Assign +" " + (*node.children[1]).value + " assign\n";
}

std::string Checker::polskaFor(ASTNode& node)
{
	std::string For = "";

	++freeMarkIndex;
	int enterMark = freeMarkIndex;

	For = For + (*node.children[0]).value + " " + (*node.children[1]).value + " assign m" + std::to_string(enterMark) + " defl ";
	
	++freeMarkIndex;

	int exitMark = freeMarkIndex;

	For = For + (*node.children[0]).value + " " + (*node.children[2]).value + " lower m" + std::to_string(exitMark) + " bf\n";

	For += polskaOperators((*node.children[3]));

	For = For + (*node.children[0]).value + " " + (*node.children[0]).value + " 1 + " + "assign m" + std::to_string(enterMark) + " brl\n";

	For = For + "m" + std::to_string(exitMark) + " defl\n";

	return For;
}

std::string Checker::polskaBinOp(ASTNode& node)
{
	std::string binop = "";

	ASTNode& A = *node.children[0];
	ASTNode& B = *node.children[1];

	if (A.nodeType == "BinOp")
	{
		binop = binop + polskaBinOp(A) + " ";
	}
	else
	{
		binop = binop + A.value + " ";
	}

	if (B.nodeType == "BinOp")
	{
		binop = binop + polskaBinOp(B) + " ";
	}
	else
	{
		binop = binop + B.value + " ";
	}

	return binop + node.value;


}

