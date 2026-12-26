#include <windows.h>
#include <psapi.h>
#include <stdio.h>
#include <stdlib.h>
int main(int c,char**v){ DWORD pid; GetWindowThreadProcessId(FindWindowW(L"PlasmaLabHost",0),&pid); HANDLE h=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION|PROCESS_VM_READ,0,pid); int s=atoi(v[1]); ULONG64 a,b,t0,t1; volatile unsigned x=0; HANDLE me=GetCurrentThread(); LARGE_INTEGER f,p,q; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&p); QueryThreadCycleTime(me,&t0); do{x++;QueryPerformanceCounter(&q);}while(q.QuadPart-p.QuadPart<f.QuadPart/5); QueryThreadCycleTime(me,&t1); double hz=(t1-t0)*5.0;
 QueryProcessCycleTime(h,&a); Sleep(s*1000); QueryProcessCycleTime(h,&b); PROCESS_MEMORY_COUNTERS_EX2 m={sizeof m}; GetProcessMemoryInfo(h,(void*)&m,sizeof m); SYSTEM_INFO si; GetSystemInfo(&si); double k=100.0*(b-a)/hz/s; printf("one core %.2f%%  whole CPU %.3f%%  private %.1f MB  WS %.1f MB (own %.1f)  GDI %lu\n",k,k/si.dwNumberOfProcessors,m.PrivateUsage/1048576.0,m.WorkingSetSize/1048576.0,m.PrivateWorkingSetSize/1048576.0,GetGuiResources(h,GR_GDIOBJECTS)); }
