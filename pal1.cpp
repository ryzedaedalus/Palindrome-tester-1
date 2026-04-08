//*****************************************************************************************************
//
//        File:                   pal1.cpp
//
//        Student:                Sam Peter
//
//        Assignment:             Program #8
//
//        Course Name:            Data Structures I
//
//        Course Number:          COSC 3050-Z1
//
//        Due:                    March 26, 2026
//
//
//        This program is an application program of stack
//
//        Other files required:
//            1.    stack.h
//            2.    palindromes.txt
//
//*****************************************************************************************************

#include <iostream>
#include <cctype>
#include <cstring>
#include <fstream>
using namespace std;
#include "stack.h"

//*****************************************************************************************************

void fillStack3(Stack<char>& pStack2, Stack<char>& pStack3);
bool testNdisplayPal(Stack<char>& pStack1, Stack<char>& pStack3);
char getPalType(const bool hasSpaces, const bool hasPucnt);
void displayPalResult(const bool isValid, const char pType);

//*****************************************************************************************************

int main()
{
    char pal[80];
    Stack<char> pStack1,
                pStack2,
                pStack3;
    bool hasSpaces,
         hasPunct,
         isValid;
    int len = 0;
    char palType = '0';
    ifstream myFile("palindromes.txt");
    
    if (!myFile)
    {
        cout << "File error.";
        exit(0);
    }
    
    while (myFile.getline(pal, 80, '#'))
    {
        len = int(strlen(pal));
        hasSpaces = false;
        hasPunct = false;
        isValid = false;
        
        for (int i = 0; i < len; ++i)
        {
            
            if (isalpha(pal[i]))
            {
                pStack1.push(tolower(pal[i]));
                pStack2.push(tolower(pal[i]));
            }
            
            else if (isspace(pal[i]))
            {
                hasSpaces = true;
            }
            
            else if (ispunct(pal[i]))
            {
                hasPunct = true;
            }
            
        }
        
        fillStack3(pStack2, pStack3);
        isValid = testNdisplayPal(pStack1, pStack3);
        palType = getPalType(hasSpaces, hasPunct);
        
        if ((pal[0] != '\n') && (pal[0] != '\0') && (pal[0] != '\r'))
        {
            displayPalResult(isValid, palType);
        }
        
    }

    return 0;
}

//*****************************************************************************************************

void fillStack3(Stack<char>& pStack2, Stack<char>& pStack3)
{
    char sChar;
    
    while (pStack2.pop(sChar))
    {
        pStack3.push(sChar);
    }
    
}

//*****************************************************************************************************

bool testNdisplayPal(Stack<char>& pStack1, Stack<char>& pStack3)
{
    bool isValid = true;
    char pChar1,
         pChar2;
    
    while ((pStack1.pop(pChar1)) && (pStack3.pop(pChar2)))
    {
        
        if ((pChar1) != (pChar2))
        {
            isValid = false;
        }
        
        cout << pChar1;
    }
    
    return isValid;
}

//*****************************************************************************************************

char getPalType(const bool hasSpaces, const bool hasPucnt)
{
    char pType = '1';
    
    if (hasPucnt)
    {
        pType = '3';
    }
    
    else if (hasSpaces)
    {
        pType = '2';
    }
    
    return pType;
}

//*****************************************************************************************************

void displayPalResult(const bool isValid, const char pType)
{
   
    if (isValid)
    {
        cout <<"           type " << pType << endl;
    }
    
    else
    {
        cout <<"           invalid" << endl;
    }
    
}

//*****************************************************************************************************

/*
 aha           type 3
 isitiitisi           type 3
 deed           type 1
 srotor           invalid
 neveroddoreven           type 2
 nolemonsnomelon           type 3
 racecar           type 2
 cimoc           invalid
 wasitacaroracatisaw           type 3
 yddad           invalid
 */
