/*
 * SysInfo.h
 *
 *  Created on: 14 may. 2018
 *      Author: RaudiS1
 */

#ifndef SRC_UTILS_SYSINFO_H_
#define SRC_UTILS_SYSINFO_H_

class SysInfo {
public:
	static long long getTotalVirtualMem();
	static long long getVirtualMemUsed();
	static long long getTotalPhysicalMem();
	static long long getPhysicalMemUsed();
	static double getCPUPercentUsed();
	static short getNumberCurrentProcesses();
};

#endif /* SRC_UTILS_SYSINFO_H_ */
