#include "inventory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Internal helper :safely reads a full lines and parses an integer.*/
static bool readIntInput(const char *prompt,int *outvalue){
  char line[128];
  char *endPtr = NULL;
  long parsed;

  if(prompt != NULL){
     printf("%s",prompt);
  }
  if(fgets(line, sizeof(line), stdin) == NULL){
     return false;
  }
  if(strchr(line, '\n') == NULL){
     clearStdinBuffer();
  }

  trimWhitespace(line);
  if(line[0] == '\0'){
     return false;
  }

  parsed = strtol(line, &endPtr, 10);
  if(*endPtr != '\0'){
     return false;
  }
  *outvalue = (int)parsed;
  return true;
}
/*Internal helper: safely reads a full line and parses a double. */
static bool readDoubleInput(const char *prompt, double *outvalue){
  char line [128];
  char *endptr = NULL;
  double parsed;

  if(prompt != NULL){
     printf("%s",prompt);
  }
  if(fgets(line, sizeof(line), stdin) == NULL){
     return false;
  }
  if(strchr(line,'\n') == NULL){
     clearStdinBuffer();
  }
  trimWhitespace(line);
  if(line[0] == '\0'){
     return false;
  }
  parsed = strtod(line, &endPtr);
  if(*endPtr != '\0'){
     return false;
  }

  *outvalue = parsed;
  return true;
}
/* Internal helper: safely reads a trimmed string (support spaces).*/
static bool readStringInput(const char *prompt, char *buffer, size_t bufferSize){
  if(buffer == NULL || buffersize == 0){
     return false;
  }
  if(prompt != NULL){
     printf("%s",prompt);
  }
  if(fgets(buffer, (int)buffersize, stdin) == NULL){
     return false;
  }
  if(strchr(buffer,'\n') == NULL){
     clearStdinBuffer();
  }
  trimWhitespace(buffer);
  return buffer[0] != '\0';
}
/*Searches for a product by ID. Returns array index if found , or -1 if not found. */
int findProductById(const product products[], int count, int targetId){
  int i;
  for(i = 0; i<count; i++){
     if(products[i].id == targetID)
       return i;
     }
  }
  return -1;
}
  

