#include <iostream>
#include <string>
#include <fstream>
#include <cctype>

void checkInputFile(std::ifstream&);
int32_t countAmountOfNumbers(std::string&);
bool IsDigit(std::string);
bool IsAlpha(std::string);
void fillArrayFromFile(std::string&, int32_t*);
void printArray(int32_t*, int32_t);
void sortEvenNumAtTheBeginning(int32_t*, int32_t*, int32_t);
//void fillStringArrayFromFile(const char*, std::string&); 2


int main(){
    std::string file_name = "Numbers.txt";
    std::string surnames_file = "Strings.txt";
    int32_t number_of_numbers{};
    try {
        number_of_numbers = countAmountOfNumbers(file_name);
        if(number_of_numbers == 0){
            throw "we can't find answer because fail don't have numbers";
        }
        int32_t* num_array = new int32_t[number_of_numbers];
        fillArrayFromFile(file_name, num_array);
        printArray(num_array, number_of_numbers);

        int32_t* allNumbers = new int32_t[number_of_numbers];
        sortEvenNumAtTheBeginning(num_array, allNumbers, number_of_numbers);
        printArray(allNumbers, number_of_numbers);

        std::string allSurnames;
        fillStringArrayFromFile(surnames_file, allSurnames);
        //if(allSurnames.empty()){
        //    throw "we can't find answer because fail don't have surnames"; 2
        //}
        //std::cout << allSurnames;

        delete[] num_array;
        delete[] allNumbers;
    } catch(const char* msg){
        std::cerr << msg;
    }

    return 0;
}


int32_t countAmountOfWords(const char* file_name){
    int32_t count {};
    std::ifstream fin(file_name);
    checkInputFile(fin);
    std::string delimetrs;
    std::getline(fin, delimetrs);

    std::string str;
    
    while(std::getline(fin, str)){
        int32_t start{find_first_not_of(delimetrs)};
        while(start < str.length()){
            int32_t end = str.find_first_of(delimetrs, start);
            if(end == std::string::npos){
                end = str.size();
            }

            std::string word = str.substr(start, end - start);

            if(IsAlpha(word)){
                ++count;
            }

            start = str.find_first_not_of(delimetrs,end);
        }
    }

    fin.close();
    return count;
}


void fillStringArrayFromFile(std::string& file_name, std::string& allSurnames){
    std::ifstream fin(file_name);
    checkInputFile(fin);
    std::string delimetrs;
    std::getline(fin, delimetrs);

    std::string str;
    while(std::getline(fin, str)){
        int32_t start{};
        while(start < str.size()){
            int32_t end = str.find_first_of(delimetrs, start);
            if(end == std::string::npos){
                end = str.size();
            }

            std::string word = str.substr(start, end - start);

            if(IsAlpha(word)){
                allSurnames += word;
                allSurnames += ' ';
            }

            start = end + 1;
        }
    }

    fin.close();
}


bool isOdd(int32_t num){
    if ((num & 1) == 0){
        return 1;
    }
    return 0;
}


void sortEvenNumAtTheBeginning(int32_t* num_array, int32_t* allNumbers, int32_t size){
    int32_t counter {};

    for(int32_t i {}; i < size; ++i){
        if(isOdd(num_array[i])){
            allNumbers[counter] = num_array[i];
            ++counter;
        }
    }

    for(int32_t i {}; i < size; ++i){
        if(!isOdd(num_array[i])){
            allNumbers[counter] = num_array[i];
            ++counter;
        }
    }
}


void printArray(int32_t* num_array, int32_t number_of_numbers){
    for(int32_t i {}; i < number_of_numbers; ++i){
        std::cout << num_array[i] << ' ';
    }
    std::cout << '\n';
}


void fillArrayFromFile(std::string& file_name, int32_t* num_array){
    std::ifstream fin(file_name);
    checkInputFile(fin);
    std::string delimetrs;
    std::getline(fin, delimetrs);
std::string str;
    int32_t i {};
    while(std::getline(fin, str)){
        int32_t start{};
        while(start < str.size()){
            int32_t end = str.find_first_of(delimetrs, start);
            if(end == std::string::npos){
                end = str.size();
            }

            std::string word = str.substr(start, end - start);

            if(IsDigit(word)){
                num_array[i] = std::stoi(word);
                ++i;
            }

            start = end + 1;
        }
    }

    fin.close();
}


int32_t countAmountOfNumbers(std::string& file_name){
    int32_t count {};
    std::ifstream fin(file_name);
    checkInputFile(fin);
    std::string delimetrs;
    std::getline(fin, delimetrs);

    std::string str;
    
    while(std::getline(fin, str)){
       std::string::size_type start{};
        while(start < str.size()){
            std::string::size_type end = str.find_first_of(delimetrs, start);
            if(end == std::string::npos){
                end = str.size();
            }

            std::string word = str.substr(start, end - start);

            if(IsDigit(word)){
                ++count;
            }

            start = str.find_first_not_of(delimetrs,end);
        }
    }

    fin.close();
    return count;
}


void checkInputFile(std::ifstream& fin){

    if(!fin.good()){
        throw "input file doesnt exist\n";
    }

    if(!fin){
        throw "input file error\n";
    }

    if(fin.peek() == EOF){
        throw "file is empty";
    }
}


void checkOutputFile(std::ofstream& fout){
     if(!fout.good()){
        throw "output file doesnt exist\n";
     }

     if(!fout){
        throw "output file error\n";
     }
}


bool IsDigit(std::string str) {
    if (str.empty()) {
        return 0;
    }
    for (int32_t i{}; i < str.size(); ++i) {
        if ((str[0] != '-') && (str[i] < '0' || str[i] > '9')) {
            return 0;
        }
    }
    return 1;
}
