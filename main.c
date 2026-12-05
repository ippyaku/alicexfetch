#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <pci/pci.h>
#include "sysinfo.h"

int main() {

printf("     ___"); OSfetch();
printf("    '--.'. _..._"); KERNELfetch();
printf("       .' `.----'"); UPTIMEfetch();
printf("     /`o    \\  _..._"); CPUfetch();
printf("    '.__  .' `'`     '."); RAMfetch();
printf("        /        .-    \\"); RAMfetchFree();
printf("        |     | |      |"); GPUFetch();
printf("       / \\/  /--.\\      }\n"); 
printf("     .' // /` /` _\\  ,/`\n"); 
printf("     ``.' /   `/` .--'\n"); 
printf("       ```     ```\n"); 

    return 0;
}