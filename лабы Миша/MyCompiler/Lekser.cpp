#include "Lekser.h"

Lekser::Lekser() {
	path = "input.txt";
}

void Lekser::start() {
	file.open(path);
	string str;
	char sign;
	file.get(sign);
	while (!file.eof()) {
		switch (sign) {
		case ';':
			add(str, sign); break;
		case ':':
			add(str, sign); break;
		case ' ':
			add(str, sign); break;
		case '\n':
			add(str, sign); break;
		case '\t':
			add(str, sign); break;
		case '(': 
			add(str, sign); break;
		case ')': 
			add(str, sign); break;
		case '-': 
			add(str, sign); break;
		case '+': 
			add(str, sign); break;
		case '=': 
			add(str, sign); break;
		case '<': 
			add(str, sign); break;
		case '>': 
			add(str, sign); break;
		case ',': 
			add(str, sign); break;
		default:
			str += sign;
		break;
		}
		file.get(sign);
	}

	char kost = '\b';
	add(str, kost);

}

void Lekser::add(string& str, char& sign) {

	if (sign == '\n')
		lineCounter += 1;

	if (str.size() != 0) {
		LeksemType type = numAutomat.predict(str);
		if (type == LeksemType::Oshibka) {
			if ('0' - str[0] >= 0 and '0' - str[0] <= 9) {
				oshibki.push_back("Неправильная константа - " + str + " константа должна состоять только из цифр");
			}
			else {
				type = automat.predict(str);
				if (type == LeksemType::Oshibka) {
					type = idAutomat.predict(str);
					if (type == LeksemType::Oshibka) {
						oshibki.push_back("Неправильное имя - " + str + " имя должно состоять только из латинских букв");

					}
				}
			}
		}
		if (type != LeksemType::Oshibka) {
			string temp;
			temp += str + " | ";
			switch (type)
			{
			case LeksemType::Key: temp += "Ключевое слово\n";
				break;
			case LeksemType::Name: temp += "Имя\n";
				break;
			case LeksemType::Razdel: temp += "Ошибка\n";
				break;
			case LeksemType::Const: temp += "Константа\n";
				break;
			default:
				break;
			}
			hash.insert(str, type);
			parser.consumeToken({ str, type, lineCounter});
			cout << temp;
		}
	}

	str = sign;

	if (str == ":") {
		char c;
		file.get(c);
		str += c;
		if (str == ":=") {
			hash.insert(str, LeksemType::OP);
			parser.consumeToken({ str, LeksemType::OP, lineCounter });
			cout << str << " | " << "Оператор\n";
			str.clear();
			sign = char();
			return;
		}
		else {
			string str1;
			str1 = str[0];

			if (str1[0] != '\n' and str1[0] != '\t' and str1[0] != ' ') {
				LeksemType ans = automat.predict(str1);
				if (ans == LeksemType::Oshibka) {
					if(str1[0] != '\b')
						oshibki.push_back("Неправельный разделитель - " + str + " разделитель должен удовлетворять грамматике");
				}
				if (ans != LeksemType::Oshibka) {
					string str2;
					str2 += str1 + " | ";
					switch (ans)
					{
					case LeksemType::Razdel: str2 += "Разделитель\n";
						break;
					case LeksemType::Const: str2 += "Ошибка\n";
						break;
					case LeksemType::OP: str2 += "Оператор\n";
						break;
					default:
						break;
					}
					cout << str2;
					hash.insert(str1, ans);
					parser.consumeToken({ str1, ans, lineCounter });
				}
			}

			str = str[1];
			if (str == " ")
				str.clear();

			return;
		}
	}

	if (str[0] != '\n' and str[0] != '\t' and str[0] != ' ') {
		LeksemType ans = automat.predict(str);
		if (ans == LeksemType::Oshibka) {
			if (str[0] != '\b')
				oshibki.push_back("Неправельный разделитель - " + str + " разделитель должен удовлетворять грамматике");
		}
		if (ans != LeksemType::Oshibka) {
			string str1;
			str1 += str + " | ";
			switch (ans)
			{
			case LeksemType::Razdel: str1 += "Разделитель\n";
				break;
			case LeksemType::Const: str1 += "Ошибка\n";
				break;
			case LeksemType::OP: str1 += "Оператор\n";
				break;
			default:
				break;
			}
			cout << str1;
			hash.insert(str, ans);
			parser.consumeToken({ str, ans, lineCounter});
		}
	}

	if (str == "\b") {
		if(!parser.root)
			parser.consumeToken({ "END OF THE PROGRAM", Nothing, -1 });
	}

	str.clear();
	sign = char();
}

void Lekser::printToFile() {
	fstream output; 
	output.open("output.txt");
	for (int i = 0; i < 512; ++i) {
		for (int j = 0; j < 1024; ++j) {
			if (hash[i][j].type == LeksemType::Nothing)
				break;
			string str;
			switch (hash[i][j].type) {
				case LeksemType::Nothing: str = "Ошибка"; 
					break;
				case LeksemType::Key: str = "Ключевое слово"; 
					break;
				case LeksemType::Name: str = "Имя"; 
					break;
				case LeksemType::Razdel: str = "Разделитель"; 
					break;
				case LeksemType::Const: str = "Константа"; 
					break;
				case LeksemType::OP: str = "Оператор"; 
					break;
				case LeksemType::Oshibka: str = "Ошибка"; 
					break;
			}
			str += " " + to_string(i) + " " + to_string(j) + " - ";
			str += hash[i][j].leksem + "\n";
			output << str;
		}
	}
	for (int i = 0; i < oshibki.size(); ++i) {

		output << "Ошибка - " << oshibki[i] << "\n";

	}
}
