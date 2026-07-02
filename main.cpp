#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// === CPU Registers === //part 3//
const int M_REG = 8;
int registers[M_REG] = {0};

void setRegister(int index, int value) {
    if (index >= 0 && index < M_REG) {
        registers[index] = value;
    }
}

int readRegisterValue(int index) {
    if (index >= 0 && index < M_REG)
        return registers[index];
    return 0;
}

void printRegisters() {
    cout << "\n[CPU State] ";
    for (int i = 0; i < M_REG; i++) {
        cout << "R" << i << ":" << registers[i] << " ";
    }
    cout << endl;
}
//==start PART1==
int AC = 0;
int memory[4096] = {0};

void desc(string line, int instrNum) {
  
    cout << "Instruction " << instrNum << ": " << line << endl;

    char code = line[0];

    if ((code >= '0' && code <= '6') || (code >= '8' && code <= 'E')) {

        int address = stoi(line.substr(1, 3), nullptr, 16); 
        int finalAddress = address;

        if (code >= '8' && code <= 'E') {
            finalAddress = memory[address] & 0xFFF;
        }

        if (code == '0' || code == '8') {
            AC = AC & memory[finalAddress];
            cout << "[AND] AC = " << AC << endl;
        }
        else if (code == '1' || code == '9') {
            AC = (AC + memory[finalAddress]) & 0xFFFF; 
            cout << "[ADD] AC = " << AC << endl;
        }
        else if (code == '2' || code == 'A') {
            AC = memory[finalAddress] & 0xFFFF;
            cout << "[LDA] AC = " << AC << endl;
        }
        else if (code == '3' || code == 'B') {
            memory[finalAddress] = AC & 0xFFFF;
            cout << "[STA] Memory[" << hex << uppercase << finalAddress << "] = " << dec << AC << endl;
        }
        else if (code == '4' || code == 'C') {
            cout << "[BUN] Branch to " << hex << uppercase << finalAddress << dec << endl;
        }
        else if (code == '5' || code == 'D') {
            cout << "[BSA] Branch and save return address" << endl;
        }
        else if (code == '6' || code == 'E') {
            memory[finalAddress] = (memory[finalAddress] + 1) & 0xFFFF;
            cout << "[ISZ] Memory[" << hex << uppercase << finalAddress << "] = " 
                 << dec << memory[finalAddress] << endl;
        }
    }

    else if (code == '7') {

        if (line == "7800") { AC = 0;                      cout << "[CLA] AC = " << AC << endl; }
        else if (line == "7400") {                          cout << "[CLE] E cleared" << endl; }
        else if (line == "7200") { AC = ~AC & 0xFFFF;      cout << "[CMA] AC = " << AC << endl; }
        else if (line == "7100") {                          cout << "[CME] E complemented" << endl; }
        else if (line == "7080") {                          cout << "[CIR] Circulate right AC and E" << endl; }
        else if (line == "7040") {                          cout << "[CIL] Circulate left AC and E" << endl; }
        else if (line == "7020") { AC = (AC + 1) & 0xFFFF; cout << "[INC] AC = " << AC << endl; }
        else if (line == "7010") {                          cout << "[SPA] Skip if AC positive" << endl; }
        else if (line == "7008") {                          cout << "[SNA] Skip if AC negative" << endl; }
        else if (line == "7004") {                          cout << "[SZA] Skip if AC zero" << endl; }
        else if (line == "7002") {                          cout << "[SZE] Skip if E zero" << endl; }
        else if (line == "7001") {                          cout << "[HLT] Program halted" << endl; }
        else { cout << "[ERROR] Unknown Register Instruction: " << line << endl; }
    }

    else if (code == 'F') {

        if (line == "F800") { cout << "[INP] input character AC = " << AC << endl; }
        else if (line == "F400") { cout << "[OUT] Output character from AC = " << AC << endl;  }
        else if (line == "F200") { cout << "[SKI] Skip on input flag" << endl; }
        else if (line == "F100") { cout << "[SKO] Skip on output flag" << endl; }
        else if (line == "F080") { cout << "[ION] Interrupt on" << endl; }else if (line == "F040") { cout << "[IOF] Interrupt off" << endl; }
        else { cout << "[ERROR] Unknown I/O Instruction: " << line << endl; }
    }

    else {
        cout << "[ERROR] Unknown instruction: " << line << endl;
    }

    cout << "----------------------------" << endl;
}

void part1() {
    string filename;
    cout << "Enter filename: ";
    cin >> filename;

    ifstream file(filename);

    if (!file.is_open()) {
        cout << "File not found!" << endl;
        return; 
    }
   
    cout << "\nInstruction Execution Started\n" << endl;

    string lines[1000];
    string line;
    int counter = 0;

    while (getline(file, line)) {
        if (line != "") {
            lines[counter] = line;
            counter++;
            desc(line, counter);
        }
    }

    file.close();
    cout<<"\nTota instruction: " <<counter<< endl;
    cout << "\nProgram Finished PART1" << endl;
}

int hexToInt(string hex) {
    int value = 0;
    for (int i = 0; i < hex.length(); i++) {
        char ch = hex[i];
        if (ch >= '0' && ch <= '9') value = value * 16 + (ch - '0');
        else if (ch >= 'A' && ch <= 'F') value = value * 16 + (ch - 'A' + 10);
        else if (ch >= 'a' && ch <= 'f') value = value * 16 + (ch - 'a' + 10);
        else return -1;
    }
    return value;
}

int binToInt(string bin) {
    int value = 0;
    for (int i = 0; i < bin.length(); i++) {
        char ch = bin[i];
        if (ch == '0') value = value * 2 + 0;
        else if (ch == '1') value = value * 2 + 1;
        else return -1;
    }
    return value;
}

void processCode(string code) {
    int val = -1;

    if (code.length() == 16)     val = binToInt(code);
    else if (code.length() == 4) val = hexToInt(code);
    else { cout << "Invalid format!" << endl; return; }

    cout << "Value: " << val << endl;
}
//==start PART2==
void parseInstruction(string instruction) 
{

    unsigned int instructionValue;

    if (instruction.length() == 16) {
        instructionValue = strtoul(instruction.c_str(), 0, 2);
    }
    else if (instruction.length() == 4) {
        instructionValue = strtoul(instruction.c_str(), 0, 16);
    }
    else {
        cout << "Error: Invalid instruction format!" << endl;
        return; 
    }

    int address = instructionValue & 0x0FFF;
    int opcode  = (instructionValue >> 12) & 0x0007;
    int iBit    = (instructionValue >> 15) & 0x0001;

    string mode = (iBit == 1) ? "Indirect" : "Direct";

    cout << "Instruction: 0x" << hex << uppercase << instructionValue
         << " | Mode: " << mode
         << " | Address: 0x" << address << " -> ";
 //end part 2 // start the rest of part 3//
    if (opcode == 0)
    {
        cout <<  "AND"  << endl;
    }
    else if (opcode == 1)
    {
        cout <<  "ADD"  << endl;
    }
    else if (opcode == 2)
    {
        cout <<  "LOAD"  << endl;
    }
    else if (opcode == 3)
    {
        cout <<  "STORE"  << endl;
    }
    else if (opcode == 4)
    {
        cout <<  "BRANCH"  << endl;
    }
    else if (opcode == 5)
    {
        cout <<  "RETURN"  << endl;
    }
    else if (opcode == 6)
    {
        cout <<  "Increment"  << endl;
    }
    else if (opcode == 7)
    {
        cout <<  "Input/Output"  << endl;
    }
    else
    {
        cout <<  "INVALID"  << endl;
    }
}

int main() 
{
    part1();

    cout << "\n========================================\n" << endl;

    string instruction; 
    
    cout << "Enter Instruction (Binary or hexadecimal)" << endl; 
    cin >> instruction;
    
    parseInstruction(instruction);
    
    return 0;
}