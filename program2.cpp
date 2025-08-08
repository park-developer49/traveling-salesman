/*
     Title:     Traveling Salesman Problem with Lexicographic Sorting
     Date:      4/8/2024
     Purpose:   Traveling Salesman - find the lowest cost
                tour when traveling from US to 8 other countries
                and then back to US.
*/

#include <iostream>
#include <fstream>
#include <cmath>
#include "GraphMatrix.h"

const int SIZE = 10;
const std::string COUNTRY_CODES[SIZE]={"AU", "BR", "CA", "CN", "GL", "IT", "NA", "RU", "US", "US"};

/*
	Use the following structure to store each tour & its cost
	You will create an array of Tour variables in your program
*/
struct Tour
{
	//create an array of strings to store the country code order
	std::string* tour = new std::string[SIZE];
	int cost;
};

//Function Prototypes
int searchCountryCode(std::string);
GraphMatrix* readFileMakeMatrix();
void printStringArray(std::string*, int);
void lexicographic(std::string*, std::string*, int, Tour*, GraphMatrix*);
void saveTour(Tour*, std::string*, int, int, GraphMatrix*);
void findLowest(Tour*);


int main()
{	
	Tour* tourOptions = new Tour[40320];
	//read in the flight information from the file and then create the weight matrix
	GraphMatrix* matrix = readFileMakeMatrix();
	std::string* countries = new std::string[SIZE-2];
	//a separate array to use in the lexicographic function for swapping
	std::string* countries2 = new std::string[SIZE-2];
	
	//fill in the countries arrays
	std::cout << "\n\n*************************COUNTRIES*******************\n";
	for(int x=0; x < SIZE-2; x++)
	{
		countries[x] = COUNTRY_CODES[x];
		countries2[x] = COUNTRY_CODES[x];
		std::cout << countries[x] << "\n";
	}
	
	
	//generate all possible tours (starting & ending with "US") using lexicographic permute algorithm
	//you will need to call your lexicographic function, sending the modified countries array with the 8 country codes
	lexicographic(countries, countries2, SIZE-2, tourOptions, matrix);
	
	std::cout << "\n\n*************************SOLUTION*******************\n";
	//find the lowest cost tour and print it out (including the cost)
	findLowest(tourOptions);
	
	std::cout << "\nHappy Traveling!\n";
	
	//don't forget to release anything that was dynamically allocated!

	//delete all the strings stored in the Tour array
	for(int i = 0; i < 40320; i++)
		delete [] tourOptions[i].tour;
	//delete the arrays
	delete [] tourOptions;
	delete [] countries;
	delete [] countries2;

	//std::cout << "\nmemory successfully deallocated\n";
	return 0;
}

/*
	Function: searchCountryCode
	Parameters: a string with the country code like "BR"
	Returns: an integer representing this country's index in the GraphMatrix.
	For example, if the parameter is "BR", it should return index 1.  If the parameter is "CA", it should return index 3
	It is returning the index value in the COUNTRY_CODES array.	
	Implement this search function with the binary search algorithm!
*/
int searchCountryCode(std::string code)
{
	int key = (SIZE-1)/2;
	int left = 0;
	int right = 9;

	//loop through the elements in the array until the code is found
	while(COUNTRY_CODES[key] != code)
	{
		//shrink the left part of the array being checked
		if(code < COUNTRY_CODES[key])
			right = key - 1;
		//shrink the right part of the array being checked
		else
			left = key + 1;
		//update the middle
		key = (left + right)/2;
	}

	return key;
}

/*
	Title: readFileMakeMatrix
	Purpose:  this function will read the data in flights.txt and create an
	adjacency matrix with the country codes.  The matrix values will be the
	cost of the flights.
*/
GraphMatrix* readFileMakeMatrix()
{
	std::ifstream inFile;
	GraphMatrix * matrix = new GraphMatrix(SIZE-1);
	std::cout << "\nCreated the matrix.";
	std::string country1, country2;
	int price;
	inFile.open("flights.txt");
	std::cout << "\nReading from flights.txt\n";
	if(inFile)
	{
		while(inFile >> country1)
		{
			inFile >> country2;
			inFile >> price;
			//add price to graph matrix
			matrix->addEdge(searchCountryCode(country1), searchCountryCode(country2), price);
			std::cout << "\nAdded edge from " << country1 << " to " << country2 << " with cost of $" << price;
		}
	}
	else
		std::cout << "\nSorry, I am unable to open the file.\n";
	inFile.close();
	std::cout << "\n\nFLIGHT PRICE GRAPH MATRIX\n";
	matrix->printGraph();
	std::cout << "\n";
	return matrix;
}

/*
	Title: printStringArray
	Parameters: The array of strings and its size
	Purpose:  this function will print the array of strings with a space
		between each string
*/
void printStringArray(std::string* arr, int size)
{
	for(int x=0; x<size; x++)
	{
		std::cout << arr[x] << " ";
	}
}

/*
	Title: lexicographic
	Parameters: both arrays storing the countries, the size of the arrays, the Tour array, 
	and the matrix with the flight costs
	Purpose:  this function will generate all permutations of the strings in the array 
	using lexicographic sort, then store each permutation in the tourOptions array
*/
void lexicographic(std::string* s, std::string* swapString, int size, Tour* tourOptions, GraphMatrix* matrix)
{
	bool isDone = false;
	int iterationCount = 1;
	int lowBound = 0;		//The "i" value
	int uppBound = 0;		//The "j" value
	
	//Temporary variables to store values during a swap
	std::string tempChar;
	
	std::cout << "\nLEXICOGRAPHIC ALGORITHM";
	
	while(!isDone)
	{
		//---PRINT TEMPSTRING---
		std::cout << "\n" << iterationCount << ":\t";
		printStringArray(s, size);
		saveTour(tourOptions, s, size, iterationCount-1, matrix);
		iterationCount++;

		//---FIND lowBound OR DETERMINE IF DONE---
		isDone = true;
		for(int i = 0; i < size-1; i++)
		{
			if(s[i]<s[i+1])
			{
				isDone = false;
				lowBound = i;
			}
		}

		if(isDone)
			continue;

		//---FIND uppBound---
		for(int j = size-1; j>0; j--)
		{
			if(s[j] > s[lowBound])
			{
				uppBound = j;
				break;
			}
		}

		//---SWAP ELEMENTS---
		tempChar = s[lowBound];
		s[lowBound] = s[uppBound];
		s[uppBound] = tempChar;

		//---REVERSE ELEMENTS FROM lowBound+1 TO l-1---
		for(int i = 0; i < size; i++)
			swapString[i] = s[i];
		for(int i = 1; i < size-lowBound; i++)
			swapString[lowBound+i] = s[size-i];
		for(int i = 1; i < size-lowBound; i++)
			s[lowBound+i] = swapString[lowBound+i];
	}

	std::cout << "\nLexicographic Algorithm complete!";
}

/*
	Title: saveTour
	Parameters: the Tour array, the countries array and its size, the index of the Tour array, 
	and the matrix with the flight costs
	Purpose:  this function will store the permutation of the strings in the tourOptions array, 
	as well as the cost of that the order of the strings creates 
*/
void saveTour(Tour* tourOptions, std::string* s, int size, int i, GraphMatrix* matrix)
{
	//variables
	int cost = 0;
	int in1 = -1;
	int in2 = -1;

	//store the tour in the array at the index passed to the function
	for(int j = 0; j < 8; j++)
		tourOptions[i].tour[j+1] = s[j];
	tourOptions[i].tour[0] = "US";
	tourOptions[i].tour[9] = "US";

	//find the cost generated by the permutation
	for(int j = 0; j < SIZE-1; j++)
	{
		//find where the cost is in the matrix for the specific sequence of strings
		for(int l = 0; l < SIZE-1; l++)
		{
			if(tourOptions[i].tour[j] == COUNTRY_CODES[l])
				in1 = l;
            if(tourOptions[i].tour[j+1] == COUNTRY_CODES[l])
				in2 = l;
		}
		//add the cost to the total
		cost = cost + matrix->getWeight(in1, in2);
		std::cout << matrix->getWeight(in1, in2) << " ";
	}

	//put the cost into the array and print it
	tourOptions[i].cost = cost;
	std::cout << " has tour weight: " << tourOptions[i].cost << "\n";
}

/*
	Title: findLowest
	Parameters: the Tour array
	Purpose:  this function will search through all the costs stored 
	in the tourOptions array and find the smallest one
*/
void findLowest(Tour* tourOptions)
{
	//variables
	int min = tourOptions[0].cost;
	int j = 0;

	//find the smallest cost
	for(int i = 1; i < 40320; i++)
	{
		if(tourOptions[i].cost < min)
		{	
			min = tourOptions[i].cost;
			j = i;
			std::cout << "New Lowest is: $" << tourOptions[i].cost << " with tour ";
			printStringArray(tourOptions[i].tour, SIZE);
			std::cout << "\n";
		}
	}

	std::cout << "\n\n****************************************************\n";
	std::cout << "The tour with the lowest cost of $" << min << " is ";
	printStringArray(tourOptions[j].tour, SIZE);
}
