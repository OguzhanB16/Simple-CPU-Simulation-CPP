#include <iostream>
#include <fstream>
#include <string>
#include <vector>


using namespace std;

const int REGISTER_COUNT = 6;
const int R1 = 0;
const int R2 = 1;
const int R3 = 2;
const int R4 = 3;
const int R5 = 4;
const int R6 = 5;

int executeInstruction(const string& line, int registers[], int programCounter, int option, const vector<string>& program);
bool parseInstruction(const string& line,string& command, string& op1, string& op2);
string trim(const string& str);
void printRegister(const int registers[]);
vector<string> readFile (const string& filename);
int getOperandValue(const string& operand, const int registers[],bool isRegister, bool& isValid);
void runSimulation(const vector<string>& program, int option);

void printRegister(const int registers[]){
	cout << "R1 = " << registers[R1] << " R2 = " << registers[R2] << " R3 = " << registers[R3] << " R4 = " << registers[R4] << " R5 = " << registers[R5] << " R6 = " << registers[R6] << endl;
}

string trim(const string& str){
	size_t first = str.find_first_not_of(" \t\r\n");
	if(string::npos == first){
		return str;
	}
	size_t last = str.find_last_not_of(" \t\r\n");
	return str.substr(first, (last - first +1));
}


bool parseInstruction(const string& line,string& command, string& op1, string& op2){
	string temp = line;
	
	size_t commentPos = temp.find(';');
	if(commentPos != string::npos){
		temp = temp.substr(0,commentPos);
	}
	temp = trim(temp);
	
	if(temp.empty()){
		command = "";
		return true;
	}
	
	size_t firstSpace = temp.find_first_of(" \t");
	if(firstSpace != string::npos){
		command = temp.substr(0, firstSpace);
		temp = temp.substr(firstSpace);
	}else{
		command= temp;
		temp = "";
	}
	command = trim(command);
	
	for(size_t i= 0; i< command.length() ; i++){
		char& c = command[i];
		if(c >= 'a' && c <= 'z'){
			c -= ('a' - 'A');
		}
	}
	temp = trim(temp);
	
	size_t commaPos = temp.find(',') ;
	if(commaPos != string::npos){
		op1 = temp.substr(0,commaPos);
		op2 = temp.substr(commaPos +1 );
		op1 = trim(op1);
		op2 = trim(op2);
	}else{
		op1 = temp;
		op2 = "";
		op1 = trim(op1);
	}
	return true;
	
	
}

vector<string> readFile (const string& filename){
	
	vector<string> programLines;
	ifstream file(filename.c_str());
	
	if(!file.is_open()){
		cerr << "HATA: Doysa acilamadi: " << filename << endl;
		return programLines;
	}
	
	string line;
	
	while(getline(file,line)){
		programLines.push_back(line);
	}
	
	file.close();
	
	return programLines;
	
}

int getOperandValue(const string& operand, const int registers[],bool isRegister, bool& isValid){
	isValid = true;
	if(isRegister){
		if(operand.length() == 2 && operand[0] == 'R' && operand[1] >= '1' && operand[1] <= '6'){
			int regIndex = operand[1] - '1';
			return registers[regIndex];
		}else{
			cerr << "HATA: Gecersiz kayit adi: " << operand << endl;
			isValid = false;
			return 0;
		}
	}else {
		int value = 0;
		bool isNegative = false;
		string numStr = operand;
		
		if(numStr.length() > 0 && numStr[0] == '-'){
			isNegative = true;
			numStr = numStr.substr(1);
		}
		
		for ( size_t i = 0; i < numStr.length();i++){
			char c = numStr[i];
			if(c >= '0' && c <= '9'){
				value = value * 10 +(c - '0');
			}else{
				cerr << "HATA: Gecersiz sayi formati: " << operand << endl;
				isValid = false;
				return 0;
			}
		}
		return isNegative ? -value : value;
		
	}
	
}





int getRegistersIndex(const string& regName, bool& isValid){
	if(regName.length() == 2 && regName[0] == 'R' && regName[1] >= '1' && regName[1] <= '6'){
		isValid = true;
		return regName[1] - '1';
	}
	isValid = false;
	return -1;
}



int executeInstruction(const string& line, int registers[], int programCounter, int option, const vector<string>& program){
	
	string command, op1 , op2 ;
	
	if(!parseInstruction(line,command,op1,op2)){
		cerr << "HATA: Komut ayristirma hatasi." << endl;
		return -99;
	}

	if(command.empty()){
		return programCounter +1;
	}

	if(option == 1){ //////
		cout << line << endl;
	}

	bool isValid = true;
	int nextPC = programCounter+1;
	int regIndex1 = -1;
	int value2 = 0;
	string operandToProcess = "";
	
	if(command == "MOV" || command == "ADD" || command == "SUB" ||command == "INP"){
		regIndex1 = getRegistersIndex(op1,isValid);
		if(!isValid){
			cerr << "HATA: " << command << "komutunda birinci islenen gecersiz/eksik" << endl;
			return -99;
		}
	}
	
	if(command == "MOV" || command == "ADD" || command == "SUB" ||command == "PRN"){
		bool isReg2;
		if(command == "PRN"){
			operandToProcess = op1;
			isReg2 = (op1.length() > 0 && (op1[0] == 'R' || op1[0] == 'r'));
		}else{
			operandToProcess = op2;
			isReg2 = (op2.length() > 0 && (op2[0] == 'R' || op2[0] == 'r'));
		}
		
		if(isReg2){
			int regIndex2 = getRegistersIndex(operandToProcess, isValid);
			if(isValid){
				value2 = registers[regIndex2];
			}
		}else{
			value2 = getOperandValue(operandToProcess, registers,false,isValid);
		}
		if(!isValid){
			cerr << "HATA: " << command << "komutunda islenen gecersiz/eksik" << endl;
			return -99;
		}
	}
	
	if(command == "MOV"){
		registers[regIndex1] = value2;
	}else if(command == "ADD"){
		registers[regIndex1] += value2;
	}else if(command == "SUB"){
		registers[regIndex1] -= value2;
	}else if(command == "PRN"){
		cout << value2 << endl << endl;
	}else if(command == "INP"){
		cout << "Girdi bekleniyor (Tek karakter): ";
		string inputStr;
		char inputChar;
		cin >> inputChar;
		
		if(cin.fail()){
			cin.clear();
			cin.ignore(10000,'\n');
			cerr << "HATA: INP giris hatasi." << endl;
			return -99;
		}
		
		registers[regIndex1] = (int)inputChar;
		cin.ignore(10000,'\n');
		
	}else if( command == "JMP"){
		if(op2.empty()){
			value2 = getOperandValue(op1,registers,false,isValid);
			if(!isValid){
				cerr<< "HATA:  JMP komutunda satir adresi gecersiz." << endl;
				return -99;
			}
			nextPC = value2;
		}else{
			regIndex1 = getRegistersIndex(op1,isValid);
			if(!isValid){
				cerr<< "HATA:  JMP komutunda kayit gecersiz." << endl;
				return -99;
			}
			value2 = getOperandValue(op2,registers,false,isValid);
			if(!isValid){
				cerr<< "HATA:  JMP komutunda satir adresi gecersiz." << endl;
				return -99;
			}
			if(registers[regIndex1] == 0){
				nextPC = value2;
			}
		}
		if(nextPC < 1 || nextPC > (int)program.size() ){
			cerr << "HATA: Gecersiz atlama adresi: " << nextPC << endl;
			return -99;
		}
	}else if(command == "HLT"){
		
		cout << "Program sonlandi (HLT)." << endl;
		printRegister(registers);
		return -1;
	}else{
		cerr << "HATA: Bilinmeyen komut: " << command << endl;
		return -99;
	}
	
	if(option == 1){
		printRegister(registers);
	}

	return nextPC;
	
}




void runSimulation(const vector<string>& program, int option){
	
	int registers[REGISTER_COUNT] = {0,0,0,0,0,0};
	int programCounter = 1;
	
	while(programCounter > 0 && programCounter <= (int)program.size()){
		int index = programCounter - 1;
		const string& currentLine = program[index];
		
		int nextProgramCounter = executeInstruction(currentLine,registers,programCounter,option,program);
		
		if(nextProgramCounter == -99){
			cerr << "HATA: Program satir" << programCounter << "da sonlandirildi" << endl;;
			break;
		}else if(nextProgramCounter == -1){
			break;
		}
		programCounter = nextProgramCounter;
	}	
}





int main(int argc, char* argv[]) {

	if(argc != 3){
		cerr<< "Kullanim: " << argv[0] << " <dosya_adi> <secenek> " << endl;
		cerr<< "Secenek 0: Sadece calistir." <<endl;
		cerr << "Secenek 1: Her komutu ve kayitlari gostererek calistir." << endl;
		return 1;
	}

	string filename = argv[1];
	int option;
	
	bool optionValid = true;
	string optionStr = argv[2];
	
	int tempOption = 0;
	
	for(size_t i = 0; i< optionStr.length(); i++){
		char c= optionStr[i];
		if(c >= '0' && c <= '9'){
			tempOption = tempOption *10 + (c-'0');
		}else{
			optionValid = false;
			break;
		}
	}	
	
	option = tempOption;
	
	if(!optionValid ||(option != 0  && option != 1)){
		cerr << "HATA: Gecersiz secenek degeri.(0 veya 1 olmalidir)" << endl;
		return 1;
	}
	
	vector<string> program = readFile(filename);
	
	if(program.empty()){
		if(optionValid){
			cerr << "HATA: Program calistirilamiyor." << endl;
		}
		return 1;
	}
	
	runSimulation(program, option);
	
	

	return 0;
}
