#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <pci/pci.h>
#include "sysinfo.h"

void OSfetch() {
    char line[256];
    FILE *OS = fopen("/etc/os-release", "r");
        if (OS == NULL) return;
    while (fgets(line, sizeof(line), OS) != NULL) { 
        if (strncmp(line, "PRETTY_NAME=", 12) == 0) { 
            char *start = line +13;
            char *end = strchr(start, '(');
            if (end) *end = '\0';
            end = strchr(start, '"');
            if (end) *end = '\0';

            printf(CLR_KEY " OS:" CLR_RESET " %s\n", start);
            break;
         }
    }
    fclose(OS);
}

void KERNELfetch() {
        char KRNLine[30];
        FILE *kernel = fopen("/proc/sys/kernel/osrelease", "r");
            if (kernel == NULL) return;
        if (fgets(KRNLine, sizeof(KRNLine), kernel) != NULL) {
        printf(CLR_KEY " KernelCORE:" CLR_RESET " %s", KRNLine);

        }
    fclose(kernel);
 }

void UPTIMEfetch() {
    char UPline[30];
    FILE *uptime = fopen("/proc/uptime", "r");
        if (uptime == NULL) return;
    if (fgets(UPline, sizeof(UPline), uptime) != NULL) {
    int sec1 = atoi(UPline);
    int hours = sec1 / 3600;
    int mins = (sec1 % 3600) / 60;
    printf(CLR_KEY " Uptime:" CLR_RESET " %dh %dm\n", hours, mins);
    }
    fclose(uptime);
}


void CPUfetch() {
    char CPUinfo[256];
    FILE *cpui = fopen("/proc/cpuinfo", "r");
        if (cpui == NULL) return;
     while (fgets(CPUinfo, sizeof(CPUinfo), cpui) != NULL) { 
        if (strncmp(CPUinfo, "model name", 10) == 0) { 
            char *start = CPUinfo +13;
            char *end = strchr(start, '\n'); 
            if (end) *end = '\0';
            printf(CLR_KEY " CPU:" CLR_RESET " %s\n", start);
            break;
         }
    }
    fclose(cpui);
}

void RAMfetch() {
    char RAMinfo[256];
    FILE *rami = fopen("/proc/meminfo", "r");
        if (rami == NULL) return;
     while (fgets(RAMinfo, sizeof(RAMinfo), rami) != NULL) { 
        if (strncmp(RAMinfo, "MemTotal", 8) == 0) { 
            long total_kb = 0;
            sscanf(RAMinfo, "MemTotal: %ld", &total_kb);
            double total_gb = total_kb / 1048576.0;
            printf(CLR_KEY " RAM Total:" CLR_RESET " %.1f GB\n", total_gb);
            break;
         }  
    }
    fclose(rami);
}

void RAMfetchFree() {
    char RAMinfof[256];
    FILE *ramfi = fopen("/proc/meminfo", "r");
        if (ramfi == NULL) return;
     while (fgets(RAMinfof, sizeof(RAMinfof), ramfi) != NULL) { 
        if (strncmp(RAMinfof, "MemFree", 7) == 0) { 
            long total_kb1 = 0;
            sscanf(RAMinfof, "MemFree: %ld", &total_kb1);
            double total_gb1 = total_kb1 / 1048576.0;
            printf(CLR_KEY " RAM Used:" CLR_RESET " %.1f GB\n", total_gb1);
            break;
         }  
    }
    fclose(ramfi);
}

void GPUFetch() {

    struct pci_access *pacc = pci_alloc();
    pci_init(pacc);
    pci_scan_bus(pacc);
    char namebuf[200];
    for (struct pci_dev *dev = pacc->devices; dev != NULL; dev = dev->next) {
    pci_fill_info(dev, PCI_FILL_IDENT | PCI_FILL_CLASS);
    if (dev->device_class == 0x0300 || dev->device_class == 0x0302) {
    pci_lookup_name(pacc, namebuf, sizeof(namebuf),
                PCI_LOOKUP_VENDOR | PCI_LOOKUP_DEVICE,
                dev->vendor_id, dev->device_id);
                
                char *start = namebuf;
                char *open = strrchr(namebuf, '[');
                if (open != NULL) {
                     start = open + 1;
                }

                char *close = strchr(start, ']');
                if (close != NULL) {
                *close = '\0';
                }

            if (strlen(start) > MAX_GPU_LEN) {
                strcpy(start + MAX_GPU_LEN - 3, "...");
            } 

            printf(CLR_KEY " GPU:" CLR_RESET " %s\n", start);
            break;
            }

}
pci_cleanup(pacc);
}

