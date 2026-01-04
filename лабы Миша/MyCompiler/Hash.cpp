#include "Hash.h"

Hash::Hash() {
	
	arr = new Token* [512];

	for (int i = 0; i < 512; ++i) {
		arr[i] = new Token[1024];
	}

}

void Hash::insert(const string& leksem,const LeksemType& type) {

	int index = hashFunction(leksem);

	for (int i = 0; i < 1024; ++i) {

		if (arr[index][i].leksem == leksem)
			return; 
		
		if (arr[index][i].type == LeksemType::Nothing)
			break;
	}

	arr[index][sizes[index]] = Token(leksem, type);
	sizes[index] += 1;

}

Token& Hash::operator[](const string& leksem) {

	int index = hashFunction(leksem);

	for (int i = 0; i < 512; ++i) {

		if (arr[index][i].leksem == leksem)
			return arr[index][i];

		if (arr[index][i].type == LeksemType::Nothing)
			break;
	}

	Token token;
	return token;
}

Token* Hash::operator[](const int& index) {
	return arr[index];
}

ostream& Hash::operator<<(ostream& stream) {

	for (int i = 0; i < 512; ++i) {
		for (int j = 0; j < 1024; ++j) {

			if (arr[i][j].type == LeksemType::Nothing)
				break;

			string buffer;

			buffer = "[" + to_string(i) + "," + to_string(j) + "] (";
			buffer += arr[i][j].leksem + "|";
			
			switch (arr[i][j].type) {
			case LeksemType::Nothing: buffer += "Ошибка)"; break;
			case LeksemType::Key: buffer += "Ключево слово)"; break;
			case LeksemType::Name: buffer += "Имя)"; break;
			case LeksemType::Razdel: buffer += "Разделитель)"; break;
			case LeksemType::Const: buffer += "Константа)"; break;
			case LeksemType::OP: buffer += "Оператор)"; break;
			case LeksemType::Oshibka: buffer += "Ошибка)"; break;
			}
			buffer += "\n";
			stream << buffer;
		}
	}
	return stream;
}

int Hash::hashFunction(const string& leksem) {
	int code = 0;
	for (int i = 0; i < leksem.size(); i++) {
		code += leksem[i] * pow(31, i);
	}
	return code % 512;
}
