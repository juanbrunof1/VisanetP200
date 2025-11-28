/*
 * SysInfo.cpp
 *
 *  Created on: 14 may. 2018
 *      Author: RaudiS1
 */

#include "SysInfo.h"
#include <sys/types.h>
#include <sys/sysinfo.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

const long megabyte = 1024 * 1024;
struct sysinfo memInfo;

long long SysInfo::getTotalVirtualMem(){
	sysinfo (&memInfo);
	long long totalVirtualMem = memInfo.totalram;
	totalVirtualMem += memInfo.totalswap;
	totalVirtualMem *= memInfo.mem_unit;
	return totalVirtualMem/megabyte;
}

long long SysInfo::getVirtualMemUsed(){
	sysinfo (&memInfo);
	long long virtualMemUsed = memInfo.totalram - memInfo.freeram;
	virtualMemUsed += memInfo.totalswap - memInfo.freeswap;
	virtualMemUsed *= memInfo.mem_unit;
	return virtualMemUsed/megabyte;
}

long long SysInfo::getTotalPhysicalMem(){
	sysinfo (&memInfo);
	long long totalPhysMem = memInfo.totalram;
	totalPhysMem *= memInfo.mem_unit;
	return totalPhysMem/megabyte;
}

long long SysInfo::getPhysicalMemUsed(){
	sysinfo (&memInfo);
	long long physMemUsed = memInfo.totalram - memInfo.freeram;
	physMemUsed *= memInfo.mem_unit;
	return physMemUsed/megabyte;
}

double SysInfo::getCPUPercentUsed(){

	 	FILE* file;
	 	unsigned long long lastTotalUser, lastTotalUserLow, lastTotalSys, lastTotalIdle;
		unsigned long long totalUser, totalUserLow, totalSys, totalIdle, total;
		double percent;

		// Last Statictics
		file = fopen("/proc/stat", "r");
		fscanf(file, "cpu %llu %llu %llu %llu", &lastTotalUser, &lastTotalUserLow,
			&lastTotalSys, &lastTotalIdle);
		fclose(file);

		// Delay Time 1 Second
		sleep(1);

		// Current Statictics
	    file = fopen("/proc/stat", "r");
	    fscanf(file, "cpu %llu %llu %llu %llu", &totalUser, &totalUserLow,
	        &totalSys, &totalIdle);
	    fclose(file);


	    // Average
	    if (totalUser < lastTotalUser || totalUserLow < lastTotalUserLow ||
	        totalSys < lastTotalSys || totalIdle < lastTotalIdle){
	        percent = -1.0;
	    }
	    else{
	        total = (totalUser - lastTotalUser) + (totalUserLow - lastTotalUserLow) +
	            (totalSys - lastTotalSys);
	        percent = total;
	        total += (totalIdle - lastTotalIdle);
	        percent /= total;
	        percent *= 100;
	    }

	    lastTotalUser = totalUser;
	    lastTotalUserLow = totalUserLow;
	    lastTotalSys = totalSys;
	    lastTotalIdle = totalIdle;

	    return percent;
}

short SysInfo::getNumberCurrentProcesses(){
	sysinfo (&memInfo);
	return memInfo.procs;
}
