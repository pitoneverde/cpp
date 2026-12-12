#include <iostream>

int main(int argc, char const *argv[])
{
	if(argc != 2){
		std::cout << "wrong argument count" << std::endl;	
		return 1;	
	}
	// check filename ends with .csv
	// test path and access
	// COULD already parse the data.csv here and keep the db local to main, passing ref to bitcoinexchange
	// OR parse it in ctor, but throwing in ctor on db creation = fatal error before parsing
	// extract common .csv utils into bitcoinexchange, and pass filename into constructor
	// the parsing function should check first record to find separator (but how? first unique char symbol?)
	// start parsing record loop.
	// parse records following scheme on notes:
	// acquire -> frame -> shape-check -> convert -> validate -> execute -> report
	// expose to main function that prints result of value * exchange rate for each element of input.csv.
	return 0;
}