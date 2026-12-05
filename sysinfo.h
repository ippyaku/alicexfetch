#ifndef SYSINFO_H
#define SYSINFO_H
#define MAX_GPU_LEN 30
#define CLR_ART   "\033[1;95m"
#define CLR_KEY   "\033[1;35m"
#define CLR_RESET "\033[0m"


void OSfetch();
void KERNELfetch();
void UPTIMEfetch();
void CPUfetch();
void RAMfetch();
void RAMfetchFree();
void GPUFetch();

#endif