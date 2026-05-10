#include <iostream>
#include <fstream>
#include "PQType.h"
using namespace std;
typedef int ItemType;

int main()
{

  ifstream inFile;     
  ofstream outFile;      
  string inFileName, outFileName, outputLabel, command;      
  
  ItemType item;
  PQType<int> queue(5);
  int numCommands;


  cout << "Enter name of input command file\n";
  cin  >> inFileName;
  inFile.open(inFileName.c_str());

  cout << "Enter name of output file\n";
  cin  >> outFileName;
  outFile.open(outFileName.c_str());

  cout << "Enter name of test run\n";
  cin  >> outputLabel;
  outFile << outputLabel << "\n";

  inFile >> command;


  numCommands = 0;
  while (command != "Quit")
  { 
    try 
    {
      if (command == "Enqueue")
      {
        inFile >> item; 
        queue.Enqueue(item);
        outFile << item << " enqueued\n";
      }
      else if (command == "Dequeue")
      {
        queue.Dequeue(item); 
        outFile<< item  << " dequeued \n";
      } 
      else if (command == "IsEmpty") 
        if (queue.IsEmpty()){
          outFile << "Queue empty\n";
        }
        else {
          outFile << "Queue not empty\n";
        }
             
      else if (command == "IsFull")
        if (queue.IsFull()){
          outFile << "Queue full\n";
        }
        else {
          outFile << "Queue not full\n"; 
        }
      else if (command == "MakeEmpty"){
        queue.MakeEmpty();    
      }
    }
    catch (FullPQ)
    {
      outFile << "FullQueue Error\n";
    }
    
    catch (EmptyPQ)
    {
      outFile << "EmtpyQueue Error\n";
    }    
    numCommands++;
    cout <<  " Command number " << numCommands << " completed\n";
    inFile >> command;
 
  };
 
  cout << "Testing completed\n";
  inFile.close();
  outFile.close();
  return 0;
}


