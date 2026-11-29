//==============================================================================
// main.c - содержит главную функцию,
// обеспечивающую простое тестирование
//==============================================================================

#include <stdio.h>
#include "objects.h"

//------------------------------------------------------------------------------
int main(int argc, char* argv[]) {
  if(argc !=3) {
    printf("incorrect command line!\nWaited: command infile outfile\n");
    return 1;
  }
  O.Fstream ifst; FileOpen(&ifst, argv[1], "r");
  O.Fstream ofst; FileOpen(&ofst, argv[2], "w");
  O.Fstream cout; cout.Fstream.f = stdout;

  printf("Start\n");

  O.Container c;
  Init<(O*)&c>();
  Input<&c>(&ifst);
  FileClose(&ifst);

  fprintf(stdout, "Filled container.\n");
  Print<&c>(&cout);

  fprintf(ofst.Fstream.f, "Filled container.\n");
  Print<&c>(&ofst);

  Сomplete<&c>();

  fprintf(stdout, "Empty container.\n");
  Print<&c>(&cout);

  fprintf(ofst.Fstream.f, "Empty container.\n");
  Print<&c>(&ofst);
  FileClose(&ofst);

  printf("Stop\n");
  return 0;
}
